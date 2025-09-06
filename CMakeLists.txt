cmake_minimum_required(VERSION 3.10)

project(CppCMakeProject)

set(CMAKE_CXX_STANDARD 20)

include_directories(src)

file(GLOB SOURCES "src/*.cpp")

add_executable(CppCMakeProject ${SOURCES})