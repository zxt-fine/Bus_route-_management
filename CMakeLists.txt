cmake_minimum_required(VERSION 3.20)
project(TransitSystem C)

set(CMAKE_C_STANDARD 11) # 指定 C11 标准

# 包含所有源文件（main.c 和 station.c）
add_executable(Bus_route__management main.c
        station.c
        station.h
        station.c
        linearlist.c
        linearlist.h)
