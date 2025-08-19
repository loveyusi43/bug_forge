#include <iostream>
#include <memory>

void Func1(std::unique_ptr<int> p) {
    std::cout << *p << std::endl;
}

void Func2(std::shared_ptr<int> p) {
    std::cout << *p << std::endl;
}

int main() {
    std::unique_ptr<int> p1 = std::make_unique<int>(10);
    std::cout << *p1 << std::endl;
    Func1(std::move(p1));
    p1 = std::make_unique<int>(20);

    std::shared_ptr<int> p2 = std::make_shared<int>(100);
    std::cout << *p2 << std::endl;
    Func2(p2);
}