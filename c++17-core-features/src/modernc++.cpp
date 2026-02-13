// Modern C++ Mastery Guide: C++17-C++23 for Financial Applications
// Table of Contents
// Foundation: Modern C++ Features
// Design Patterns in Modern C++
// High-Performance Algorithms
// Concurrent Programming & Threading
// Network Programming
// Financial Domain Applications
// Advanced Topics & Best Practices

#include <iostream>
#include <tuple>
#include <map>
#include <string>
#include <vector>
#include <optional>
#include <algorithm>
#include <variant>
#include <concepts>
#include <type_traits>
#include <cmath>
#include <coroutine>
#include <chrono>
#include <thread>
#include <expected>
#include <functional>
#include <memory>
#include <unordered_map>
#include <atomic>
#include <mutex>
#include <shared_mutex>
#include <condition_variable>
#include <queue>
#include <future>
#include <numeric>
#include <random>
#include <execution>
#include <memory_resource>
#include <unordered_set>

// Note: Some network examples require external libraries like Boost and Eigen,
// and are commented out to allow this file to compile.
// #include <boost/asio.hpp>
// #include <boost/bind/bind.hpp>
// #include <boost/beast/core.hpp>
// #include <boost/beast/websocket.hpp>
// #include <boost/asio/connect.hpp>
// #include <boost/asio/ip/tcp.hpp>
// #include <nlohmann/json.hpp>
// #include <Eigen/Dense>
// #include <immintrin.h>


// Foundation: Modern C++ Features {#foundation}
// C++17 Core Features
// 1. Structured Bindings
// Financial data parsing
std::tuple<double, std::string, int> parseTradeData(const std::string& data) {
    // In a real scenario, you would parse the 'data' string.
    return {100.50, "AAPL", 1000};
}

// 2. std::optional for Safe Value Handling
class PriceService {
public:
    std::optional<double> getPrice(const std::string& symbol) const {
        auto it = std::find_if(prices_.begin(), prices_.end(),
            [&symbol](const auto& pair) { return pair.first == symbol; });
        
        if (it != prices_.end()) {
            return it->second;
        }
        return std::nullopt; // No price found
    }
    
    void addPrice(const std::string& symbol, double price) {
        prices_.emplace_back(symbol, price);
    }
    
private:
    std::vector<std::pair<std::string, double>> prices_;
};

// 3. std::variant for Type-Safe Unions
// Financial instrument representation
struct Stock { std::string symbol; double price; };
struct Bond { std::string issuer; double yield; int maturity; };
struct Option { std::string underlying; double strike; bool isCall; };

using FinancialInstrument = std::variant<Stock, Bond, Option>;

class InstrumentProcessor {
public:
    void process(const FinancialInstrument& instrument) {
        std::visit([](const auto& inst) {
            using T = std::decay_t<decltype(inst)>;
            if constexpr (std::is_same_v<T, Stock>) {
                std::cout << "Processing stock: " << inst.symbol << " at $" << inst.price << std::endl;
            } else if constexpr (std::is_same_v<T, Bond>) {
                std::cout << "Processing bond: " << inst.issuer << " yield: " << inst.yield << "%" << std::endl;
            } else if constexpr (std::is_same_v<T, Option>) {
                std::cout << "Processing option: " << inst.underlying << " strike: $" << inst.strike << std::endl;
            }
        }, instrument);
    }
};

// C++20 Features
// 1. Concepts for Better Templates
// Financial calculation concepts
template<typename T>
concept Numeric = std::integral<T> || std::floating_point<T>;

template<typename T>
concept PriceType = Numeric<T> && requires(T t) {
    { t > 0 } -> std::convertible_to<bool>;
};

// Black-Scholes calculation with concepts
template<PriceType T>
T blackScholesCall(T S, T K, T r, T T_time, T sigma) {
    // Implementation would go here
    return S * 0.6 - K * std::exp(-r * T_time) * 0.4; // Simplified
}

// 2. Coroutines for Async Financial Data
// Async market data fetcher
struct MarketDataFetcher {
    struct promise_type {
        double current_price = 0.0;
        
