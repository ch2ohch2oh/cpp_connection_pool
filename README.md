# C++ Connection Pool Demo

This project is a C++ application that demonstrates a simple, thread-safe database connection pool. It's built using modern C++ (C++17) and CMake.

## Overview

The core of the project is a `ConnectionPool` class that manages a fixed number of `DbConnection` objects. Multiple worker threads contend for these connections to perform simulated database queries. This example showcases common concurrency patterns in C++, such as mutexes, condition variables, and smart pointers for resource management.

## Features

- A thread-safe connection pool for managing a finite number of resources.
- Singleton `DbAccessor` to provide a global point of access to the connection pool.
- A multi-threaded environment simulating concurrent database access.
- CMake-based build system.
- Integrated support for AddressSanitizer (ASan) to detect memory errors.
- Timestamped and thread-safe logging with thread ID display.

## Project Structure

```
cpp_connection_pool/
├── src/
│   ├── main.cpp        # Contains ConnectionPool, DbAccessor, and main worker logic
│   ├── logger.cpp      # Implementation of the singleton Logger
│   └── logger.h        # Declaration of the Logger
├── CMakeLists.txt      # CMake configuration file
└── README.md           # This file
```

## Building the Project

### Prerequisites

- A C++17 compatible compiler (e.g., GCC, Clang)
- CMake (version 3.10 or higher)
- `make` or another build tool

### Build Instructions

1.  Navigate to the project's root directory.
2.  Create and enter a build directory:
    ```bash
    mkdir build
    cd build
    ```
3.  Run CMake to configure the project. By default, AddressSanitizer (ASan) is **enabled**.
    ```bash
    cmake ..
    ```
    To build without ASan, disable it with the following command:
    ```bash
    cmake -DENABLE_ASAN=OFF ..
    ```
4.  Compile the project:
    ```bash
    make
    ```

## Running the Application

After a successful build, the executable (`connection_pool_demo`) will be located in the `build` directory.

```bash
./connection_pool_demo
```

The application will start 50 worker threads that compete for 10 available database connections from the pool. You will see log output showing workers acquiring connections, performing work, and releasing them back to the pool.
