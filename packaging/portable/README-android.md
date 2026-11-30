# Kinatric C++ SDK for Android

This distribution targets Android arm64-v8a, API 28 and above. It includes the C++17 SDK, static Cyclone DDS 0.10.5 libraries, headers, and licenses. The binaries are built using Android NDK 28.2.13676358.

Configure your CMake project with the Android NDK toolchain and set `kinatric_DIR` to the `cmake` directory of the extracted package. Use the same NDK and C++ runtime as the application and its other native dependencies.

```cmake
find_package(kinatric CONFIG REQUIRED)
target_link_libraries(your_jni_library PRIVATE kinatric::sdk)
```

For the included console examples, configure with `ANDROID_ABI=arm64-v8a`, `ANDROID_PLATFORM=android-28` and `ANDROID_STL=c++_static`. Build with `cmake --build` and run the executables on an Android device.