        MarketDataFetcher get_return_object() {
            return MarketDataFetcher{std::coroutine_handle<promise_type>::from_promise(*this)};
        }
        
        std::suspend_never initial_suspend() { return {}; }
        std::suspend_always final_suspend() noexcept { return {}; }
        void unhandled_exception() {}
        
        std::suspend_always yield_value(double price) {
            current_price = price;
            return {};
        }
    };
    
    std::coroutine_handle<promise_type> h;
    
    MarketDataFetcher(std::coroutine_handle<promise_type> handle) : h(handle) {}
    ~MarketDataFetcher() { if (h) h.destroy(); }
    
    double getCurrentPrice() const {
        return h.promise().current_price;
    }
    
    bool next() {
        if (!h || h.done()) return false;
        h.resume();
        return !h.done();
    }
};

MarketDataFetcher fetchRealTimeData(const std::string& symbol) {
    double basePrice = 100.0;
    // Use modern C++ random library for better quality and thread-safety
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<> dis(-1.0, 1.0);

    for (int i = 0; i < 10; ++i) {
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
        basePrice += dis(gen); // Random price movement
        co_yield basePrice;
    }
}

// C++23 Features
// 1. std::expected for Error Handling
enum class TradeError {
    InsufficientFunds,
    InvalidSymbol,
    MarketClosed
};

class TradingSystem {
public:
    std::expected<double, TradeError> executeTrade(const std::string& symbol, 
                                                  int quantity, 
                                                  double price) {
        if (symbol.empty()) {
            return std::unexpected(TradeError::InvalidSymbol);
        }
        
        double totalCost = quantity * price;
        if (totalCost > availableFunds_) {
            return std::unexpected(TradeError::InsufficientFunds);
        }
        
        availableFunds_ -= totalCost;
        return totalCost;
    }
    
private:
    double availableFunds_ = 10000.0;
};

// Design Patterns in Modern C++ {#design-patterns}
// 1. Observer Pattern with Modern C++
class PriceObserver {
public:
    virtual ~PriceObserver() = default;
    virtual void onPriceUpdate(const std::string& symbol, double price) = 0;
};

class MarketDataPublisher {
public:
    void subscribe(std::shared_ptr<PriceObserver> observer) {
        observers_.push_back(observer);
    }
    
    void unsubscribe(std::shared_ptr<PriceObserver> observer) {
        observers_.erase(
            std::remove_if(observers_.begin(), observers_.end(),
                [observer](const std::weak_ptr<PriceObserver>& weak_obs) {
                    return weak_obs.expired() || weak_obs.lock() == observer;
                }),
            observers_.end()
        );
    }
    
    void updatePrice(const std::string& symbol, double price) {
        // Clean up expired observers
        observers_.erase(
            std::remove_if(observers_.begin(), observers_.end(),
                [](const std::weak_ptr<PriceObserver>& weak_obs) {
                    return weak_obs.expired();
                }),
            observers_.end()
        );
        
        // Notify all observers
        for (auto& weak_obs : observers_) {
            if (auto obs = weak_obs.lock()) {
                obs->onPriceUpdate(symbol, price);
            }
        }
    }
    
private:
    std::vector<std::weak_ptr<PriceObserver>> observers_;
};

// Modern functional approach
class FunctionalMarketData {
public:
    using PriceCallback = std::function<void(const std::string&, double)>;
    
    void subscribe(PriceCallback callback) {
        callbacks_.push_back(callback);
    }
    
    void updatePrice(const std::string& symbol, double price) {
        for (const auto& callback : callbacks_) {
            callback(symbol, price);
        }
    }
    
private:
    std::vector<PriceCallback> callbacks_;
};

// 2. Strategy Pattern for Trading Algorithms
class TradingStrategy {
public:
    virtual ~TradingStrategy() = default;
    virtual bool shouldBuy(const std::vector<double>& prices) const = 0;
    virtual bool shouldSell(const std::vector<double>& prices) const = 0;
};

class MovingAverageStrategy : public TradingStrategy {
public:
    explicit MovingAverageStrategy(size_t period) : period_(period) {}
    
