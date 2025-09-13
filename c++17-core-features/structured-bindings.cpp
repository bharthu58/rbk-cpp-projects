#include <tuple>
#include <map>
#include <string>
#include <iostream>

// Financial data parsing
std::tuple<double, std::string, int> parseTradeData(const std::string& data) {
    return {100.50, "AAPL", 1000};
}

int main(int argc, char* argv[]) {
    // This code demonstrates the use of structured bindings in C++17 for unpacking tuples and maps.
    // Usage with structured bindings
    auto [price, symbol, quantity] = parseTradeData("trade_data");
    std::cout << "Price: " << price << ", Symbol: " << symbol << ", Qty: " << quantity << std::endl;

    // With containers
    std::map<std::string, double> portfolio = {{"AAPL", 150.0}, {"GOOGL", 2800.0}};
    for (const auto &[symbol, price] : portfolio)
    {
        std::cout << symbol << ": $" << price << std::endl;
    }
}
