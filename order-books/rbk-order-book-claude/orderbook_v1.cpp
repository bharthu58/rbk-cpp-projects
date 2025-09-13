#include <iostream>
#include <map>
#include <unordered_map>
#include <memory>
#include <vector>
#include <string>
#include <chrono>
#include <queue>
#include <functional>
#include <algorithm>
#include <optional>
#include <variant>

// Modern C++ Order Book Implementation
namespace OrderBookSystem {

using OrderId = std::uint64_t;
using Price = std::int64_t;  // Price in ticks (e.g., cents)
using Quantity = std::uint64_t;
using Timestamp = std::chrono::time_point<std::chrono::steady_clock>;

enum class Side { BUY, SELL };
enum class OrderType { LIMIT, MARKET, STOP };
enum class TimeInForce { GTC, IOC, FOK, DAY };

// Order structure
struct Order {
    OrderId id;
    std::string symbol;
    Side side;
    OrderType type;
    Price price;
    Quantity quantity;
    Quantity filled_quantity = 0;
    TimeInForce time_in_force;
    Timestamp timestamp;
    std::string client_id;
    
    Order(OrderId id, const std::string& symbol, Side side, OrderType type,
          Price price, Quantity quantity, TimeInForce tif = TimeInForce::GTC,
          const std::string& client_id = "")
        : id(id), symbol(symbol), side(side), type(type), price(price),
          quantity(quantity), time_in_force(tif), client_id(client_id),
          timestamp(std::chrono::steady_clock::now()) {}
          
    Quantity remaining_quantity() const {
        return quantity - filled_quantity;
    }
    
    bool is_complete() const {
        return filled_quantity >= quantity;
    }
};

// Trade execution result
struct Trade {
    OrderId buy_order_id;
    OrderId sell_order_id;
    Price price;
    Quantity quantity;
    Timestamp timestamp;
    
    Trade(OrderId buy_id, OrderId sell_id, Price price, Quantity qty)
        : buy_order_id(buy_id), sell_order_id(sell_id), price(price),
          quantity(qty), timestamp(std::chrono::steady_clock::now()) {}
};

// Order book events
struct OrderAdded { std::shared_ptr<Order> order; };
struct OrderCanceled { OrderId order_id; };
struct OrderModified { OrderId order_id; Quantity new_quantity; Price new_price; };
struct TradeExecuted { Trade trade; };

using OrderBookEvent = std::variant<OrderAdded, OrderCanceled, OrderModified, TradeExecuted>;

// Price level for order book
class PriceLevel {
private:
    Price price_;
    std::vector<std::shared_ptr<Order>> orders_;
    Quantity total_quantity_ = 0;
    
public:
    explicit PriceLevel(Price price) : price_(price) {}
    
    void add_order(std::shared_ptr<Order> order) {
        orders_.push_back(order);
        total_quantity_ += order->remaining_quantity();
    }
    
    void remove_order(OrderId order_id) {
        auto it = std::find_if(orders_.begin(), orders_.end(),
            [order_id](const auto& order) { return order->id == order_id; });
        
        if (it != orders_.end()) {
            total_quantity_ -= (*it)->remaining_quantity();
            orders_.erase(it);
        }
    }
    
    std::optional<std::shared_ptr<Order>> get_best_order() {
        // Remove completed orders
        orders_.erase(std::remove_if(orders_.begin(), orders_.end(),
            [](const auto& order) { return order->is_complete(); }), orders_.end());
            
        return orders_.empty() ? std::nullopt : std::make_optional(orders_.front());
    }
    
    Price price() const { return price_; }
    Quantity total_quantity() const { return total_quantity_; }
    bool empty() const { return orders_.empty() || total_quantity_ == 0; }
    const std::vector<std::shared_ptr<Order>>& orders() const { return orders_; }
    
    void recalculate_quantity() {
        total_quantity_ = 0;
        for (const auto& order : orders_) {
            if (!order->is_complete()) {
                total_quantity_ += order->remaining_quantity();
            }
        }
    }
};

// Main Order Book class
class OrderBook {
private:
    std::string symbol_;
    