    bool shouldBuy(const std::vector<double>& prices) const override {
        if (prices.size() < period_) return false;
        
        double currentPrice = prices.back();
        double ma = calculateMA(prices, period_);
        return currentPrice > ma * 1.02; // 2% above MA
    }
    
    bool shouldSell(const std::vector<double>& prices) const override {
        if (prices.size() < period_) return false;
        
        double currentPrice = prices.back();
        double ma = calculateMA(prices, period_);
        return currentPrice < ma * 0.98; // 2% below MA
    }
    
private:
    size_t period_;
    
    double calculateMA(const std::vector<double>& prices, size_t period) const {
        if (prices.size() < period) return 0.0;
        double sum = 0.0;
        for (size_t i = prices.size() - period; i < prices.size(); ++i) {
            sum += prices[i];
        }
        return sum / period;
    }
};

// Modern functional strategy using lambdas
class FunctionalStrategy {
public:
    using StrategyFunction = std::function<bool(const std::vector<double>&)>;
    
    FunctionalStrategy(StrategyFunction buy, StrategyFunction sell)
        : buyStrategy_(buy), sellStrategy_(sell) {}
    
    bool shouldBuy(const std::vector<double>& prices) const {
        return buyStrategy_(prices);
    }
    
    bool shouldSell(const std::vector<double>& prices) const {
        return sellStrategy_(prices);
    }
    
private:
    StrategyFunction buyStrategy_;
    StrategyFunction sellStrategy_;
};

// 3. Factory Pattern with Modern C++
enum class InstrumentType {
    Stock,
    Bond,
    Option,
    Future
};

class Instrument {
public:
    virtual ~Instrument() = default;
    virtual double calculateValue() const = 0;
    virtual std::string getType() const = 0;
};

class StockInstrument : public Instrument {
public:
    StockInstrument(const std::string& symbol, double price) : symbol_(symbol), price_(price) {}
    
    double calculateValue() const override { return price_; }
    std::string getType() const override { return "Stock"; }
    
private:
    std::string symbol_;
    double price_;
};

class InstrumentFactory {
public:
    using Creator = std::function<std::unique_ptr<Instrument>(const std::string&, double)>;
    
    static void registerCreator(InstrumentType type, Creator creator) {
        creators()[type] = creator;
    }
    
    static std::unique_ptr<Instrument> create(InstrumentType type, 
                                            const std::string& symbol, 
                                            double price) {
        auto it = creators().find(type);
        if (it != creators().end()) {
            return it->second(symbol, price);
        }
        return nullptr;
    }
    
private:
    static std::unordered_map<InstrumentType, Creator>& creators() {
        static std::unordered_map<InstrumentType, Creator> creator_map;
        return creator_map;
    }
};

// Registration
void initializeFactory() {
    InstrumentFactory::registerCreator(InstrumentType::Stock,
        [](const std::string& symbol, double price) {
            return std::make_unique<StockInstrument>(symbol, price);
        });
}

// High-Performance Algorithms {#algorithms}
// 1. Custom Allocators for Financial Data
// NOTE: This is a simplified pool allocator for demonstration.
// Production allocators need to handle alignment, thread-safety, and other edge cases.
template<typename T>
class PoolAllocator {
public:
    using value_type = T;
    
    template<class U>
    struct rebind {
        using other = PoolAllocator<U>;
    };

    PoolAllocator(size_t pool_size = 1000) : pool_size_(pool_size) {
        pool_ = static_cast<T*>(std::malloc(sizeof(T) * pool_size));
        free_list_.reserve(pool_size);
        for (size_t i = 0; i < pool_size; ++i) {
            free_list_.push_back(pool_ + i);
        }
    }
    
    ~PoolAllocator() {
        std::free(pool_);
    }

    // This stateful allocator cannot be copied.
    PoolAllocator(const PoolAllocator&) = delete;
    PoolAllocator& operator=(const PoolAllocator&) = delete;

    // It can be moved.
    PoolAllocator(PoolAllocator&&) noexcept = default;
    PoolAllocator& operator=(PoolAllocator&&) noexcept = default;
    
    T* allocate(size_t n) {
        if (n == 1 && !free_list_.empty()) {
            T* ptr = free_list_.back();
            free_list_.pop_back();
            return ptr;
        }
        return static_cast<T*>(std::malloc(sizeof(T) * n));
    }
    
