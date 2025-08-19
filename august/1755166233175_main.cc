#include <spdlog/spdlog.h>
#include <spdlog/sinks/stdout_color_sinks.h>
#include <spdlog/sinks/basic_file_sink.h>

int main() {
    std::shared_ptr<spdlog::logger> logger;

    // 开发模式，打印到控制台
    logger = spdlog::stdout_color_mt("console");

    // 发布模式，打印到文件
    //logger = spdlog::basic_logger_mt("file_logger", "logs.txt");

    // 设置日志级别为 trace，这样所有日志都会打印
    logger->set_level(spdlog::level::trace);

    // 打印各级别日志
    logger->trace("TRACE 级别日志");
    logger->debug("DEBUG 级别日志");
    logger->info("INFO 级别日志");
    logger->warn("WARN 级别日志");
    logger->error("ERROR 级别日志");
    logger->critical("CRITICAL 级别日志");

    return 0;
}
