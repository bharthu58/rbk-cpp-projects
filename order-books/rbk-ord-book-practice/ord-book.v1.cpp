#include <iostream>
#include <chrono>
#include <cstdint>
#include <string>
#include <map>
#include <deque>   
#include <thread>

using namespace std;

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
    string symbol;
    uint64_t buyorderid;
    uint64_t sellorderid;
    double price;
    uint32_t quantity;

    friend ostream& operator <<(ostream &os, const trade& trd)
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

class orderbook {
    std::map<double, std::deque<order>> buylevels; // descending
    std::map<double, std::deque<order>> selllevels; // ascending
public:
    void addorder(const order& ord) {
        auto& book = (ord.sides == order::side::Buy)? buylevels:selllevels;
        book[ord.price].push_back(ord);
    }

    void match() {
        std::chrono::steady_clock::time_point match_start = std::chrono::steady_clock::now();
        while(!buylevels.empty() && !selllevels.empty())
        {
            auto buy_it =buylevels.rbegin();
            auto sell_it = selllevels.begin();

            if(buy_it->first >= sell_it->first)
            {
                auto buyQ = buy_it->second;
                auto sellQ = sell_it->second;

                auto &buy_ord = buyQ.front();
                auto &sell_ord = sellQ.front();

                auto min_match_qty = min(buy_ord.quantity, sell_ord.quantity);
                trade trd = trade (buy_ord.symbol, buy_ord.orderid, sell_ord.orderid, sell_ord.price, min_match_qty);
                buy_ord.quantity -= min_match_qty;
                sell_ord.quantity -= min_match_qty;

                cout << trd << endl;

                buyQ.pop_front();
                sellQ.pop_front();

                if(buyQ.empty()) buylevels.erase(buy_it->first);
                if(sellQ.empty()) buylevels.erase(sell_it->first);
           }
           else
           {
                break;
           }
        }

        //std::this_thread::sleep_for(std::chrono::milliseconds(150));
        std::chrono::steady_clock::time_point match_end = std::chrono::steady_clock::now();
        std::chrono::duration<double> match_time = match_end - match_start;
        std::cout << "Match Time: " << std::chrono::duration_cast<chrono::nanoseconds>(match_time).count() << " nano seconds\n";
    }
};

    int main()
    {
        orderbook ob;

        order buy_ord (1, "AAPL", order::side::Buy, order::ordertype::Limit, 51, 45);
        order sell_ord (2, "AAPL", order::side::Sell, order::ordertype::Limit, 50, 100);

        ob.addorder(buy_ord);
        ob.addorder(sell_ord);

        ob.match();

        return 0;
    }