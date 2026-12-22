rmdir /s /q build
mkdir build
robocopy ".\assets" ".\build\bin\assets"
cmake --preset default
cmake --build --preset default