# pmpp

Projects for each chapter of Programming Massively Parallel Processors (4th edition), in c++ and CUDA, work in progress.

## Build

Needs CMake, Ninja and a C++20 compiler. 

```
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build
```
