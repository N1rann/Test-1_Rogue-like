rmdir /s /q build
mkdir build
cmake --preset default
cmake --build --preset default
robocopy ".\assets" ".\build\bin\assets"