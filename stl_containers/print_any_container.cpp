    #include <iostream>
    #include <vector>
    #include <list>
    #include <map>
    #include <stack>
    #include <queue>

    template <typename Container>
    void printContainer(const Container& container) {
        std::cout << "[";
        bool first = true;
        for (const auto& element : container) {
            if (!first) {
                std::cout << ", ";
            }
            std::cout << element; // Assumes element itself is printable
            first = false;
        }
        std::cout << "]" << std::endl;
    }
    
    template <typename T>
    void printStack(std::stack<T> s) { // Pass by value to avoid modifying original
        std::cout << "Stack: [";
        while (!s.empty()) {
            std::cout << s.top();
            s.pop();
            if (!s.empty()) {
                std::cout << ", ";
            }
        }
        std::cout << "]" << std::endl;
    }

    template <typename T>
    void printQueue(std::queue<T> q) { // Pass by value
        std::cout << "Queue: [";
        while (!q.empty()) {
            std::cout << q.front();
            q.pop();
            if (!q.empty()) {
                std::cout << ", ";
            }
        }
        std::cout << "]" << std::endl;
    }