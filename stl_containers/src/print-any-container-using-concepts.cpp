#include <iostream>
#include <vector>
#include <list>
#include <map>
#include <concepts> // For std::ranges::range

// Define the printable concept
// template <typename T>
// concept Printable = requires(std::ostream& os, const T& value) {
//     { os << value } -> std::same_as<std::ostream&>;
// };

// Concept to check if a type is a range
template <typename T>
concept PrintableRange = std::ranges::range<T> && requires(std::ostream& os, const typename T::value_type& value) {
    { os << value } -> std::same_as<std::ostream&>;
};

// Generic function to print any container that satisfies PrintableRange
template <PrintableRange Container>
void print_container(const Container& container) {
    std::cout << "[";
    bool first = true;
    for (const auto& element : container) {
        if (!first) {
            std::cout << ", ";
        }
        std::cout << element;
        first = false;
    }
    std::cout << "]" << std::endl;
}

// Specialization for std::map to print key-value pairs
template <typename Key, typename Value>
void print_container(const std::map<Key, Value>& container) {
    std::cout << "{";
    bool first = true;
    for (const auto& pair : container) {
        if (!first) {
            std::cout << ", ";
        }
        std::cout << pair.first << ": " << pair.second;
        first = false;
    }
    std::cout << "}" << std::endl;
}

int main() {
    std::vector<int> v = {1, 2, 3, 4, 5};
    print_container(v);

    std::list<double> l = {1.1, 2.2, 3.3};
    print_container(l);

    std::map<std::string, int> m = {{"one", 1}, {"two", 2}};
    print_container(m);

    return 0;
}