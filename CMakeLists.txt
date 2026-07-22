cmake_minimum_required(VERSION 3.10)
project(MySDL3Project CXX)

# C++標準の指定
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(MSVC)
    add_compile_options(/utf-8)
endif()

# 1. SDL3パッケージを検索
find_package(SDL3 REQUIRED CONFIG)

# 2. 実行ファイルを作成
add_executable(MySDL3Project main.cpp)

# 3. ターゲットに SDL3::SDL3 をリンク
target_link_libraries(MySDL3Project PRIVATE SDL3::SDL3)