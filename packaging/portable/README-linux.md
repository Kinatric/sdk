# Kinatric C++ SDK for Linux

This distribution includes Linux x86_64 and AArch64 libraries built on Ubuntu 24.04 with GCC 13. The two architectures use the same public SDK and Cyclone DDS 0.10.5 headers and carry their own compiled libraries. CMake chooses the libraries using the target system architecture.

From the extracted directory, build the examples with CMake 3.20 or newer and a C++17 compiler.

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
```

In another project, pass `-Dkinatric_DIR=/path/to/extracted/package/cmake` at configure time.

```cmake
find_package(kinatric CONFIG REQUIRED)
target_link_libraries(your_target PRIVATE kinatric::sdk)
```

Deploy both DDS runtime files, `libddsc.so.0` and `libddscxx.so.0`, for the target architecture. If you install your executable separately, configure its runtime search path to include the DDS library directory or install those libraries into a system search path.