    void deallocate(T* ptr, size_t n) {
        if (n == 1 && ptr >= pool_ && ptr < pool_ + pool_size_) {
            free_list_.push_back(ptr);
        } else {
            std::free(ptr);
        }
    }
    
private:
    T* pool_;
    size_t pool_size_;
    std::vector<T*> free_list_;
};

struct TickData {
    std::string symbol;
    double price;
    int64_t timestamp;
    int volume;
};

using FastTickVector = std::vector<TickData, PoolAllocator<TickData>>;

// 2. Lock-Free Data Structures
struct Order {
    std::string symbol;
    int quantity;
    double price;
    bool is_buy;
    uint64_t id;
    std::chrono::system_clock::time_point timestamp;
};

template<typename T>
class LockFreeQueue {
private:
    struct Node; // Forward declaration

    // Use shared_ptr to solve the ABA problem
    using SharedNodePtr = std::shared_ptr<Node>;

    struct Node {
        T data;
        SharedNodePtr next;
        Node(T d) : data(std::move(d)) {}
    };
    
    std::atomic<SharedNodePtr> head_;
    std::atomic<SharedNodePtr> tail_;
    
public:
    LockFreeQueue() {
        auto dummy = std::make_shared<Node>(T{});
        head_.store(dummy);
        tail_.store(dummy);
    }

    ~LockFreeQueue() = default; // smart pointers handle memory
    
    void enqueue(T item) {
        auto new_node = std::make_shared<Node>(std::move(item));
        SharedNodePtr old_tail;
        for (;;) {
            old_tail = tail_.load();
            // The thread that successfully updates the tail is responsible for linking the new node.
            // This prevents a race where a thread is preempted and links to a stale tail.
            if (tail_.compare_exchange_weak(old_tail, new_node)) {
                old_tail->next = new_node;
                return;
            }
        }
    }
    
    bool dequeue(T& result) {
        SharedNodePtr old_head;
        for (;;) {
            old_head = head_.load();
            auto old_tail = tail_.load();
            auto next = old_head->next;

            if (old_head == head_.load()) { // ensure head hasn't changed
                if (old_head == old_tail) { // queue is empty or tail is falling behind
                    if (!next) { // queue is empty
                        return false;
                    }
                    // tail is falling behind, try to advance it
                    tail_.compare_exchange_weak(old_tail, next);
                } else {
                    if (head_.compare_exchange_weak(old_head, next)) {
                        result = std::move(next->data);
                        return true;
                    }
                }
            }
        }
    }
};

LockFreeQueue<Order> orderQueue;

/* // 3. SIMD-Optimized Calculations
// NOTE: Requires specific architecture support (e.g., AVX2) and compiler flags (e.g., -mavx).
class SIMDCalculator {
public:
    // Vectorized portfolio value calculation
    static double calculatePortfolioValue(const std::vector<double>& quantities,
                                        const std::vector<double>& prices) {
        const size_t size = std::min(quantities.size(), prices.size());
        if (size == 0) return 0.0;
        const size_t simd_size = size & ~3; // Round down to multiple of 4
        
        __m256d sum = _mm256_setzero_pd();
        
        for (size_t i = 0; i < simd_size; i += 4) {
            __m256d q = _mm256_loadu_pd(&quantities[i]);
            __m256d p = _mm256_loadu_pd(&prices[i]);
            sum = _mm256_add_pd(sum, _mm256_mul_pd(q, p));
        }
        
        // Sum the components of the SIMD register
        double result[4];
        _mm256_storeu_pd(result, sum);
        double total = result[0] + result[1] + result[2] + result[3];
        
        // Handle remaining elements
        for (size_t i = simd_size; i < size; ++i) {
            total += quantities[i] * prices[i];
        }
        
        return total;
    }
}; */

// Concurrent Programming & Threading {#threading}
// 1. Thread-Safe Order Book
class OrderBook {
public:
    void addOrder(const Order& order) {
        std::unique_lock<std::shared_mutex> lock(mutex_);
        
        if (order.is_buy) {
            buyOrders_[order.price].push(order);
        } else {
            sellOrders_[order.price].push(order);
        }
        
        cv_.notify_all();
    }
    
