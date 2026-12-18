@echo off
setlocal
cd /d "%~dp0"
if not exist lib\googletest\CMakeLists.txt (
    git clone --depth 1 --branch v1.17.0 https://github.com/google/googletest.git lib\googletest || exit /b 1
)
cmake -S src -B build -G Ninja -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=ON || exit /b 1
cmake --build build --parallel 4 || exit /b 1
ctest --test-dir build --output-on-failure || exit /b 1
if /i "%~1"=="bench" build\bin\benchmark.exe
