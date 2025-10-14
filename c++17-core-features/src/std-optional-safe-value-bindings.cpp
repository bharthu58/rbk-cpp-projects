#include <optional>
#include <vector>
#include <algorithm>
#include <string>

class PriceService
{
public:
    std::optional<double> getPrice(const std::string &symbol) const
    {
        auto it = std::find_if(prices_.begin(), prices_.end(),
                               [&symbol](const auto &pair)
                               { return pair.first == symbol; });

        if (it != prices_.end())
        {
            return it->second;
        }
        return std::nullopt; // No price found
    }

    void addPrice(const std::string &symbol, double price)
    {
        prices_.emplace_back(symbol, price);
    }

private:
    std::vector<std::pair<std::string, double>> prices_;
};

// Usage
#include <iostream>
int main(int argc, char const *argv[])
{
    PriceService service;
    service.addPrice("AAPL", 150.0);

    if (auto price = service.getPrice("AAPL"))
    {
        std::cout << "AAPL price: $" << *price << std::endl;
    }
    else
    {
        std::cout << "Price not found" << std::endl;
    }
    return 0;
}
