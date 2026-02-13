    #include <iostream>
    #include <vector>
    #include <list>
    #include <map>
    #include <stack>
    #include <queue>

    template<typename T1, typename T2>
    std::ostream& operator<<(std::ostream& os, const std::pair<T1, T2>& p) {
        os << "(" << p.first << ", " << p.second << ")";
        return os;
    }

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

    int main() {
        std::vector<int> vec = {1, 2, 3, 4, 5};
        std::list<std::string> lst = {"hello", "world"};
        std::map<std::string, int> mp = {{"one", 1}, {"two", 2}};
        std::stack<int> stk;
        stk.push(10);
        stk.push(20);
        stk.push(30);
        std::queue<std::string> que;
        que.push("first");
        que.push("second");
        que.push("third");

        printContainer(vec);
        printContainer(lst);
        printContainer(mp); // Prints key-value pairs
        printStack(stk);
        printQueue(que);

        return 0;
    }