    // Buy side (bids) - highest price first
    std::map<Price, std::unique_ptr<PriceLevel>, std::greater<Price>> bids_;
    
    // Sell side (asks) - lowest price first  
    std::map<Price, std::unique_ptr<PriceLevel>, std::less<Price>> asks_;
    
    // Order lookup
    std::unordered_map<OrderId, std::shared_ptr<Order>> orders_;
    
    // Event callbacks
    std::vector<std::function<void(const OrderBookEvent&)>> event_handlers_;
    
    // Statistics
    std::vector<Trade> trade_history_;
    Price last_trade_price_ = 0;
    
    void emit_event(const OrderBookEvent& event) {
        for (const auto& handler : event_handlers_) {
            handler(event);
        }
    }
    
    auto& get_side(Side side) {
        if (side == Side::BUY)
            return bids_;   
        else
            return asks_;
    }
    
    const auto& get_side(Side side) const {
        return side == Side::BUY ? bids_ : asks_;
    }
    
    std::vector<Trade> try_match_order(std::shared_ptr<Order> incoming_order) {
        std::vector<Trade> trades;
        
        if (incoming_order->type == OrderType::MARKET) {
            return match_market_order(incoming_order);
        }
        
        // For limit orders, match against opposite side
        auto& opposite_side = get_side(incoming_order->side == Side::BUY ? Side::SELL : Side::BUY);
        
        while (!incoming_order->is_complete() && !opposite_side.empty()) {
            auto& best_level = opposite_side.begin()->second;
            
            // Check if prices cross
            bool can_trade = false;
            if (incoming_order->side == Side::BUY) {
                can_trade = incoming_order->price >= best_level->price();
            } else {
                can_trade = incoming_order->price <= best_level->price();
            }
            
            if (!can_trade) break;
            
            auto best_order_opt = best_level->get_best_order();
            if (!best_order_opt) {
                opposite_side.erase(opposite_side.begin());
                continue;
            }
            
            auto best_order = *best_order_opt;
            Quantity trade_quantity = std::min(
                incoming_order->remaining_quantity(),
                best_order->remaining_quantity()
            );
            
            // Execute trade
            Price trade_price = best_order->price; // Price priority
            incoming_order->filled_quantity += trade_quantity;
            best_order->filled_quantity += trade_quantity;
            
            Trade trade(
                incoming_order->side == Side::BUY ? incoming_order->id : best_order->id,
                incoming_order->side == Side::SELL ? incoming_order->id : best_order->id,
                trade_price,
                trade_quantity
            );
            
            trades.push_back(trade);
            trade_history_.push_back(trade);
            last_trade_price_ = trade_price;
            
            emit_event(TradeExecuted{trade});
            
            // Clean up completed orders
            if (best_order->is_complete()) {
                best_level->remove_order(best_order->id);
                orders_.erase(best_order->id);
            }
            
            if (best_level->empty()) {
                opposite_side.erase(opposite_side.begin());
            }
        }
        
        return trades;
    }
    
    std::vector<Trade> match_market_order(std::shared_ptr<Order> market_order) {
        std::vector<Trade> trades;
        auto& opposite_side = get_side(market_order->side == Side::BUY ? Side::SELL : Side::BUY);
        
        while (!market_order->is_complete() && !opposite_side.empty()) {
            auto& best_level = opposite_side.begin()->second;
            auto best_order_opt = best_level->get_best_order();
            
            if (!best_order_opt) {
                opposite_side.erase(opposite_side.begin());
                continue;
            }
            
            auto best_order = *best_order_opt;
            Quantity trade_quantity = std::min(
                market_order->remaining_quantity(),
                best_order->remaining_quantity()
            );
            
            market_order->filled_quantity += trade_quantity;
            best_order->filled_quantity += trade_quantity;
            
            Trade trade(
                market_order->side == Side::BUY ? market_order->id : best_order->id,
                market_order->side == Side::SELL ? market_order->id : best_order->id,
                best_order->price,
                trade_quantity
            );
            
            trades.push_back(trade);
            trade_history_.push_back(trade);
            last_trade_price_ = best_order->price;
            
            emit_event(TradeExecuted{trade});
            
            if (best_order->is_complete()) {
                best_level->remove_order(best_order->id);
                orders_.erase(best_order->id);
            }
            
            if (best_level->empty()) {
                opposite_side.erase(opposite_side.begin());
            }
        }
        
        return trades;
    }
    
public:
    explicit OrderBook(const std::string& symbol) : symbol_(symbol) {}
    
