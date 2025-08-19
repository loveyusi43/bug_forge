#include <fstream>
#include <array>
#include <iostream>

int main() {
    std::ifstream src{"./readme.txt", std::ios::binary};
    std::ofstream des{"copy.txt", std::ios::trunc | std::ios::binary};

    des << src.rdbuf() << "\nis me";

    // std::array<char, 4> buffer{};
    // //std::cout << buffer.size() << std::endl;
    // while(src.read(buffer.data(), buffer.size())) {
    //     des.write(buffer.data(), src.gcount());
    // }

    // if (src.eof() && src.gcount() > 0) {
    //     des.write(buffer.data(), src.gcount());
    // }
    // std::cout << src.eof() << std::endl;
    // std::cout << src.fail() << std::endl;
}