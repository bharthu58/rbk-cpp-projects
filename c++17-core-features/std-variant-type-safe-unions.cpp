#include <variant>
#include <string>
#include <iostream>

// Financial instrument representation
// Define the structs first
struct Stock { std::string symbol; double price; };
struct Bond { std::string issuer; double yield; int maturity; };
struct Option { std::string underlying; double strike; bool isCall; };

// Then use them in the variant
using FinancialInstrument = std::variant<Stock, Bond, Option>;

class InstrumentProcessor {
public:
    void process(const FinancialInstrument& instrument) {
        std::visit([](const auto& inst) {
            using T = std::decay_t<decltype(inst)>;
            if constexpr (std::is_same_v<T, Stock>) {
                std::cout << "Processing stock: " << inst.symbol << " at $" << inst.price << std::endl;
            } else if constexpr (std::is_same_v<T, Bond>) {
                std::cout << "Processing bond: " << inst.issuer << " yield: " << inst.yield << "%" << std::endl;
            } else if constexpr (std::is_same_v<T, Option>) {
                std::cout << "Processing option: " << inst.underlying << " strike: $" << inst.strike << std::endl;
            }
        }, instrument);
    }
};


int main() {
    InstrumentProcessor processor;

    FinancialInstrument stock = Stock{"AAPL", 150.0};
    FinancialInstrument bond = Bond{"US Treasury", 2.5, 10};
    FinancialInstrument option = Option{"AAPL", 155.0, true};

    processor.process(stock);
    processor.process(bond);
    processor.process(option);

    return 0;
}