cmake_minimum_required(VERSION 3.20)
project(MySDL3Project CXX)

#C++標準をC++20に指定
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

#実行ファイル(.exe 及び .dll)をbinフォルダーに集約する
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

if(MSVC)
    add_compile_options(/utf-8)
endif()

# 1. SDL3パッケージを検索
find_package(SDL3 REQUIRED CONFIG)

# 2. 実行ファイルを作成
add_executable(MySDL3Project ./src/main.cpp)

# 3. ターゲットにSDL3 をリンク
target_link_libraries(MySDL3Project PRIVATE SDL3::SDL3)