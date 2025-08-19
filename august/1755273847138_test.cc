#include <iostream>
#include <cstddef>
#include <cstdint>

int main() {
    std::uint8_t value = 255;
    std::cout << value << std::endl;
    std::cout << sizeof(value) << std::endl;
}