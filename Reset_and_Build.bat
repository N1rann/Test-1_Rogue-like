rm -rf build CMakeFiles
mkdir build
cmake -B build -S . -G "Ninja" -DCMAKE_TOOLCHAIN_FILE=C:/Users/Tanus/bin/vcpkg/scripts/buildsystems/vcpkg.cmake