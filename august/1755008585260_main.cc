#include <iostream>
#include <array>
#include <algorithm>
#include <functional>
#include <list>

int main() {
    std::array<int, 6> ia{27, 210, 12, 47, 109, 83};
    ia.at(1);
    std::list<int> l;
    std::cout << sizeof(l) << std::endl;
}