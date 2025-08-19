#include <iostream>
#include <thread>
#include <mutex>
#include <shared_mutex>

int main() {
    std::thread t1{[]{
        std::this_thread::sleep_for(std::chrono::seconds(3));
        std::cout << "Hello World" << std::endl;
    }};
    std::cout << "主线程退出" << std::endl;
    t1.join();

    std::mutex m1;
    std::timed_mutex m2;
    std::recursive_mutex m3;
    std::recursive_timed_mutex m4;
    std::shared_mutex m5;
    std::shared_timed_mutex m6;

    std::lock_guard<std::mutex> l1(m1);
    std::scoped_lock<std::mutex, std::timed_mutex> l2(m1, m2);
    std::unique_lock<std::mutex> l3(m1);
    std::shared_lock<std::shared_mutex> l4(m5);
}