    // Add order to book
    std::vector<Trade> add_order(std::shared_ptr<Order> order) {
        if (order->symbol != symbol_) {
            throw std::invalid_argument("Order symbol doesn't match order book");
        }
        
        std::vector<Trade> trades;
        
        // Try to match first
        if (order->type == OrderType::MARKET || 
            (order->type == OrderType::LIMIT && order->time_in_force != TimeInForce::GTC)) {
            trades = try_match_order(order);
        } else {
            trades = try_match_order(order);
        }
        
        // Add remaining quantity to book if not fully filled
        if (!order->is_complete() && order->type == OrderType::LIMIT) {
            auto& side = get_side(order->side);
            
            if (side.find(order->price) == side.end()) {
                side[order->price] = std::make_unique<PriceLevel>(order->price);
            }
            
            side[order->price]->add_order(order);
            orders_[order->id] = order;
            
            emit_event(OrderAdded{order});
        }
        
        return trades;
    }
    
    // Cancel order
    bool cancel_order(OrderId order_id) {
        auto it = orders_.find(order_id);
        if (it == orders_.end()) {
            return false;
        }
        
        auto order = it->second;
        auto& side = get_side(order->side);
        auto level_it = side.find(order->price);
        
        if (level_it != side.end()) {
            level_it->second->remove_order(order_id);
            if (level_it->second->empty()) {
                side.erase(level_it);
            }
        }
        
        orders_.erase(it);
        emit_event(OrderCanceled{order_id});
        return true;
    }
    
    // Modify order
    bool modify_order(OrderId order_id, std::optional<Quantity> new_quantity,
                     std::optional<Price> new_price) {
        auto it = orders_.find(order_id);
        if (it == orders_.end()) {
            return false;
        }
        
        // For simplicity, cancel and re-add
        auto old_order = it->second;
        cancel_order(order_id);
        
        auto new_order = std::make_shared<Order>(*old_order);
        if (new_quantity) new_order->quantity = *new_quantity;
        if (new_price) new_order->price = *new_price;
        
        add_order(new_order);
        emit_event(OrderModified{order_id, new_order->quantity, new_order->price});
        return true;
    }
    
    // Get best bid/ask
    std::optional<Price> get_best_bid() const {
        return bids_.empty() ? std::nullopt : std::make_optional(bids_.begin()->first);
    }
    
    std::optional<Price> get_best_ask() const {
        return asks_.empty() ? std::nullopt : std::make_optional(asks_.begin()->first);
    }
    
    std::optional<Price> get_spread() const {
        auto bid = get_best_bid();
        auto ask = get_best_ask();
        return (bid && ask) ? std::make_optional(*ask - *bid) : std::nullopt;
    }
    
    Price get_mid_price() const {
        auto bid = get_best_bid();
        auto ask = get_best_ask();
        return (bid && ask) ? (*bid + *ask) / 2 : last_trade_price_;
    }
    
    // Market data
    struct MarketData {
        std::optional<Price> best_bid;
        std::optional<Price> best_ask;
        std::optional<Price> spread;
        Price mid_price;
        Price last_trade_price;
        size_t bid_levels;
        size_t ask_levels;
        Quantity total_bid_quantity = 0;
        Quantity total_ask_quantity = 0;
    };
    
    MarketData get_market_data() const {
        MarketData data;
        data.best_bid = get_best_bid();
        data.best_ask = get_best_ask();
        data.spread = get_spread();
        data.mid_price = get_mid_price();
        data.last_trade_price = last_trade_price_;
        data.bid_levels = bids_.size();
        data.ask_levels = asks_.size();
        
        for (const auto& [price, level] : bids_) {
            data.total_bid_quantity += level->total_quantity();
        }
        for (const auto& [price, level] : asks_) {
            data.total_ask_quantity += level->total_quantity();
        }
        
        return data;
    }
    