    std::optional<Order> getBestBid() const {
        std::shared_lock<std::shared_mutex> lock(mutex_);
        
        if (buyOrders_.empty()) return std::nullopt;
        
        auto it = buyOrders_.rbegin(); // Highest price first
        if (it->second.empty()) return std::nullopt;
        
        return it->second.front();
    }
    
    std::optional<Order> getBestAsk() const {
        std::shared_lock<std::shared_mutex> lock(mutex_);
        
        if (sellOrders_.empty()) return std::nullopt;
        
        auto it = sellOrders_.begin(); // Lowest price first
        if (it->second.empty()) return std::nullopt;
        
        return it->second.front();
    }
    
    void waitForOrder() {
        std::unique_lock<std::shared_mutex> lock(mutex_);
        cv_.wait(lock, [this] { return !buyOrders_.empty() || !sellOrders_.empty(); });
    }
    
private:
    mutable std::shared_mutex mutex_;
    std::condition_variable_any cv_;
    std::map<double, std::queue<Order>> buyOrders_;
    std::map<double, std::queue<Order>> sellOrders_;
};

// 2. Producer-Consumer Pattern for Market Data
template<typename T>
class ThreadSafeQueue {
public:
    void push(T item) {
        std::lock_guard<std::mutex> lock(mutex_);
        queue_.push(std::move(item));
        cv_.notify_one();
    }
    
    bool pop(T& item) {
        std::unique_lock<std::mutex> lock(mutex_);
        cv_.wait(lock, [this] { return !queue_.empty() || shutdown_; });
        
        if (shutdown_ && queue_.empty()) {
            return false;
        }
        
        item = std::move(queue_.front());
        queue_.pop();
        return true;
    }
    
    void shutdown() {
        {
            std::lock_guard<std::mutex> lock(mutex_);
            shutdown_ = true;
        }
        cv_.notify_all();
    }
    
private:
    std::queue<T> queue_;
    std::mutex mutex_;
    std::condition_variable cv_;
    std::atomic<bool> shutdown_{false};
};

class MarketDataProcessor {
public:
    MarketDataProcessor() : running_(true) {
        // Start consumer threads
        for (int i = 0; i < 2; ++i) { // Reduced for example
            consumers_.emplace_back([this, i] { consumerThread(i); });
        }
        
        // Start producer thread
        producer_ = std::thread([this] { producerThread(); });
    }
    
    ~MarketDataProcessor() {
        running_ = false;
        dataQueue_.shutdown();
        
        if (producer_.joinable()) {
            producer_.join();
        }
        
        for (auto& consumer : consumers_) {
            if (consumer.joinable()) {
                consumer.join();
            }
        }
    }
    
private:
    void producerThread() {
        int counter = 0;
        while (running_ && counter < 10) { // Limit for example
            TickData tick{
                "AAPL",
                150.0 + (counter % 100) * 0.01,
                std::chrono::system_clock::now().time_since_epoch().count(),
                1000 + (counter % 500)
            };
            
            dataQueue_.push(tick);
            std::this_thread::sleep_for(std::chrono::milliseconds(10));
            ++counter;
        }
        // The destructor is responsible for the shutdown sequence.
        // The producer's only job is to produce data.
    }
    
    void consumerThread(int id) {
        TickData tick;
        while (dataQueue_.pop(tick)) {
            processTickData(tick, id);
        }
    }
    
    void processTickData(const TickData& tick, int consumerId) {
        std::this_thread::sleep_for(std::chrono::milliseconds(5));
        std::lock_guard<std::mutex> lock(printMutex_);
        std::cout << "Consumer " << consumerId << " processed: " 
                  << tick.symbol << " @ $" << tick.price << std::endl;
    }
    
    ThreadSafeQueue<TickData> dataQueue_;
    std::vector<std::thread> consumers_;
    std::thread producer_;
    std::atomic<bool> running_;
    std::mutex printMutex_;
};

