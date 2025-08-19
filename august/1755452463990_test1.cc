#include <asio.hpp>

#include <future>
#include <iostream>
#include <thread>

using namespace std::chrono_literals;

int Add(int x, int y) {
    std::cout << "正在执行\n";
    std::this_thread::sleep_for(5s);
    std::cout << "执行完毕\n";
    return x+y;
}

int main() {
    asio::io_context context;
    asio::thread_pool pool;

    auto task1 = std::packaged_task<int(int, int)>(Add);
    auto task2 = std::packaged_task<int(int, int)>(Add);
    std::future rseult = task1.get_future();

    asio::post(context, [=, task=std::move(task1)]() mutable {
        std::cout << "任务1\n";
        task(3,4);
    });

    asio::post(context, [task2=std::move(task2)]() mutable {
        std::cout << "任务2\n";
        task2(5,4);
    });

    std::cout << "等待执行任务\n";

    for (int i = 0; i < 3; ++i) {
        asio::post(pool, [&context]{context.run();});
    }

    context.run();
}