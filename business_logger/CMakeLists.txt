cmake_minimum_required(VERSION 3.10)
project(business_logger)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 查找 spdlog
find_package(spdlog REQUIRED)

# 添加可执行文件
add_executable(business_logger_example example.cpp business_logger_manager.cpp)

# 链接 spdlog 库
target_link_libraries(business_logger_example PRIVATE spdlog::spdlog)

# 包含头文件目录
target_include_directories(business_logger_example PRIVATE .)