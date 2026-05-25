cmake_minimum_required(VERSION 3.10)

project(example1)

LINK_DIRECTORIES(${PROJECT_SOURCE_DIR})

add_executable(main main.c dlogger.h)
target_link_libraries(main PRIVATE libdlogger.dll)