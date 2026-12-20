cmake_minimum_required(VERSION 3.10.0)
project(ECE151-gradebook VERSION 0.1.0 LANGUAGES C CXX)

add_executable(ECE151-gradebook main.cpp)

if(UNIX)
target_compile_options(ECE151-gradebook PRIVATE -Wall -Wextra -Wpedantic)    
endif()


