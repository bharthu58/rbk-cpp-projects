#pragma once
#include "order.hpp"
#include <fstream>
#include <string>

class Journal {
public:
    explicit Journal(const std::string& filename);
    void record(const Order& order);
    void close();

private:
    std::ofstream file_;
};