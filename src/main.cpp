#include <httplib.h>
#include <atomic>
#include <chrono>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <sstream>

std::atomic<int> click_count{0};

std::string get_timestamp() {
    auto now = std::chrono::system_clock::now();
    auto time = std::chrono::system_clock::to_time_t(now);
    std::stringstream ss;
    ss << std::put_time(std::localtime(&time), "%Y-%m-%d %H:%M:%S");
    return ss.str();
}

int main() {
    
    httplib::Server svr;

    std::cout << "[" << get_timestamp() << "] Starting click-server on port 8080..." << std::endl;

    svr.Get("/click", [](const httplib::Request&, httplib::Response& res) {
        int count = ++click_count;
        std::cout << "[" << get_timestamp() << "] Click #" << count << " recorded" << std::endl;

        std::stringstream json;
        json << R"({"count": )" << count << R"(, "message": "Click recorded!"})";
        res.set_content(json.str(), "application/json");
    });

    svr.Get("/status", [](const httplib::Request&, httplib::Response& res) {
        int count = click_count.load();
        std::stringstream json;
        json << R"({"status": "running", "total_clicks": )" << count << "}";
        res.set_content(json.str(), "application/json");
    });

    svr.Get("/", [](const httplib::Request&, httplib::Response& res) {
        res.set_content(R"({"service": "click-server", "endpoints": ["/click", "/status"]})", "application/json");
    });

    std::cout << "[" << get_timestamp() << "] Server ready. Endpoints: /click, /status" << std::endl;
    svr.listen("0.0.0.0", 8080);

    return 0;
}
