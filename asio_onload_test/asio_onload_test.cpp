// asio_onload_test.cpp
// Build: g++ -std=c++17 asio_onload_test.cpp -O2 -pthread -lboost_system -o asio_onload_test

#include <boost/asio.hpp>
#include <boost/asio/ip/tcp.hpp>
#include <iostream>
#include <thread>
#include <vector>
#include <atomic>
#include <cstring>
#include <chrono>
#include <cstdlib>
#include <unistd.h>
#include <sched.h>
#include <sys/mman.h>
#include <sys/resource.h>

using namespace boost::asio;
using ip::tcp;
using namespace std::chrono_literals;

void pin_this_thread_to_cpu(int cpu) {
    cpu_set_t cpuset;
    CPU_ZERO(&cpuset);
    CPU_SET(cpu, &cpuset);
    if (sched_setaffinity(0, sizeof(cpuset), &cpuset) != 0) {
        perror("sched_setaffinity");
    } else {
        std::cout << "[pin] pinned to CPU " << cpu << "\n";
    }
}

void set_realtime_priority(int prio) {
    sched_param param{};
    param.sched_priority = prio;
    if (sched_setscheduler(0, SCHED_RR, &param) != 0) {
        perror("sched_setscheduler");
    } else {
        std::cout << "[rt] set SCHED_RR prio=" << prio << "\n";
    }
}

// tiny toy server: accepts one connection and writes either fast or slow
void run_server(uint16_t port, bool slow_send, int send_interval_ms) {
    io_context ios;
    tcp::acceptor acceptor(ios, tcp::endpoint(tcp::v4(), port));
    std::cout << "[server] listening on port " << port << "\n";
    tcp::socket sock(ios);
    acceptor.accept(sock);
    std::cout << "[server] accepted client\n";

    std::vector<char> buf(4096, 'A');

    while (true) {
        boost::system::error_code ec;
        size_t n = sock.write_some(buffer(buf), ec);
        if (ec) {
            std::cerr << "[server] write error: " << ec.message() << "\n";
            break;
        }
        if (slow_send) {
            std::this_thread::sleep_for(std::chrono::milliseconds(send_interval_ms));
        } else {
            // small pause to avoid hogging 100% CPU
            std::this_thread::sleep_for(1ms);
        }
    }
}

// client using async_read_some, single thread pinned to cpu
void run_client(const std::string &host, uint16_t port,
                int pin_cpu, bool set_rt, int rt_prio,
                bool use_poll_one_loop, bool mlock_pages) {

    if (mlock_pages) {
        if (mlockall(MCL_CURRENT | MCL_FUTURE) != 0) {
            perror("mlockall");
            std::cout << "[client] mlockall failed\n";
        } else {
            std::cout << "[client] memory locked (mlockall)\n";
        }
    }

    io_context ioc;
    tcp::socket sock(ioc);

    boost::system::error_code ec;
    tcp::resolver resolver(ioc);
    auto endpoints = resolver.resolve(host, std::to_string(port), ec);
    if (ec) {
        std::cerr << "[client] resolve error: " << ec.message() << "\n";
        return;
    }

    connect(sock, endpoints, ec);
    if (ec) {
        std::cerr << "[client] connect error: " << ec.message() << "\n";
        return;
    }
    std::cout << "[client] connected to " << host << ":" << port << "\n";

    // Pin and set RT scheduler on the caller thread (which will run io_context.run())
    pin_this_thread_to_cpu(pin_cpu);
    if (set_rt) set_realtime_priority(rt_prio);

    // Buffer for async reads
    std::vector<char> data(8192);

    std::atomic<bool> done{false};
    std::atomic<uint64_t> bytes_received{0};

    // handler
    std::function<void(const boost::system::error_code&, std::size_t)> on_read;
    on_read = [&](const boost::system::error_code &error, std::size_t bytes_transferred) {
        if (!error) {
            bytes_received += bytes_transferred;
            // re-arm
            sock.async_read_some(boost::asio::buffer(data), on_read);
        } else {
            std::cerr << "[client] read error: " << error.message() << "\n";
            done = true;
        }
    };

    // initial async_read_some
    sock.async_read_some(boost::asio::buffer(data), on_read);

    // Choose run mode:
    if (use_poll_one_loop) {
        std::cout << "[client] running poll_one() loop (busy-poll style)\n";
        // busy-poll loop: avoids blocking syscalls (no epoll_wait) — CPU will stay busy
        while (!done) {
            int n = ioc.poll_one();
            if (n == 0) {
                // no handlers ready; do a tiny busy wait to avoid 100% spin
                // you can remove this sleep to fully busy-spin
                std::this_thread::sleep_for(50us);
            }
        }
    } else {
        std::cout << "[client] running io_context.run() (blocking epoll_wait)\n";
        // this will block inside epoll_wait when idle
        ioc.run();
    }

    std::cout << "[client] exiting, bytes_received=" << bytes_received.load() << "\n";
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cout <<
            "Usage:\n"
            "  ./asio_onload_test --server <port> [--slow send_interval_ms]\n"
            "  ./asio_onload_test --client <host> <port> --cpu <n> [--rt <prio>] [--poll] [--mlock]\n\n"
            "Examples:\n"
            "  ./asio_onload_test --server 9000\n"
            "  ./asio_onload_test --server 9000 --slow 100  # send once every 100ms\n"
            "  ./asio_onload_test --client 127.0.0.1 9000 --cpu 3 --rt 10\n"
            "  ./asio_onload_test --client 127.0.0.1 9000 --cpu 3 --poll --mlock\n";
        return 1;
    }

    std::string mode = argv[1];
    if (mode == "--server") {
        uint16_t port = (argc > 2) ? (uint16_t)std::stoi(argv[2]) : 9000;
        bool slow = false;
        int interval = 100;
        if (argc > 3 && std::string(argv[3]) == "--slow") {
            slow = true;
            if (argc > 4) interval = std::stoi(argv[4]);
        }
        run_server(port, slow, interval);
    } else if (mode == "--client") {
        if (argc < 5) {
            std::cerr << "client usage: --client <host> <port> --cpu <n> [--rt <prio>] [--poll] [--mlock]\n";
            return 1;
        }
        std::string host = argv[2];
        uint16_t port = (uint16_t)std::stoi(argv[3]);
        int cpu = 0;
        bool set_rt = false;
        int rtprio = 10;
        bool pollone = false;
        bool mlock = false;

        for (int i = 4; i < argc; ++i) {
            std::string a = argv[i];
            if (a == "--cpu" && i+1 < argc) { cpu = std::stoi(argv[++i]); }
            else if (a == "--rt" && i+1 < argc) { set_rt = true; rtprio = std::stoi(argv[++i]); }
            else if (a == "--poll") { pollone = true; }
            else if (a == "--mlock") { mlock = true; }
        }

        run_client(host, port, cpu, set_rt, rtprio, pollone, mlock);
    } else {
        std::cerr << "unknown mode\n";
        return 1;
    }

    return 0;
}
