cmake_minimum_required(VERSION 3.20)
project(SnakeGame)

# 设置C++标准（C++17兼容SFML 3.0.2）
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 查找SFML 3.0.2库
find_package(SFML 3.0.2 COMPONENTS Graphics Window System REQUIRED)

# 收集所有源文件
file(GLOB_RECURSE SOURCES
    "main.cpp"
    "core/*.cpp"
    "systems/*.cpp"
    "gameplay/*.cpp"
    "persistence/*.cpp"
)

# 收集所有头文件目录
include_directories(
    ${CMAKE_SOURCE_DIR}
    ${CMAKE_SOURCE_DIR}/core
    ${CMAKE_SOURCE_DIR}/systems
    ${CMAKE_SOURCE_DIR}/gameplay
    ${CMAKE_SOURCE_DIR}/persistence
)

# 生成可执行文件
add_executable(SnakeGame ${SOURCES})

# 链接SFML库
target_link_libraries(SnakeGame PRIVATE SFML::Graphics SFML::Window SFML::System)

# MinGW编译优化
if(MINGW)
    target_compile_options(SnakeGame PRIVATE -O2 -Wall -Wextra)
endif()