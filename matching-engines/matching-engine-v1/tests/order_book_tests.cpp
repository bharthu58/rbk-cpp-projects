#include <catch2/catch_test_macros.hpp>
#include "order_book.hpp"

TEST_CASE("Add and match simple orders") {
    OrderBook ob;
    auto now = std::chrono::steady_clock::now();

    Order buy{1, "AAPL", Side::Buy, OrderType::Limit, 100.0, 50, now};
    Order sell{2, "AAPL", Side::Sell, OrderType::Limit, 99.0, 40, now};

    ob.addOrder(buy);
    ob.addOrder(sell);

    auto trades = ob.match();

    REQUIRE(trades.size() == 1);
    REQUIRE(trades[0].quantity == 40);
    REQUIRE(trades[0].price == 99.0);
}