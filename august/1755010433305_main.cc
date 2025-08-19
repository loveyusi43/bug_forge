#include <iostream>
#include <format>
#include <functional>

void Add(int x, int y) {
    std::cout << std::format("{} + {} = {}", x, y, x+y) << std::endl;
}

void Test1(void) {
    std::function<void(int,int)> f1 = std::bind(Add, std::placeholders::_2, std::placeholders::_1);
    f1(2, 1);
}

struct Foo {
    void Add(int x, int y) {
        std::cout << std::format("{} + {} = {}", x, y, x+y) << std::endl;
    }
};

void Test2(void) {
    Foo foo;
    std::function<void(void)> f1 = std::bind(&Foo::Add, &foo, 1, 2);
    f1();
}

int main() {
    Test2();
}