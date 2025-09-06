#include <condition_variable>
#include <memory>
#include <mutex>
#include <stdexcept>
#include <string>
#include <vector>
#include <optional>
#include <chrono>
#include <thread>

#include "logger.h"

// ---------------------------------------------------------
// Dummy DB connection (replace with real client library)
// ---------------------------------------------------------
class DbConnection {
  public:
    DbConnection(const std::string &connStr) {
        LOG << "Connection object created.";
    }
    std::string query(const std::string &key) {
        return "Value_for_" + key; // stub
    }
};

// ---------------------------------------------------------
// Connection Pool
// ---------------------------------------------------------
class ConnectionPool {
    std::vector<std::unique_ptr<DbConnection>> pool;
    std::mutex mtx;
    std::condition_variable cv;
    size_t available;

  public:
    ConnectionPool(const std::string &connStr, size_t size) : available(size) {
        for (size_t i = 0; i < size; i++) {
            pool.push_back(std::make_unique<DbConnection>(connStr));
        }
    }

    DbConnection *
    acquire(std::optional<std::chrono::milliseconds> timeout = std::nullopt) {
        LOG << "Attempting to acquire connection...";
        std::unique_lock lock(mtx);
        if (timeout) {
            LOG << "Waiting for connection with timeout...";
            if (!cv.wait_for(lock, *timeout, [&] { return available > 0; })) {
                LOG << "Timeout occurred.";
                throw std::runtime_error(
                    "Timeout while waiting for a connection");
            }
        } else {
            LOG << "Waiting for connection indefinitely...";
            cv.wait(lock, [&] { return available > 0; });
        }
        for (auto &conn : pool) {
            if (conn) {
                LOG << "Connection acquired.";
                auto *c = conn.release();
                available--;
                return c;
            }
        }
        throw std::runtime_error("No connection available");
    }

    void release(DbConnection *conn) {
        std::lock_guard lock(mtx);
        for (auto &slot : pool) {
            if (!slot) {
                slot.reset(conn);
                LOG << "Connection released back to pool.";
                available++;
                cv.notify_one();
                return;
            }
        }
        throw std::runtime_error("Connection release failed");
    }
};

// ---------------------------------------------------------
// Singleton DbAccessor
// ---------------------------------------------------------
class DbAccessor {
    ConnectionPool pool;

    DbAccessor(const std::string &connStr, size_t poolSize)
        : pool(connStr, poolSize) {}

  public:
    // Get singleton instance
    static DbAccessor &instance() {
        static DbAccessor inst("db_conn_string", 10); // configurable
        return inst;
    }

    std::string get(const std::string &key) {
        std::string val;

        LOG << "Requesting data for key: " << key;
        // Query DB
        DbConnection *conn = pool.acquire();
        try {
            val = conn->query(key); // This is where the work happens
            pool.release(conn);
        } catch (...) {
            pool.release(conn);
            throw;
        }

        return val;
    }
};

// ---------------------------------------------------------
// Main
// ---------------------------------------------------------
void worker(int id) {
    try {
        LOG << "Worker " << id << " starting.";
        std::string value =
            DbAccessor::instance().get("user_data_" + std::to_string(id));
        LOG << "Worker " << id << " got value: " << value;
    } catch (const std::exception &e) {
        LOG << "Worker " << id << " caught exception: " << e.what();
    }
}

int main() {
    LOG << "Application starting with 10 connections in pool.";

    std::vector<std::thread> threads;
    for (int i = 0; i < 15; ++i) { // Create more workers than connections
        threads.emplace_back(worker, i);
    }

    for (auto &t : threads) { t.join(); }

    LOG << "Application finished.";
    return 0;
}
