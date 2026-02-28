cmake_minimum_required(VERSION 3.20)
project(quant_trading)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 头文件目录
include_directories(${CMAKE_SOURCE_DIR})

# 源文件
set(SOURCES
    main.cpp
    strategy/strategy.cpp
    risk/risk_manager.cpp
    engine/trading_engine.cpp
)

# 可执行文件
add_executable(trading ${SOURCES})

