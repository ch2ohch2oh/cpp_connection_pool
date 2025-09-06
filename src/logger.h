#pragma once

#include <memory>
#include <mutex>
#include <sstream>
#include <string>

// ---------------------------------------------------------
// Basic Thread-Safe Logger
// ---------------------------------------------------------
class Logger {
    std::mutex mtx;

    Logger() = default;

  public:
    Logger(const Logger &) = delete;
    Logger &operator=(const Logger &) = delete;

    static Logger &instance();

    void log(const std::string &message);
};

// ---------------------------------------------------------
// Log Stream helper
// ---------------------------------------------------------
class LogStream {
    std::stringstream buffer;

  public:
    LogStream() = default;
    ~LogStream() {
        if (!buffer.str().empty()) {
            Logger::instance().log(buffer.str());
        }
    }

    template <typename T>
    LogStream &operator<<(const T &data) {
        buffer << data;
        return *this;
    }
};

#define LOG LogStream()