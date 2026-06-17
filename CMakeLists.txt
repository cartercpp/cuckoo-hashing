cmake_minimum_required(VERSION 4.2)
project(CuckooHashing)

set(CMAKE_CXX_STANDARD 23)

add_executable(CuckooHashing main.cpp
        cuckoo_hashing.h)
