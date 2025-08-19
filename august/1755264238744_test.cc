#include <iostream>
#include <limits>

int main() {
    std::cout << std::numeric_limits<char>::max() << std::endl;
    std::cout << std::numeric_limits<unsigned short>::max() << std::endl;
    std::cout << std::numeric_limits<unsigned int>::max() << std::endl;
    std::cout << std::numeric_limits<unsigned long>::max()/100000000 << std::endl;
    std::cout << std::numeric_limits<unsigned long long>::max() << std::endl;
}