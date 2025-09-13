#include "journal.hpp"

Journal::Journal(const std::string& filename) {
    file_.open(filename, std::ios::app);
}

void Journal::record(const Order& order) {
    file_ << order.id << ","
          << order.symbol << ","
          << ((order.side == Side::Buy) ? "Buy" : "Sell") << ","
          << ((order.type == OrderType::Market) ? "Market" : "Limit") << ","
          << order.price << ","
          << order.quantity << "\n";
}

void Journal::close() {
    file_.close();
}