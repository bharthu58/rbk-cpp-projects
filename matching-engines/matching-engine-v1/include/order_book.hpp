#pragma once
#include "order.hpp"
#include "trade.hpp"
#include <map>
#include <deque>
#include <vector>

class OrderBook {
public:
    void addOrder(const Order& order);
    std::vector<Trade> match();
    void printTopOfBook() const;

private:
    std::map<double, std::deque<Order>> buyLevels;  // descending
    std::map<double, std::deque<Order>> sellLevels; // ascending
};
