#include <condition_variable>
#include <memory>
#include <mutex>
#include <stdexcept>
#include <string>
#include <vector>
#include <optional>
#include <chrono>
#include <random>
#include <thread>

#include "logger.h"

// ---------------------------------------------------------
// Dummy DB connection (replace with real client library)
// ---------------------------------------------------------
class DbConnection {
  public:
    DbConnection(const std::string &connStr) {
        LOG << "DbConnection created.";
    }
    std::string query(const std::string &key) {
        // Simulate work with a random delay
        thread_local std::mt19937 gen(std::random_device{}());
        std::uniform_int_distribution<> distrib(200, 1000); // ms
        auto sleep_duration = std::chrono::milliseconds(distrib(gen));
        std::this_thread::sleep_for(sleep_duration);
        return "Value_for_" + key;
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
        std::unique_lock lock(mtx);
        if (timeout) {
            if (!cv.wait_for(lock, *timeout, [&] { return available > 0; })) {
                LOG << "Timeout occurred while waiting for a connection.";
                throw std::runtime_error(
                    "Timeout while waiting for a connection");
            }
        } else {
            cv.wait(lock, [&] { return available > 0; });
        }
        for (auto &conn : pool) {
            if (conn) {
                // A log here would be too verbose. The caller can log if needed.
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
        auto start_time = std::chrono::high_resolution_clock::now();
        LOG << "Worker " << id << " starting.";
        std::string value =
            DbAccessor::instance().get("user_data_" + std::to_string(id));
        LOG << "Worker " << id << " got value: " << value;
        auto end_time = std::chrono::high_resolution_clock::now();
        auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end_time - start_time);
        LOG << "Worker " << id << " finished in " << duration.count() << " ms.";
    } catch (const std::exception &e) {
        LOG << "Worker " << id << " caught exception: " << e.what();
    }
}

int main() {
    LOG << "Application starting with 10 connections in pool.";

    std::vector<std::thread> threads;
    for (int i = 0; i < 50; ++i) { // Create more workers than connections
        threads.emplace_back(worker, i);
    }

    for (auto &t : threads) { t.join(); }

    LOG << "Application finished.";
    return 0;
}
