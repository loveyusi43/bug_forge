#include <iostream>
#include <format>
class Base {
public:
    virtual void Add(int x, int y) {
        std::cout << std::format("Base::Add({}, {})", x, y) << std::endl;
    }

protected:
    int get_x(void) {
        return x;
    }

private:
    int x = 9;
};

class A : public Base {
public:
    void Add(int x, int y) override {
        std::cout << std::format("A::Add({}, {})", x, y) << std::endl;
        std::cout << get_x() << std::endl;
        Sub(x, y);
    }

    void Sub(int x, int y) {
        std::cout << std::format("A::Sub({}, {})", x, y) << std::endl;
    }
};

class B : public Base {
public:
    void Add(int x, int y) override {
        std::cout << std::format("B::Add({}, {})", x, y) << std::endl;
        Sub(x, y);
    }

    void Sub(int x, int y) {
        std::cout << std::format("B::Sub({}, {})", x, y) << std::endl;
        std::cout << get_x() << std::endl;
    }
};

int main() {
    std::cout << "和\n";
    Base* a = new A();
    a->Add(1, 2);
    Base* b = new B();
    b->Add(3,4);
    Base* c = new Base();
    c->Add(5, 6);
}