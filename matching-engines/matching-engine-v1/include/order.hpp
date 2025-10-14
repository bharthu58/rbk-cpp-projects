#pragma once
#include <chrono>
#include <cstdint>
#include <string>

enum class OrderType { Market, Limit };
enum class Side { Buy, Sell };

struct Order {
    uint64_t id;
    std::string symbol;
    Side side;
    OrderType type;
    double price;
    uint32_t quantity;
    std::chrono::steady_clock::time_point timestamp;
};