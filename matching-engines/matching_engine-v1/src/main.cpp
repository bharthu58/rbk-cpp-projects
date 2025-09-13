#include "order_book.hpp"
#include "journal.hpp"
#include <iostream>
#include <chrono>

int main() {
    OrderBook ob;
    Journal journal("orders.log");

    auto now = std::chrono::steady_clock::now();

    // Add some demo orders
    Order buyOrder{1, "AAPL", Side::Buy, OrderType::Limit, 100.0, 50, now};
    Order sellOrder{2, "AAPL", Side::Sell, OrderType::Limit, 99.0, 40, now};

    ob.addOrder(buyOrder);
    journal.record(buyOrder);

    ob.addOrder(sellOrder);
    journal.record(sellOrder);

    // Run matching
    auto trades = ob.match();

    std::cout << "Executed Trades:\n";
    for (const auto& t : trades) {
        std::cout << "BuyID=" << t.buyOrderId
                  << " SellID=" << t.sellOrderId
                  << " Price=" << t.price
                  << " Qty=" << t.quantity << "\n";
    }

    // Print top of book after matching
    std::cout << "\nRemaining Book:\n";
    ob.printTopOfBook();

    journal.close();
    return 0;
}