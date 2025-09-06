cmake_minimum_required(VERSION 3.10)
project(cpp_connection_pool)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Define the executable and its source files
add_executable(
    connection_pool_demo
    src/main.cpp
    src/logger.cpp)

# Add the 'src' directory to the include path for our target
target_include_directories(connection_pool_demo PUBLIC src)

# Link against the threads library, required for std::thread, std::mutex, etc.
find_package(Threads REQUIRED)
target_link_libraries(connection_pool_demo PRIVATE Threads::Threads)

# --- AddressSanitizer (ASan) Support ---
# Add a CMake option to toggle ASan. Disabled by default.
# Usage: cmake -DENABLE_ASAN=ON ..
option(ENABLE_ASAN "Enable AddressSanitizer" ON)

if(ENABLE_ASAN)
    if(CMAKE_CXX_COMPILER_ID MATCHES "Clang|GNU")
        message(STATUS "AddressSanitizer enabled")
        # Add -fno-omit-frame-pointer for better stack traces with ASan
        target_compile_options(
            connection_pool_demo PRIVATE -fsanitize=address -g -O1
                                     -fno-omit-frame-pointer)
        target_link_libraries(connection_pool_demo PRIVATE -fsanitize=address)
    else()
        message(WARNING "AddressSanitizer is not supported on this compiler")
    endif()
endif()
