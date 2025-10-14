#include <iostream>
#include <chrono>
#include <cstdint>
#include <string>
#include <map>
#include <unordered_map>>
#include <unordered_map>
#include <deque>   
#include <thread>
#include <list>
#include <algorithm>

using namespace std;

class OrderBook
{
public:
    class Order {
    public:
        int64_t orderid;
        uint64_t orderid;
        std::string symbol;
        enum class sides { Buy, Sell } side;
        enum class ordertype { Market, Limit, Stop } ordertypes;
        double price;
        int64_t price; // Use integer for price to avoid floating point issues
        uint32_t quantity;
        std::chrono::steady_clock::time_point timestamp;

        Order(int64_t oid, const std::string& sym, sides s, ordertype ot, double pr, uint32_t qty)
        Order(uint64_t oid, const std::string& sym, sides s, ordertype ot, int64_t pr, uint32_t qty)
            : orderid(oid), symbol(sym), side(s), ordertypes(ot), price(pr), quantity(qty),
              timestamp(std::chrono::steady_clock::now()) {}
    };  

    class Trade {
    public:
        string symbol;
        uint64_t buyorderid;
        uint64_t sellorderid;
        double price;
        int64_t price;
        uint32_t quantity;

        Trade(const string& sym, uint64_t buyid, uint64_t sellid, double pr, uint32_t qty)
        Trade(const string& sym, uint64_t buyid, uint64_t sellid, int64_t pr, uint32_t qty)
            : symbol(sym), buyorderid(buyid), sellorderid(sellid), price(pr), quantity(qty) {}

        friend ostream& operator <<(ostream &os, const Trade& trd)
        {
            os << "Trd: " << 
            "Symbol:" << trd.symbol << 
            " BuyOrdID:" << trd.buyorderid << 
            " SellOrdId:" << trd.sellorderid <<
            " Quantity:" << trd.quantity << 
            " Price:" << trd.price;
            return os;
        }
    };

    struct pricelevel {
        double price;
        int64_t price;
        int total_ord_qty {0};
        int total_num_orders{0};
        std::deque<Order> orders;
        // Using list for O(1) erase, deque erase is O(N)
        std::list<Order> orders;
    };

    std::map<double, pricelevel, std::greater<double>> buylevels; // descending
    std::map<double, pricelevel> selllevels; // ascending by default
    // Map from price to a price level.
    std::map<int64_t, pricelevel, std::greater<int64_t>> buylevels; // descending
    std::map<int64_t, pricelevel> selllevels; // ascending by default

    struct OrdIndex {
        Order::sides side;
        double price;
        size_t index_position;
    };
    // Map from order ID to an iterator pointing to the order in the list.
    // This allows for O(1) lookup and subsequent O(1) removal.
    std::unordered_map<uint64_t, std::list<Order>::iterator> ordIdIndexMap;

    std::unordered_map<int, OrdIndex> ordIdIndexMap;