    // Event handling
    void add_event_handler(std::function<void(const OrderBookEvent&)> handler) {
        event_handlers_.push_back(std::move(handler));
    }
    
    // Debug/Display functions
    void print_book(int max_levels = 10) const {
        std::cout << "\n=== Order Book for " << symbol_ << " ===\n";
        
        // Print asks (sells) in reverse order
        auto ask_it = asks_.rbegin();
        int level = 0;
        while (ask_it != asks_.rend() && level < max_levels) {
            std::cout << "ASK: " << ask_it->first << " x " << ask_it->second->total_quantity() << "\n";
            ++ask_it;
            ++level;
        }
        
        auto market_data = get_market_data();
        std::cout << "--- SPREAD: " << (market_data.spread ? std::to_string(*market_data.spread) : "N/A") 
                  << " MID: " << market_data.mid_price << " ---\n";
        
        // Print bids (buys)
        auto bid_it = bids_.begin();
        level = 0;
        while (bid_it != bids_.end() && level < max_levels) {
            std::cout << "BID: " << bid_it->first << " x " << bid_it->second->total_quantity() << "\n";
            ++bid_it;
            ++level;
        }
        
        std::cout << "=============================\n\n";
    }
    
    const std::vector<Trade>& get_trade_history() const { return trade_history_; }
    const std::string& symbol() const { return symbol_; }
};

} // namespace OrderBookSystem

// Example usage and testing
void demonstrate_order_book() {
    using namespace OrderBookSystem;
    
    OrderBook book("AAPL");
    
    // Add event handler
    book.add_event_handler([](const OrderBookEvent& event) {
        std::visit([](const auto& e) {
            using T = std::decay_t<decltype(e)>;
            if constexpr (std::is_same_v<T, TradeExecuted>) {
                std::cout << "TRADE: " << e.trade.quantity << " @ " << e.trade.price << "\n";
            } else if constexpr (std::is_same_v<T, OrderAdded>) {
                std::cout << "ORDER ADDED: " << e.order->id << "\n";
            }
        }, event);
    });
    
    // Create some orders
    auto buy1 = std::make_shared<Order>(1, "AAPL", Side::BUY, OrderType::LIMIT, 15000, 100);   // $150.00
    auto buy2 = std::make_shared<Order>(2, "AAPL", Side::BUY, OrderType::LIMIT, 14950, 200);   // $149.50
    auto sell1 = std::make_shared<Order>(3, "AAPL", Side::SELL, OrderType::LIMIT, 15050, 150); // $150.50
    auto sell2 = std::make_shared<Order>(4, "AAPL", Side::SELL, OrderType::LIMIT, 15100, 100); // $151.00
    
    // Add orders to book
    std::cout << "Adding initial orders...\n";
    book.add_order(buy1);
    book.add_order(buy2);
    book.add_order(sell1);
    book.add_order(sell2);
    
    book.print_book();
    
    // Add crossing order
    std::cout << "Adding crossing buy order...\n";
    auto crossing_buy = std::make_shared<Order>(5, "AAPL", Side::BUY, OrderType::LIMIT, 15075, 175);
    auto trades = book.add_order(crossing_buy);
    
    book.print_book();
    
    // Market data
    auto market_data = book.get_market_data();
    std::cout << "Market Data:\n";
    std::cout << "  Best Bid: " << (market_data.best_bid ? std::to_string(*market_data.best_bid) : "N/A") << "\n";
    std::cout << "  Best Ask: " << (market_data.best_ask ? std::to_string(*market_data.best_ask) : "N/A") << "\n";
    std::cout << "  Spread: " << (market_data.spread ? std::to_string(*market_data.spread) : "N/A") << "\n";
    std::cout << "  Mid Price: " << market_data.mid_price << "\n";
    std::cout << "  Total Trades: " << book.get_trade_history().size() << "\n";
}

int main() {
    std::cout << "Modern C++ Order Book Demo\n";
    std::cout << "==========================\n";
    
    try {
        demonstrate_order_book();
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }
    
    return 0;
}