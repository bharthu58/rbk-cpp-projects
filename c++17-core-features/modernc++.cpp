// Modern C++ Mastery Guide: C++17-C++23 for Financial Applications
// Table of Contents
// Foundation: Modern C++ Features
// Design Patterns in Modern C++
// High-Performance Algorithms
// Concurrent Programming & Threading
// Network Programming
// Financial Domain Applications
// Advanced Topics & Best Practices
// Foundation: Modern C++ Features {#foundation}
// C++17 Core Features
// 1. Structured Bindings
#include <tuple>
#include <map>
#include <string>

// Financial data parsing
std::tuple<double, std::string, int> parseTradeData(const std::string& data) {
    return {100.50, "AAPL", 1000};
}

// Usage with structured bindings
auto [price, symbol, quantity] = parseTradeData("trade_data");
std::cout << "Price: " << price << ", Symbol: " << symbol << ", Qty: " << quantity << std::endl;

// With containers
std::map<std::string, double> portfolio = {{"AAPL", 150.0}, {"GOOGL", 2800.0}};
for (const auto& [symbol, price] : portfolio) {
    std::cout << symbol << ": $" << price << std::endl;
}
2. std::optional for Safe Value Handling
cpp
#include <optional>
#include <vector>
#include <algorithm>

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

// Usage
PriceService service;
service.addPrice("AAPL", 150.0);

if (auto price = service.getPrice("AAPL")) {
    std::cout << "AAPL price: $" << *price << std::endl;
} else {
    std::cout << "Price not found" << std::endl;
}
3. std::variant for Type-Safe Unions

#include <variant>
#include <string>

// Financial instrument representation
using FinancialInstrument = std::variant<
    struct Stock { std::string symbol; double price; },
    struct Bond { std::string issuer; double yield; int maturity; },
    struct Option { std::string underlying; double strike; bool isCall; }
>;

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
C++20 Features
1. Concepts for Better Templates
cpp
#include <concepts>
#include <type_traits>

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
2. Coroutines for Async Financial Data
cpp
#include <coroutine>
#include <chrono>
#include <thread>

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
        if (h.done()) return false;
        h.resume();
        return !h.done();
    }
};

MarketDataFetcher fetchRealTimeData(const std::string& symbol) {
    double basePrice = 100.0;
    for (int i = 0; i < 10; ++i) {
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
        basePrice += (rand() % 200 - 100) / 100.0; // Random price movement
        co_yield basePrice;
    }
}
C++23 Features
1. std::expected for Error Handling
cpp
#include <expected>
#include <string>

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

// Usage
TradingSystem system;
auto result = system.executeTrade("AAPL", 100, 150.0);