    void addorder(const Order& ord) {
        OrdIndex index;
        int ord_pos;
    void addorder(Order ord) {
        // For simplicity, this example doesn't handle matching on add.
        // A real system would try to match before adding the order to the book.
        if (ord.side == Order::sides::Buy) {
            ord_pos = buylevels[ord.price].orders.size();
            buylevels[ord.price].orders.push_back(ord);
            auto& level = buylevels[ord.price];
            level.price = ord.price;
            level.orders.push_back(ord);
            ordIdIndexMap[ord.orderid] = std::prev(level.orders.end());
        } else {
            ord_pos = selllevels[ord.price].orders.size();
            selllevels[ord.price].orders.push_back(ord);
            auto& level = selllevels[ord.price];
            level.price = ord.price;
            level.orders.push_back(ord);
            ordIdIndexMap[ord.orderid] = std::prev(level.orders.end());
        }

    }

    void removeorder(const int orderid) {
        auto iter = ordIdIndexMap.find(orderid);
        if(iter == ordIdIndexMap.end())
            return;
        Order ord     
        if (ord.side == order::sides::Buy) {
            buylevels[ord.price].orders.push_back(ord);
    void removeorder(const uint64_t orderid) {
        auto it = ordIdIndexMap.find(orderid);
        if(it == ordIdIndexMap.end())
            return; // Order not found

        auto& order_it = it->second;
        int64_t price = order_it->price;
        Order::sides side = order_it->side;

        if (side == Order::sides::Buy) {
            auto& level = buylevels.at(price);
            level.orders.erase(order_it);
            if (level.orders.empty()) {
                buylevels.erase(price);
            }
        } else {
            selllevels[ord.price].orders.push_back(ord);
            auto& level = selllevels.at(price);
            level.orders.erase(order_it);
            if (level.orders.empty()) {
                selllevels.erase(price);
            }
        }
        ordIdIndexMap.erase(it);
    }

    void match() {
        std::chrono::steady_clock::time_point match_start = std::chrono::steady_clock::now();
        while(!buylevels.empty() && !selllevels.empty())
        {
            auto buy_it = buylevels.rbegin();
        while(!buylevels.empty() && !selllevels.empty()) {
            auto buy_it = buylevels.begin();
            auto sell_it = selllevels.begin();

            if(buy_it->first >= sell_it->first)
            {
                auto &buyQ = buy_it->second;
                auto &sellQ = sell_it->second;

                auto &buy_ord = buyQ.front();
                auto &sell_ord = sellQ.front();
                while(!buyQ.empty() && !sellQ.empty()) {
                    auto &buy_ord = buyQ.front();
                    auto &sell_ord = sellQ.front();

                auto min_match_qty = min(buy_ord.quantity, sell_ord.quantity);
                Trade trd(buy_ord.symbol, buy_ord.orderid, sell_ord.orderid, sell_ord.price, min_match_qty);
                buy_ord.quantity -= min_match_qty;
                sell_ord.quantity -= min_match_qty;
                    auto min_match_qty = min(buy_ord.quantity, sell_ord.quantity);
                    Trade trd(buy_ord.symbol, buy_ord.orderid, sell_ord.orderid, sell_ord.price, min_match_qty);
                    buy_ord.quantity -= min_match_qty;
                    sell_ord.quantity -= min_match_qty;

                cout << trd << endl;
                    cout << trd << endl;

                if (buy_ord.quantity == 0) buyQ.pop_front();
                if (sell_ord.quantity == 0) sellQ.pop_front();
                    if (buy_ord.quantity == 0) {
                        ordIdIndexMap.erase(buy_ord.orderid);
                        buyQ.pop_front();
                    }
                    if (sell_ord.quantity == 0) {
                        ordIdIndexMap.erase(sell_ord.orderid);
                        sellQ.pop_front();
                    }
                }

                if(buyQ.empty()) buylevels.erase(buy_it->first);
                if(sellQ.empty()) selllevels.erase(sell_it->first);
                if(buyQ.empty()) buylevels.erase(buy_it);
                if(sellQ.empty()) selllevels.erase(sell_it);
            }
            else
                break;
        }

        //std::this_thread::sleep_for(std::chrono::milliseconds(150));
        std::chrono::steady_clock::time_point match_end = std::chrono::steady_clock::now();
        std::chrono::duration<double> match_time = match_end - match_start;
        std::cout << "Match Time: " << std::chrono::duration_cast<chrono::nanoseconds>(match_time).count() << " nano seconds\n";
    }
};

int main()
{
    OrderBook ob;

    OrderBook::order buy_ord (1, "AAPL", OrderBook::order::side::Buy, OrderBook::order::ordertype::Limit, 51, 45);
    OrderBook::order sell_ord (2, "AAPL", OrderBook::order::side::Sell, OrderBook::order::ordertype::Limit, 50, 100);
    OrderBook::Order buy_ord (1, "AAPL", OrderBook::Order::sides::Buy, OrderBook::Order::ordertype::Limit, 51, 45);
    OrderBook::Order sell_ord (2, "AAPL", OrderBook::Order::sides::Sell, OrderBook::Order::ordertype::Limit, 50, 100);

    ob.addorder(buy_ord);
    ob.addorder(sell_ord);

    ob.match();
}