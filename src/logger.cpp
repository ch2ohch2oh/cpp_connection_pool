#include "logger.h"

#include <chrono>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <thread>

Logger &Logger::instance() {
    static Logger inst;
    return inst;
}

void Logger::log(const std::string &message) {
    std::lock_guard lock(mtx);
    auto now = std::chrono::system_clock::now();
    // C++20 provides a thread-safe way to format time.
    // For simplicity and broader compiler compatibility, we use std::localtime.
    // In C++20, std::format with std::chrono::current_zone would be preferred.

    std::time_t tt = std::chrono::system_clock::to_time_t(now);
    auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(now.time_since_epoch()) % 1000;
    std::tm tm = *std::localtime(&tt); // Use localtime for local time conversion

    std::cout << std::put_time(&tm, "%Y-%m-%d %H:%M:%S") 
              << '.' << std::setfill('0') << std::setw(3) << ms.count() << " "
              << message << std::endl;
}