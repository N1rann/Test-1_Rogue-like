cmake_minimum_required(VERSION 3.10)
project(MySDL3Project CXX)

# C++標準の指定
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
# 実行ファイルもライブラリ（DLLなど）もすべて build/bin/Debug (または Release) に集約する
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/$<CONFIG>)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/$<CONFIG>)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/$<CONFIG>)

if(MSVC)
    add_compile_options(/utf-8)
endif()

# 1. SDL3パッケージを検索
find_package(SDL3 REQUIRED CONFIG)

# 2. 実行ファイルを作成
add_executable(MySDL3Project ./src/main.cpp)

# 3. ターゲットに SDL3::SDL3 をリンク
target_link_libraries(MySDL3Project PRIVATE SDL3::SDL3)