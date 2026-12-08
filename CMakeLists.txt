cmake_minimum_required(VERSION 3.20)
project(MySDL3Project CXX)

# C++標準の指定
set(CMAKE_CXX_STANDARD 20)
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
find_package(SDL3_ttf REQUIRED CONFIG)

file(GLOB_RECURSE GAME_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
)
# 2. 実行ファイルを作成
add_executable(MySDL3Project ${GAME_SOURCES})

# Windows: コンソールウィンドウを出さない GUI アプリとしてビルド
if(WIN32)
    set_target_properties(MySDL3Project PROPERTIES WIN32_EXECUTABLE TRUE)
endif()

# macOS: アプリケーションバンドル（.app）として構成
if(APPLE)
    set_target_properties(MySDL3Project PROPERTIES MACOSX_BUNDLE TRUE)
endif()

# 3. ターゲットに SDL3::SDL3 をリンク
target_link_libraries(MySDL3Project PRIVATE
    SDL3::SDL3
    SDL3_ttf::SDL3_ttf
    )