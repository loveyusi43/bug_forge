#include "crow.h"
#include <iostream>

std::string method_to_string(crow::HTTPMethod method)
{
    switch(method) {
        case crow::HTTPMethod::GET: return "GET";
        case crow::HTTPMethod::POST: return "POST";
        case crow::HTTPMethod::PUT: return "PUT";
        case crow::HTTPMethod::DELETE: return "DELETE";
        case crow::HTTPMethod::HEAD: return "HEAD";
        case crow::HTTPMethod::OPTIONS: return "OPTIONS";
        default: return "UNKNOWN";
    }
}

// 中间件打印请求日志
struct LoggerMiddleware
{
    struct context {};

    void before_handle(crow::request& req, crow::response&, context&)
    {
        std::cout << "收到请求: " << method_to_string(req.method) << " " << req.url << std::endl;
    }

    void after_handle(crow::request&, crow::response& res, context&)
    {
        std::cout << "响应状态码: " << res.code << std::endl;
    }
};

int main()
{
    crow::App<LoggerMiddleware> app;

    CROW_ROUTE(app, "/")([](){
        return "欢迎使用 Crow!";
    });

    CROW_ROUTE(app, "/hello/<string>")([](const std::string& name){
        return "Hello, " + name + "!";
    });

    CROW_ROUTE(app, "/json").methods(crow::HTTPMethod::POST)([](const crow::request& req){
        auto x = crow::json::load(req.body);
        if (!x)
            return crow::response(400, "无效的 JSON");

        std::string name = x["name"].s();
        int age = x["age"].i();

        crow::json::wvalue res;
        res["message"] = "你好, " + name;
        res["age_next_year"] = age + 1;

        return crow::response{res};
    });

    // 404 路由
    app.route_dynamic("*")([](){
        return crow::response(404, "404 找不到页面");
    });

    app.port(8080).multithreaded().run();

    return 0;
}
