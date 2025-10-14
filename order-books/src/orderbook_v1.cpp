#include <iostream>
#include <chrono>
#include <cstdint>
#include <string>
#include <map>
#include <deque>   
class order {
public:
    int64_t orderid;
    std::string symbol;
    enum class side { Buy, Sell } sides;
    enum class ordertype { Market, Limit } ordertypes;
    double price;
    uint32_t quantity;
    std::chrono::steady_clock::time_point timestamp;
};

class trade {
public:
    uint64_t buyorderid;
    uint64_t sellorderid;
    double price;
    uint32_t quantity;
};

class orderbook {
    std::map<double, std::deque<order>> buylevels; // descending
    std::map<double, std::deque<order>> selllevels; // ascending
public:
    void addorder(const order& ord) {
        auto& book = (ord.sides == order::side::Buy) ? buylevels : selllevels;
        book[ord.price].push_back(ord);
    }

    void match() {
        while (!buylevels.empty() && !selllevels.empty()) {
            auto buyit = buylevels.rbegin();
            auto sellit = selllevels.begin();

            if (buyit->first >= sellit->first) {
                auto& buyqueue = buyit->second;
                auto& sellqueue = sellit->second;

                order& buy = buyqueue.front();
                order& sell = sellqueue.front();

                uint32_t qty = std::min(buy.quantity, sell.quantity);
                trade t{buy.orderid, sell.orderid, sell.price, qty};
                std::cout << "Trade executed: BuyID=" << t.buyorderid
                          << " SellID=" << t.sellorderid
                          << " Price=" << t.price
                          << " Qty=" << t.quantity << "\n";

                buy.quantity -= qty;
                sell.quantity -= qty;

                if (buy.quantity == 0) buyqueue.pop_front();
                if (sell.quantity == 0) sellqueue.pop_front();
                if (buyqueue.empty()) buylevels.erase(buyit->first);
                if (sellqueue.empty()) selllevels.erase(sellit->first);
            } else break;
        }
    }
};

int main() {
    orderbook ob;
    auto now = std::chrono::steady_clock::now();

    order buy{1, "AAPL", order::side::Buy, order::ordertype::Limit, 100.0, 50, now};
    order sell{2, "AAPL", order::side::Sell, order::ordertype::Limit, 99.0, 40, now};

    ob.addorder(buy);
    ob.addorder(sell);

    ob.match();

    return 0;
}