// 3. Async Task Scheduling
class ThreadPool {
public:
    explicit ThreadPool(size_t numThreads) : stop_(false) {
        for (size_t i = 0; i < numThreads; ++i) {
            workers_.emplace_back([this] {
                for (;;) {
                    std::function<void()> task;
                    {
                        std::unique_lock<std::mutex> lock(queueMutex_);
                        cv_.wait(lock, [this] { return stop_ || !tasks_.empty(); });
                        
                        if (stop_ && tasks_.empty()) return;
                        
                        task = std::move(tasks_.front());
                        tasks_.pop();
                    }
                    task();
                }
            });
        }
    }
    
    ~ThreadPool() {
        {
            std::unique_lock<std::mutex> lock(queueMutex_);
            stop_ = true;
        }
        cv_.notify_all();
        
        for (std::thread& worker : workers_) {
            worker.join();
        }
    }
    
    template<typename F, typename... Args>
    auto enqueue(F&& f, Args&&... args) 
        -> std::future<std::invoke_result_t<F, Args...>> {
        
        using return_type = std::invoke_result_t<F, Args...>;
        
        auto task = std::make_shared<std::packaged_task<return_type()>>(
            std::bind(std::forward<F>(f), std::forward<Args>(args)...)
        );
        
        std::future<return_type> res = task->get_future();
        {
            std::unique_lock<std::mutex> lock(queueMutex_);
            
            if (stop_) {
                throw std::runtime_error("enqueue on stopped ThreadPool");
            }
            
            tasks_.emplace([task]() { (*task)(); });
        }
        cv_.notify_one();
        return res;
    }
    
private:
    std::vector<std::thread> workers_;
    std::queue<std::function<void()>> tasks_;
    std::mutex queueMutex_;
    std::condition_variable cv_;
    bool stop_;
};

// Financial Domain Applications {#financial-applications}
// 1. Options Pricing Engine
class BlackScholesCalculator {
public:
    struct OptionParams {
        double S;      // Current stock price
        double K;      // Strike price
        double T;      // Time to expiration
        double r;      // Risk-free rate
        double sigma;  // Volatility
        bool isCall;   // Call or Put option
    };
    
    static double calculatePrice(const OptionParams& params) {
        double d1 = (std::log(params.S / params.K) + 
                    (params.r + 0.5 * params.sigma * params.sigma) * params.T) /
                   (params.sigma * std::sqrt(params.T));
        
        double d2 = d1 - params.sigma * std::sqrt(params.T);
        
        if (params.isCall) {
            return params.S * normalCDF(d1) - 
                   params.K * std::exp(-params.r * params.T) * normalCDF(d2);
        } else {
            return params.K * std::exp(-params.r * params.T) * normalCDF(-d2) - 
                   params.S * normalCDF(-d1);
        }
    }
    
private:
    static double normalCDF(double x) {
        return 0.5 * (1.0 + std::erf(x / std::sqrt(2.0)));
    }
};

// Advanced Topics & Best Practices {#advanced-topics}
// 2. Template Metaprogramming for Financial Calculations
// Variadic templates for portfolio calculations
template<typename T>
T portfolio_value(T weight, T price) {
    return weight * price;
}

template<typename T, typename... Args>
T portfolio_value(T weight, T price, Args... args) {
    return (weight * price) + portfolio_value(args...);
}