if (result) {
    std::cout << "Trade executed, cost: $" << *result << std::endl;
} else {
    switch (result.error()) {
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
Design Patterns in Modern C++ {#design-patterns}
1. Observer Pattern with Modern C++
cpp
#include <functional>
#include <vector>
#include <memory>
#include <algorithm>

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
2. Strategy Pattern for Trading Algorithms
cpp
#include <memory>
#include <vector>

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

// Usage
auto rsiStrategy = FunctionalStrategy(
    [](const std::vector<double>& prices) { 
        // RSI buy logic
        return prices.back() > 100.0; 
    },
    [](const std::vector<double>& prices) { 
        // RSI sell logic
        return prices.back() < 95.0; 
    }
);
3. Factory Pattern with Modern C++
cpp
#include <unordered_map>
#include <functional>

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

class Stock : public Instrument {
public:
    Stock(const std::string& symbol, double price) : symbol_(symbol), price_(price) {}
    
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
        creators_[type] = creator;
    }
    
    static std::unique_ptr<Instrument> create(InstrumentType type, 
                                            const std::string& symbol, 
                                            double price) {
        auto it = creators_.find(type);
        if (it != creators_.end()) {
            return it->second(symbol, price);
        }
        return nullptr;
    }
    
private:
    static std::unordered_map<InstrumentType, Creator> creators_;
};

// Initialize static member
std::unordered_map<InstrumentType, InstrumentFactory::Creator> InstrumentFactory::creators_;

// Registration
void initializeFactory() {
    InstrumentFactory::registerCreator(InstrumentType::Stock,
        [](const std::string& symbol, double price) {
            return std::make_unique<Stock>(symbol, price);
        });
}
High-Performance Algorithms {#algorithms}
1. Custom Allocators for Financial Data
cpp
#include <memory>
#include <vector>
#include <chrono>

template<typename T>
class PoolAllocator {
public:
    using value_type = T;
    
    PoolAllocator(size_t pool_size = 1000) : pool_size_(pool_size) {
        pool_ = static_cast<T*>(std::aligned_alloc(alignof(T), sizeof(T) * pool_size));
        free_list_.reserve(pool_size);
        for (size_t i = 0; i < pool_size; ++i) {
            free_list_.push_back(pool_ + i);
        }
    }
    
    ~PoolAllocator() {
        std::free(pool_);
    }
    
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

// Usage for high-frequency trading data
struct TickData {
    std::string symbol;
    double price;
    int64_t timestamp;
    int volume;
};

using FastTickVector = std::vector<TickData, PoolAllocator<TickData>>;
2. Lock-Free Data Structures
cpp
#include <atomic>
#include <memory>

template<typename T>
class LockFreeQueue {
private:
    struct Node {
        std::atomic<T*> data{nullptr};
        std::atomic<Node*> next{nullptr};
    };
    
    std::atomic<Node*> head_{new Node};
    std::atomic<Node*> tail_{head_.load()};
    
public:
    ~LockFreeQueue() {
        while (Node* const old_head = head_.load()) {
            head_.store(old_head->next);
            delete old_head;
        }
    }
    
    void enqueue(T item) {
        Node* new_node = new Node;
        T* data = new T(std::move(item));
        new_node->data.store(data);
        
        Node* prev_tail = tail_.exchange(new_node);
        prev_tail->next.store(new_node);
    }
    
    bool dequeue(T& result) {
        Node* head = head_.load();
        Node* next = head->next.load();
        
        if (next == nullptr) {
            return false;
        }
        
        T* data = next->data.load();
        if (data == nullptr) {
            return false;
        }
        
        result = *data;
        delete data;
        head_.store(next);
        delete head;
        return true;
    }
};

// Usage for order processing
struct Order {
    std::string symbol;
    int quantity;
    double price;
    bool is_buy;
};

LockFreeQueue<Order> orderQueue;
3. SIMD-Optimized Calculations
cpp
#include <immintrin.h>
#include <vector>
#include <algorithm>

class SIMDCalculator {
public:
    // Vectorized portfolio value calculation
    static double calculatePortfolioValue(const std::vector<double>& quantities,
                                        const std::vector<double>& prices) {
        const size_t size = std::min(quantities.size(), prices.size());
        const size_t simd_size = size & ~3; // Round down to multiple of 4
        
        __m256d sum = _mm256_setzero_pd();
        
        for (size_t i = 0; i < simd_size; i += 4) {
            __m256d q = _mm256_load_pd(&quantities[i]);
            __m256d p = _mm256_load_pd(&prices[i]);
            __m256d product = _mm256_mul_pd(q, p);
            sum = _mm256_add_pd(sum, product);
        }
        
        // Sum the components of the SIMD register
        double result[4];
        _mm256_store_pd(result, sum);
        double total = result[0] + result[1] + result[2] + result[3];
        
        // Handle remaining elements
        for (size_t i = simd_size; i < size; ++i) {
            total += quantities[i] * prices[i];
        }
        
        return total;
    }
    
    // Vectorized moving average calculation
    static std::vector<double> calculateMovingAverage(const std::vector<double>& prices, 
                                                    size_t window) {
        std::vector<double> result;
        result.reserve(prices.size());
        
        for (size_t i = window - 1; i < prices.size(); ++i) {
            double sum = 0.0;
            const size_t start = i - window + 1;
            const size_t simd_count = window & ~3;
            
            __m256d sum_vec = _mm256_setzero_pd();
            
            for (size_t j = 0; j < simd_count; j += 4) {
                __m256d vals = _mm256_load_pd(&prices[start + j]);
                sum_vec = _mm256_add_pd(sum_vec, vals);
            }
            
            double temp[4];
            _mm256_store_pd(temp, sum_vec);
            sum = temp[0] + temp[1] + temp[2] + temp[3];
            
            for (size_t j = simd_count; j < window; ++j) {
                sum += prices[start + j];
            }
            
            result.push_back(sum / window);
        }
        
        return result;
    }
};
Concurrent Programming & Threading {#threading}
1. Thread-Safe Order Book
cpp
#include <thread>
#include <mutex>
#include <shared_mutex>
#include <condition_variable>
#include <queue>
#include <map>

struct Order {
    uint64_t id;
    std::string symbol;
    double price;
    int quantity;
    bool is_buy;
    std::chrono::system_clock::time_point timestamp;
};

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
2. Producer-Consumer Pattern for Market Data
cpp
#include <thread>
#include <queue>
#include <mutex>
#include <condition_variable>
#include <atomic>

template<typename T>
class ThreadSafeQueue {
public:
    void push(T item) {
        std::lock_guard<std::mutex> lock(mutex_);
        queue_.push(item);
        cv_.notify_one();
    }
    
    bool pop(T& item) {
        std::unique_lock<std::mutex> lock(mutex_);
        cv_.wait(lock, [this] { return !queue_.empty() || shutdown_; });
        
        if (shutdown_ && queue_.empty()) {
            return false;
        }
        
        item = queue_.front();
        queue_.pop();
        return true;
    }
    
    void shutdown() {
        std::lock_guard<std::mutex> lock(mutex_);
        shutdown_ = true;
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
        for (int i = 0; i < 4; ++i) {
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
        while (running_) {
            TickData tick{
                "AAPL",
                150.0 + (counter % 100) * 0.01,
                std::chrono::system_clock::now(),
                1000 + (counter % 500)
            };
            
            dataQueue_.push(tick);
            std::this_thread::sleep_for(std::chrono::milliseconds(10));
            ++counter;
        }
    }
    
    void consumerThread(int id) {
        TickData tick;
        while (dataQueue_.pop(tick)) {
            // Process tick data
            processTickData(tick, id);
        }
    }
    
    void processTickData(const TickData& tick, int consumerId) {
        // Simulate processing time
        std::this_thread::sleep_for(std::chrono::milliseconds(5));
        
        // Update statistics, calculate indicators, etc.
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
3. Async Task Scheduling
cpp
#include <future>
#include <thread>
#include <functional>
#include <queue>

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
        -> std::future<typename std::result_of<F(Args...)>::type> {
        
        using return_type = typename std::result_of<F(Args...)>::type;
        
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

// Usage for parallel risk calculations
class RiskCalculator {
public:
    RiskCalculator() : pool_(std::thread::hardware_concurrency()) {}
    
    std::future<double> calculateVaR(const std::vector<double>& returns, 
                                   double confidence) {
        return pool_.enqueue([returns, confidence]() -> double {
            // Monte Carlo VaR calculation
            std::vector<double> sortedReturns = returns;
            std::sort(sortedReturns.begin(), sortedReturns.end());
            
            size_t index = static_cast<size_t>((1.0 - confidence) * sortedReturns.size());
            return sortedReturns[index];
        });
    }
    
private:
    ThreadPool pool_;
};
Network Programming {#networking}
1. Async TCP Client for Market Data
cpp
#include <boost/asio.hpp>
#include <boost/bind.hpp>
#include <iostream>
#include <string>

class MarketDataClient {
public:
    MarketDataClient(boost::asio::io_context& io_context,
                    const std::string& host,
                    const std::string& port)
        : socket_(io_context), resolver_(io_context) {
        
        auto endpoints = resolver_.resolve(host, port);
        boost::asio::async_connect(socket_, endpoints,
            boost::bind(&MarketDataClient::handle_connect, this,
                boost::asio::placeholders::error));
    }
    
    void sendRequest(const std::string& symbol) {
        std::string request = "GET_PRICE:" + symbol + "\n";
        boost::asio::async_write(socket_,
            boost::asio::buffer(request),
            boost::bind(&MarketDataClient::handle_write, this,
                boost::asio::placeholders::error,
                boost::asio::placeholders::bytes_transferred));
    }
    
private:
    void handle_connect(const boost::system::error_code& error) {
        if (!error) {
            std::cout << "Connected to market data server" << std::endl;
            start_receive();
        } else {
            std::cout << "Connection failed: " << error.message() << std::endl;
        }
    }
    
    void start_receive() {
        boost::asio::async_read_until(socket_,
            boost::asio::dynamic_buffer(buffer_), '\n',
            boost::bind(&MarketDataClient::handle_read, this,
                boost::asio::placeholders::error,
                boost::asio::placeholders::bytes_transferred));
    }
    
    void handle_read(const boost::system::error_code& error, size_t bytes_transferred) {
        if (!error) {
            std::string message(buffer_.substr(0, bytes_transferred));
            buffer_.erase(0, bytes_transferred);
            
            // Parse market data message
            parseMarketData(message);
            
            // Continue receiving
            start_receive();
        } else {
            std::cout << "Read error: " << error.message() << std::endl;
        }
    }
    
    void handle_write(const boost::system::error_code& error, size_t bytes_transferred) {
        if (error) {
            std::cout << "Write error: " << error.message() << std::endl;
        }
    }
    
    void parseMarketData(const std::string& message) {
        // Parse format: "SYMBOL:PRICE:VOLUME:TIMESTAMP"
        std::istringstream iss(message);
        std::string token;
        std::vector<std::string> tokens;
        
        while (std::getline(iss, token, ':')) {
            tokens.push_back(token);
        }
        
        if (tokens.size() >= 4) {
            std::string symbol = tokens[0];
            double price = std::stod(tokens[1]);
            int volume = std::stoi(tokens[2]);
            
            std::cout << "Received: " << symbol << " @ $" << price 
                      << " Volume: " << volume << std::endl;
            
            // Notify observers or update internal state
            onMarketDataReceived(symbol, price, volume);
        }
    }
    
    void onMarketDataReceived(const std::string& symbol, double price, int volume) {
        // Process received market data
        // Update internal price cache, notify subscribers, etc.
    }
    
    boost::asio::ip::tcp::socket socket_;
    boost::asio::ip::tcp::resolver resolver_;
    std::string buffer_;
};
2. WebSocket Client for Real-Time Data
cpp
#include <boost/beast/core.hpp>
#include <boost/beast/websocket.hpp>
#include <boost/asio/connect.hpp>
#include <boost/asio/ip/tcp.hpp>
#include <nlohmann/json.hpp>
#include <thread>

namespace beast = boost::beast;
namespace http = beast::http;
namespace websocket = beast::websocket;
namespace net = boost::asio;
using tcp = net::ip::tcp;
using json = nlohmann::json;

class WebSocketClient {
public:
    WebSocketClient() : resolver_(ioc_), ws_(ioc_) {}
    
    void connect(const std::string& host, const std::string& port, const std::string& target) {
        try {
            auto const results = resolver_.resolve(host, port);
            auto ep = net::connect(ws_.next_layer(), results);
            
            std::string host_port = host + ':' + std::to_string(ep.port());
            ws_.set_option(websocket::stream_base::decorator(
                [](websocket::request_type& req) {
                    req.set(http::field::user_agent, "TradingBot/1.0");
                }));
            
            ws_.handshake(host_port, target);
            
            // Start the read loop
            std::thread([this] { readLoop(); }).detach();
            
        } catch (std::exception const& e) {
            std::cerr << "Connection error: " << e.what() << std::endl;
        }
    }
    
    void subscribe(const std::vector<std::string>& symbols) {
        json request = {
            {"action", "subscribe"},
            {"symbols", symbols}
        };
        
        std::string message = request.dump();
        ws_.write(net::buffer(message));
    }
    
    void close() {
        ws_.close(websocket::close_code::normal);
    }
    
private:
    void readLoop() {
        try {
            while (true) {
                beast::flat_buffer buffer;
                ws_.read(buffer);
                
                std::string message = beast::make_printable(buffer.data()).data();
                handleMessage(message);
            }
        } catch (std::exception const& e) {
            std::cerr << "Read error: " << e.what() << std::endl;
        }
    }
    
    void handleMessage(const std::string& message) {
        try {
            json data = json::parse(message);
            
            if (data.contains("symbol") && data.contains("price")) {
                std::string symbol = data["symbol"];
                double price = data["price"];
                double volume = data.value("volume", 0.0);
                
                onPriceUpdate(symbol, price, volume);
            }
        } catch (const json::exception& e) {
            std::cerr << "JSON parsing error: " << e.what() << std::endl;
        }
    }
    
    void onPriceUpdate(const std::string& symbol, double price, double volume) {
        std::cout << "Price update: " << symbol << " = $" << price 
                  << " Volume: " << volume << std::endl;
        
        // Process the price update
        // Update cache, trigger algorithms, etc.
    }
    
    net::io_context ioc_;
    tcp::resolver resolver_;
    websocket::stream<tcp::socket> ws_;
};
3. High-Performance UDP Market Data Feed
cpp
#include <boost/asio.hpp>
#include <array>
#include <thread>
#include <atomic>

#pragma pack(push, 1)
struct MarketDataPacket {
    char symbol[8];
    double price;
    uint32_t volume;
    uint64_t timestamp;
    uint16_t sequence;
};
#pragma pack(pop)

class UDPMarketDataReceiver {
public:
    UDPMarketDataReceiver(boost::asio::io_context& io_context, 
                         const std::string& multicast_address,
                         const std::string& port)
        : socket_(io_context), endpoint_(boost::asio::ip::address::from_string(multicast_address), 
                                       std::stoi(port)) {
        
        socket_.open(endpoint_.protocol());
        socket_.set_option(boost::asio::ip::udp::socket::reuse_address(true));
        socket_.bind(endpoint_);
        
        // Join multicast group
        socket_.set_option(boost::asio::ip::multicast::join_group(
            boost::asio::ip::address::from_string(multicast_address)));
        
        start_receive();
    }
    
    void start_receive() {
        socket_.async_receive_from(
            boost::asio::buffer(recv_buffer_), sender_endpoint_,
            [this](boost::system::error_code ec, std::size_t bytes_recvd) {
                if (!ec && bytes_recvd == sizeof(MarketDataPacket)) {
                    handlePacket();
                }
                start_receive();
            });
    }
    
    void handlePacket() {
        MarketDataPacket* packet = reinterpret_cast<MarketDataPacket*>(recv_buffer_.data());
        
        // Convert network byte order if necessary
        std::string symbol(packet->symbol, 8);
        symbol.erase(symbol.find('\0')); // Remove null terminator
        
        double price = packet->price;
        uint32_t volume = packet->volume;
        uint64_t timestamp = packet->timestamp;
        uint16_t sequence = packet->sequence;
        
        // Check for packet loss
        if (last_sequence_ != 0 && sequence != last_sequence_ + 1) {
            std::cout << "Packet loss detected. Expected: " << (last_sequence_ + 1) 
                      << ", Got: " << sequence << std::endl;
        }
        last_sequence_ = sequence;
        
        processMarketData(symbol, price, volume, timestamp);
    }
    
private:
    void processMarketData(const std::string& symbol, double price, 
                          uint32_t volume, uint64_t timestamp) {
        // High-frequency processing
        // Update order book, calculate indicators, etc.
        
        // Example: Update price cache with lock-free operations
        auto it = price_cache_.find(symbol);
        if (it != price_cache_.end()) {
            it->second.store(price, std::memory_order_relaxed);
        }
    }
    
    boost::asio::ip::udp::socket socket_;
    boost::asio::ip::udp::endpoint endpoint_;
    boost::asio::ip::udp::endpoint sender_endpoint_;
    std::array<char, sizeof(MarketDataPacket)> recv_buffer_;
    uint16_t last_sequence_ = 0;
    std::unordered_map<std::string, std::atomic<double>> price_cache_;
};
Financial Domain Applications {#financial-applications}
1. Options Pricing Engine
cpp
#include <cmath>
#include <random>
#include <vector>
#include <execution>
#include <algorithm>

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
    
    static double calculateDelta(const OptionParams& params) {
        double d1 = (std::log(params.S / params.K) + 
                    (params.r + 0.5 * params.sigma * params.sigma) * params.T) /
                   (params.sigma * std::sqrt(params.T));
        
        return params.isCall ? normalCDF(d1) : normalCDF(d1) - 1.0;
    }
    
    static double calculateGamma(const OptionParams& params) {
        double d1 = (std::log(params.S / params.K) + 
                    (params.r + 0.5 * params.sigma * params.sigma) * params.T) /
                   (params.sigma * std::sqrt(params.T));
        
        return normalPDF(d1) / (params.S * params.sigma * std::sqrt(params.T));
    }
    
private:
    static double normalCDF(double x) {
        return 0.5 * (1.0 + std::erf(x / std::sqrt(2.0)));
    }
    
    static double normalPDF(double x) {
        return std::exp(-0.5 * x * x) / std::sqrt(2.0 * M_PI);
    }
};

// Monte Carlo Options Pricer
class MonteCarloOptionsPricer {
public:
    static double priceOption(const BlackScholesCalculator::OptionParams& params,
                             int numSimulations = 100000) {
        std::random_device rd;
        std::mt19937 gen(rd());
        std::normal_distribution<> dis(0.0, 1.0);
        
        std::vector<double> payoffs(numSimulations);
        
        // Parallel execution for better performance
        std::for_each(std::execution::par_unseq, payoffs.begin(), payoffs.end(),
            [&](double& payoff) {
                double z = dis(gen);
                double S_T = params.S * std::exp((params.r - 0.5 * params.sigma * params.sigma) * params.T +
                                                params.sigma * std::sqrt(params.T) * z);
                
                if (params.isCall) {
                    payoff = std::max(S_T - params.K, 0.0);
                } else {
                    payoff = std::max(params.K - S_T, 0.0);
                }
            });
        
        double averagePayoff = std::accumulate(payoffs.begin(), payoffs.end(), 0.0) / numSimulations;
        return std::exp(-params.r * params.T) * averagePayoff;
    }
};
2. Portfolio Risk Management System
cpp
#include <Eigen/Dense>
#include <vector>
#include <unordered_map>

class PortfolioRiskManager {
public:
    struct Position {
        std::string symbol;
        double quantity;
        double currentPrice;
        double averageCost;
    };
    
    struct RiskMetrics {
        double portfolioValue;
        double dailyVaR;
        double expectedShortfall;
        double portfolioVolatility;
        double sharpeRatio;
        double maxDrawdown;
    };
    
    void addPosition(const Position& position) {
        positions_[position.symbol] = position;
    }
    
    void updatePrice(const std::string& symbol, double price) {
        auto it = positions_.find(symbol);
        if (it != positions_.end()) {
            it->second.currentPrice = price;
        }
    }
    
    RiskMetrics calculateRiskMetrics(const std::vector<std::vector<double>>& returns,
                                   double riskFreeRate = 0.02) {
        RiskMetrics metrics;
        
        // Calculate portfolio value
        metrics.portfolioValue = 0.0;
        for (const auto& [symbol, position] : positions_) {
            metrics.portfolioValue += position.quantity * position.currentPrice;
        }
        
        // Calculate portfolio returns
        std::vector<double> portfolioReturns = calculatePortfolioReturns(returns);
        
        // Calculate VaR (95% confidence level)
        metrics.dailyVaR = calculateVaR(portfolioReturns, 0.05);
        
        // Calculate Expected Shortfall
        metrics.expectedShortfall = calculateExpectedShortfall(portfolioReturns, 0.05);
        
        // Calculate portfolio volatility
        metrics.portfolioVolatility = calculateVolatility(portfolioReturns);
        
        // Calculate Sharpe ratio
        double portfolioReturn = std::accumulate(portfolioReturns.begin(), 
                                               portfolioReturns.end(), 0.0) / portfolioReturns.size();
        metrics.sharpeRatio = (portfolioReturn - riskFreeRate) / metrics.portfolioVolatility;
        
        // Calculate maximum drawdown
        metrics.maxDrawdown = calculateMaxDrawdown(portfolioReturns);
        
        return metrics;
    }
    
private:
    std::vector<double> calculatePortfolioReturns(const std::vector<std::vector<double>>& returns) {
        if (returns.empty()) return {};
        
        std::vector<double> portfolioReturns;
        portfolioReturns.reserve(returns[0].size());
        
        // Calculate weights
        std::vector<double> weights;
        double totalValue = 0.0;
        
        for (const auto& [symbol, position] : positions_) {
            double positionValue = position.quantity * position.currentPrice;
            totalValue += positionValue;
        }
        
        for (const auto& [symbol, position] : positions_) {
            double weight = (position.quantity * position.currentPrice) / totalValue;
            weights.push_back(weight);
        }
        
        // Calculate portfolio returns
        for (size_t i = 0; i < returns[0].size(); ++i) {
            double portfolioReturn = 0.0;
            for (size_t j = 0; j < returns.size() && j < weights.size(); ++j) {
                portfolioReturn += weights[j] * returns[j][i];
            }
            portfolioReturns.push_back(portfolioReturn);
        }
        
        return portfolioReturns;
    }
    
    double calculateVaR(const std::vector<double>& returns, double alpha) {
        std::vector<double> sortedReturns = returns;
        std::sort(sortedReturns.begin(), sortedReturns.end());
        
        size_t index = static_cast<size_t>(alpha * sortedReturns.size());
        return -sortedReturns[index]; // VaR is typically reported as positive
    }
    
    double calculateExpectedShortfall(const std::vector<double>& returns, double alpha) {
        std::vector<double> sortedReturns = returns;
        std::sort(sortedReturns.begin(), sortedReturns.end());
        
        size_t cutoff = static_cast<size_t>(alpha * sortedReturns.size());
        double sum = 0.0;
        
        for (size_t i = 0; i < cutoff; ++i) {
            sum += sortedReturns[i];
        }
        
        return -sum / cutoff; // ES is typically reported as positive
    }
    
    double calculateVolatility(const std::vector<double>& returns) {
        if (returns.empty()) return 0.0;
        
        double mean = std::accumulate(returns.begin(), returns.end(), 0.0) / returns.size();
        double variance = 0.0;
        
        for (double ret : returns) {
            variance += (ret - mean) * (ret - mean);
        }
        
        return std::sqrt(variance / (returns.size() - 1));
    }
    
    double calculateMaxDrawdown(const std::vector<double>& returns) {
        if (returns.empty()) return 0.0;
        
        double cumulative = 1.0;
        double peak = 1.0;
        double maxDrawdown = 0.0;
        
        for (double ret : returns) {
            cumulative *= (1.0 + ret);
            peak = std::max(peak, cumulative);
            double drawdown = (peak - cumulative) / peak;
            maxDrawdown = std::max(maxDrawdown, drawdown);
        }
        
        return maxDrawdown;
    }
    
    std::unordered_map<std::string, Position> positions_;
};
3. Order Management System
cpp
#include <chrono>
#include <queue>
#include <unordered_set>

enum class OrderStatus {
    New,
    PartiallyFilled,
    Filled,
    Cancelled,
    Rejected
};

enum class OrderType {
    Market,
    Limit,
    Stop,
    StopLimit
};

class Order {
public:
    Order(uint64_t id, const std::string& symbol, OrderType type, 
          bool isBuy, double quantity, double price = 0.0)
        : id_(id), symbol_(symbol), type_(type), isBuy_(isBuy),
          quantity_(quantity), price_(price), filledQuantity_(0.0),
          status_(OrderStatus::New), 
          timestamp_(std::chrono::system_clock::now()) {}
    
    // Getters
    uint64_t getId() const { return id_; }
    const std::string& getSymbol() const { return symbol_; }
    OrderType getType() const { return type_; }
    bool isBuy() const { return isBuy_; }
    double getQuantity() const { return quantity_; }
    double getPrice() const { return price_; }
    double getFilledQuantity() const { return filledQuantity_; }
    OrderStatus getStatus() const { return status_; }
    
    // Order management
    void fill(double quantity, double price) {
        filledQuantity_ += quantity;
        if (filledQuantity_ >= quantity_) {
            status_ = OrderStatus::Filled;
        } else {
            status_ = OrderStatus::PartiallyFilled;
        }
        
        fills_.emplace_back(quantity, price, std::chrono::system_clock::now());
    }
    
    void cancel() {
        if (status_ == OrderStatus::New || status_ == OrderStatus::PartiallyFilled) {
            status_ = OrderStatus::Cancelled;
        }
    }
    
    void reject() {
        status_ = OrderStatus::Rejected;
    }
    
    double getRemainingQuantity() const {
        return quantity_ - filledQuantity_;
    }
    
private:
    uint64_t id_;
    std::string symbol_;
    OrderType type_;
    bool isBuy_;
    double quantity_;
    double price_;
    double filledQuantity_;
    OrderStatus status_;
    std::chrono::system_clock::time_point timestamp_;
    
    struct Fill {
        double quantity;
        double price;
        std::chrono::system_clock::time_point timestamp;
        
        Fill(double q, double p, std::chrono::system_clock::time_point t)
            : quantity(q), price(p), timestamp(t) {}
    };
    
    std::vector<Fill> fills_;
};

class OrderManager {
public:
    uint64_t submitOrder(const std::string& symbol, OrderType type,
                        bool isBuy, double quantity, double price = 0.0) {
        uint64_t orderId = nextOrderId_++;
        auto order = std::make_shared<Order>(orderId, symbol, type, isBuy, quantity, price);
        
        orders_[orderId] = order;
        
        // Validate order
        if (validateOrder(order)) {
            // Route to appropriate exchange/market
            routeOrder(order);
        } else {
            order->reject();
        }
        
        return orderId;
    }
    
    bool cancelOrder(uint64_t orderId) {
        auto it = orders_.find(orderId);
        if (it != orders_.end()) {
            it->second->cancel();
            return true;
        }
        return false;
    }
    
    std::shared_ptr<Order> getOrder(uint64_t orderId) const {
        auto it = orders_.find(orderId);
        return (it != orders_.end()) ? it->second : nullptr;
    }
    
    std::vector<std::shared_ptr<Order>> getActiveOrders() const {
        std::vector<std::shared_ptr<Order>> activeOrders;
        
        for (const auto& [id, order] : orders_) {
            if (order->getStatus() == OrderStatus::New || 
                order->getStatus() == OrderStatus::PartiallyFilled) {
                activeOrders.push_back(order);
            }
        }
        
        return activeOrders;
    }
    
    void processMarketData(const std::string& symbol, double price) {
        // Check for stop orders that should be triggered
        for (auto& [id, order] : orders_) {
            if (order->getSymbol() == symbol && 
                (order->getType() == OrderType::Stop || order->getType() == OrderType::StopLimit)) {
                
                bool shouldTrigger = false;
                if (order->isBuy() && price >= order->getPrice()) {
                    shouldTrigger = true;
                } else if (!order->isBuy() && price <= order->getPrice()) {
                    shouldTrigger = true;
                }
                
                if (shouldTrigger) {
                    triggerStopOrder(order, price);
                }
            }
        }
    }
    
private:
    bool validateOrder(std::shared_ptr<Order> order) {
        // Basic validation
        if (order->getQuantity() <= 0) return false;
        if (order->getSymbol().empty()) return false;
        
        // Check for duplicate orders
        if (duplicateOrders_.count(order->getId())) return false;
        
        // Risk checks
        if (!performRiskChecks(order)) return false;
        
        return true;
    }
    
    bool performRiskChecks(std::shared_ptr<Order> order) {
        // Position limit checks
        double currentPosition = getCurrentPosition(order->getSymbol());
        double newPosition = currentPosition + 
                           (order->isBuy() ? order->getQuantity() : -order->getQuantity());
        
        if (std::abs(newPosition) > maxPositionLimit_) {
            return false;
        }
        
        // Order value checks
        double orderValue = order->getQuantity() * order->getPrice();
        if (orderValue > maxOrderValue_) {
            return false;
        }
        
        return true;
    }
    
    void routeOrder(std::shared_ptr<Order> order) {
        // Route order to appropriate exchange
        // This would integrate with exchange APIs
        
        // For simulation, we'll just mark as routed
        std::cout << "Routing order " << order->getId() 
                  << " for " << order->getSymbol() << std::endl;
    }
    
    void triggerStopOrder(std::shared_ptr<Order> order, double currentPrice) {
        if (order->getType() == OrderType::Stop) {
            // Convert to market order
            std::cout << "Stop order " << order->getId() 
                      << " triggered at price " << currentPrice << std::endl;
            // Execute as market order
        } else if (order->getType() == OrderType::StopLimit) {
            // Convert to limit order
            std::cout << "Stop-limit order " << order->getId() 
                      << " triggered, placing limit order" << std::endl;
            // Place limit order at specified price
        }
    }
    
    double getCurrentPosition(const std::string& symbol) {
        // Calculate current position from filled orders
        double position = 0.0;
        for (const auto& [id, order] : orders_) {
            if (order->getSymbol() == symbol && 
                order->getStatus() == OrderStatus::Filled) {
                position += order->isBuy() ? order->getFilledQuantity() : -order->getFilledQuantity();
            }
        }
        return position;
    }
    
    std::unordered_map<uint64_t, std::shared_ptr<Order>> orders_;
    std::unordered_set<uint64_t> duplicateOrders_;
    std::atomic<uint64_t> nextOrderId_{1};
    
    // Risk limits
    double maxPositionLimit_ = 10000.0;
    double maxOrderValue_ = 1000000.0;
};
Advanced Topics & Best Practices {#advanced-topics}
1. Memory Management and Custom Allocators
cpp
#include <memory_resource>
#include <array>

// Custom memory pool for high-frequency trading
class TradingMemoryPool {
public:
    explicit TradingMemoryPool(size_t pool_size = 1024 * 1024) // 1MB default
        : pool_(pool_size), resource_(&pool_) {}
    
    template<typename T>
    T* allocate(size_t count = 1) {
        return static_cast<T*>(resource_.allocate(sizeof(T) * count, alignof(T)));
    }
    
    template<typename T>
    void deallocate(T* ptr, size_t count = 1) {
        resource_.deallocate(ptr, sizeof(T) * count, alignof(T));
    }
    
    // Get polymorphic memory resource
    std::pmr::memory_resource* getResource() { return &resource_; }
    
private:
    std::pmr::monotonic_buffer_resource pool_;
    std::pmr::unsynchronized_pool_resource resource_;
};

// Usage with PMR containers
class HighFrequencyTrader {
public:
    HighFrequencyTrader() : memoryPool_(1024 * 1024) {
        // Use custom allocator for performance-critical containers
        orders_ = std::pmr::vector<Order*>(memoryPool_.getResource());
        priceCache_ = std::pmr::unordered_map<std::string, double>(memoryPool_.getResource());
    }
    
private:
    TradingMemoryPool memoryPool_;
    std::pmr::vector<Order*> orders_;
    std::pmr::unordered_map<std::string, double> priceCache_;
};
2. Template Metaprogramming for Financial Calculations
cpp
#include <type_traits>
#include <concepts>

// Compile-time mathematical constants
template<typename T>
constexpr T pi_v = T(3.1415926535897932384626433832795);

template<typename T>
constexpr T e_v = T(2.7182818284590452353602874713527);

// Type traits for financial instruments
template<typename T>
struct is_numeric : std::conjunction<std::is_arithmetic<T>, std::negation<std::is_same<T, bool>>> {};

template<typename T>
inline constexpr bool is_numeric_v = is_numeric<T>::value;

// SFINAE for financial calculations
template<typename T>
std::enable_if_t<is_numeric_v<T>, T>
compound_interest(T principal, T rate, T periods) {
    return principal * std::pow(1 + rate, periods);
}

// Concepts for modern C++20 approach
template<typename T>
concept FinancialNumeric = std::floating_point<T> || std::integral<T>;

template<FinancialNumeric T>
T present_value(T future_value, T discount_rate, T periods) {
    return future_value / std::pow(1 + discount_rate, periods);
}

// Template specialization for different precision requirements
template<typename T>
class FinancialCalculator {
public:
    static T blackScholes(T S, T K, T r, T T, T sigma, bool isCall);
};

// High precision specialization
template<>
class FinancialCalculator<long double> {
public:
    static long double blackScholes(long double S, long double K, long double r, 
                                   long double T, long double sigma, bool isCall) {
        // Use high-precision algorithms
        return 0.0L; // Implementation details
    }
};

// Variadic templates for portfolio calculations
template<typename T, typename... Args>
T portfolio_value(T weight, T price, Args... args) {
    if constexpr (sizeof...(args) == 0) {
        return weight * price;
    } else {
