#include "order_book.hpp"
#include <iostream>

void OrderBook::addOrder(const Order& order) {
    auto& book = (order.side == Side::Buy) ? buyLevels : sellLevels;
    book[order.price].push_back(order);
}

std::vector<Trade> OrderBook::match() {
    std::vector<Trade> trades;

    while (!buyLevels.empty() && !sellLevels.empty()) {
        auto buyIt = buyLevels.rbegin();
        auto sellIt = sellLevels.begin();

        if (buyIt->first >= sellIt->first) {
            auto& buyQueue = buyIt->second;
            auto& sellQueue = sellIt->second;

            Order& buy = buyQueue.front();
            Order& sell = sellQueue.front();

            uint32_t qty = std::min(buy.quantity, sell.quantity);
            trades.push_back({buy.id, sell.id, sell.price, qty});

            buy.quantity -= qty;
            sell.quantity -= qty;

            if (buy.quantity == 0) buyQueue.pop_front();
            if (sell.quantity == 0) sellQueue.pop_front();
            if (buyQueue.empty()) buyLevels.erase(buyIt->first);
            if (sellQueue.empty()) sellLevels.erase(sellIt->first);
        } else break;
    }

    return trades;
}

void OrderBook::printTopOfBook() const {
    if (!buyLevels.empty())
        std::cout << "Best Bid: " << buyLevels.rbegin()->first << "\n";
    if (!sellLevels.empty())
        std::cout << "Best Ask: " << sellLevels.begin()->first << "\n";
}