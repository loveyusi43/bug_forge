#include <iostream>

int main() {
    int a = 1;
    char* b = (char*)&a;

    if (*b == 1) {
        std::cout << "小端" << std::endl;
    } else {
        std::cout << "大端" << std::endl;
    }
    std::cout << sizeof(char) << std::endl;
    std::cout << sizeof(short) << std::endl;
    std::cout << sizeof(int) << std::endl;
    std::cout << sizeof(long) << std::endl;
    std::cout << sizeof(long long) << std::endl;
}