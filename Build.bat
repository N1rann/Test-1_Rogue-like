cmake --preset default
cmake --build --preset default
robocopy ".\assets" ".\build\bin\assets"