cmake_minimum_required(VERSION 3.10)

project(datasLogger)

include_directories(.)
add_library(dlogger SHARED dlogger.c)