int main() {
    std::cout << "--- C++17: Structured Bindings ---" << std::endl;
    auto [price, symbol, quantity] = parseTradeData("trade_data");
    std::cout << "Price: " << price << ", Symbol: " << symbol << ", Qty: " << quantity << std::endl;

    std::map<std::string, double> portfolio = {{"AAPL", 150.0}, {"GOOGL", 2800.0}};
    for (const auto& [sym, pr] : portfolio) {
        std::cout << sym << ": $" << pr << std::endl;
    }
    std::cout << std::endl;

    std::cout << "--- C++17: std::optional ---" << std::endl;
    PriceService service;
    service.addPrice("AAPL", 150.0);

    if (auto p = service.getPrice("AAPL")) {
        std::cout << "AAPL price: $" << *p << std::endl;
    } else {
        std::cout << "Price not found" << std::endl;
    }
    if (auto p = service.getPrice("MSFT")) {
        std::cout << "MSFT price: $" << *p << std::endl;
    } else {
        std::cout << "MSFT Price not found" << std::endl;
    }
    std::cout << std::endl;

    std::cout << "--- C++17: std::variant ---" << std::endl;
    InstrumentProcessor instrumentProcessor;
    FinancialInstrument stock = Stock{"GOOG", 2850.0};
    FinancialInstrument bond = Bond{"US-T", 1.5, 10};
    instrumentProcessor.process(stock);
    instrumentProcessor.process(bond);
    std::cout << std::endl;

    std::cout << "--- C++20: Concepts ---" << std::endl;
    double bs_price = blackScholesCall(100.0, 105.0, 0.05, 1.0, 0.2);
    std::cout << "Simplified Black-Scholes price: " << bs_price << std::endl;
    std::cout << std::endl;

    std::cout << "--- C++20: Coroutines ---" << std::endl;
    auto data_fetcher = fetchRealTimeData("AAPL");
    while(data_fetcher.next()) {
        std::cout << "Fetched price: " << data_fetcher.getCurrentPrice() << std::endl;
    }
    std::cout << std::endl;

    std::cout << "--- C++23: std::expected ---" << std::endl;
    TradingSystem system;
    auto result = system.executeTrade("AAPL", 10, 150.0);
    if (result) {
        std::cout << "Trade executed, cost: $" << *result << std::endl;
    } else {
        std::cout << "Trade failed" << std::endl;
    }
    auto result2 = system.executeTrade("GOOG", 100, 3000.0);
    if (result2) {
        std::cout << "Trade executed, cost: $" << *result2 << std::endl;
    } else {
        switch (result2.error()) {
            case TradeError::InsufficientFunds:
                std::cout << "Error: Insufficient funds" << std::endl;
                break;
            case TradeError::InvalidSymbol:
                std::cout << "Error: Invalid symbol" << std::endl;
                break;
            case TradeError::MarketClosed:
                std::cout << "Error: Market closed" << std::endl;
                break;
        }
    }
    std::cout << std::endl;

    std::cout << "--- Design Pattern: Factory ---" << std::endl;
    initializeFactory();
    auto stock_instrument = InstrumentFactory::create(InstrumentType::Stock, "MSFT", 300.0);
    if (stock_instrument) {
        std::cout << "Created instrument of type: " << stock_instrument->getType() 
                  << " with value: " << stock_instrument->calculateValue() << std::endl;
    }
    std::cout << std::endl;

/*     std::cout << "--- High-Performance: SIMD ---" << std::endl;
    std::vector<double> quantities = {100, 200, 50, 30, 10};
    std::vector<double> prices = {150.5, 2800.2, 300.0, 50.0, 120.0};
    double portfolio_value_simd = SIMDCalculator::calculatePortfolioValue(quantities, prices);
    std::cout << "Portfolio value (SIMD): " << portfolio_value_simd << std::endl;
    std::cout << std::endl; */

    std::cout << "--- Concurrency: Producer-Consumer ---" << std::endl;
    {
        MarketDataProcessor mdp;
        std::this_thread::sleep_for(std::chrono::seconds(2)); // Let it run for a bit
    }
    std::cout << std::endl;

    std::cout << "--- Concurrency: Thread Pool ---" << std::endl;
    ThreadPool pool(4);
    auto future_val = pool.enqueue([](int arg){ return arg * 2; }, 21);
    std::cout << "Thread pool future result: " << future_val.get() << std::endl;
    std::cout << std::endl;

    std::cout << "--- Financial App: Options Pricing ---" << std::endl;
    BlackScholesCalculator::OptionParams params = {100.0, 105.0, 1.0, 0.05, 0.2, true};
    double option_price = BlackScholesCalculator::calculatePrice(params);
    std::cout << "Black-Scholes Call Option Price: " << option_price << std::endl;
    std::cout << std::endl;

    std::cout << "--- Advanced: Variadic Template Portfolio Value ---" << std::endl;
    double pv = portfolio_value(0.5, 150.0, 0.3, 2800.0, 0.2, 300.0);
    std::cout << "Portfolio value: " << pv << std::endl;

    return 0;
}
