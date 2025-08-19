#include <iostream>
#include <cmath>
#include <random>
#include <limits>
#include <future>

std::mt19937 gen{std::random_device{}()};
std::uniform_real_distribution<double> dis{-1., 1.};

int total = std::numeric_limits<int>::max() >> 2;

int Work(void) {
    int count = 0;

    for (int i = 0; i < total; ++i) {
        double x = dis(gen);
        double y = dis(gen);
        double val = std::pow(x, 2.) + std::pow(y, 2.);

        if (val <= 1) ++count;
    }

    return count;
}

int main() {
    std::future<int> num1 = std::async(Work);
    std::future<int> num2 = std::async(Work);

    std::cout << (num1.get()+num2.get()) * 2. / total << std::endl;
}