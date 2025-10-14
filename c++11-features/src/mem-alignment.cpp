#include <iostream>

struct MyStruct {
    int i;
    double d;
};

#include <iostream>

// Align MyAlignedStruct objects to a 16-byte boundary
struct alignas(16) MyAlignedStruct {
    int data[4];
};

int main() {
    std::cout << "Alignment of char: " << alignof(char) << std::endl;
    std::cout << "Alignment of int: " << alignof(int) << std::endl;
    std::cout << "Alignment of double: " << alignof(double) << std::endl;
    std::cout << "Alignment of MyStruct: " << alignof(MyStruct) << std::endl;

    std::cout << "Alignment of MyAlignedStruct: " << alignof(MyAlignedStruct) << std::endl;
    
    return 0;
}