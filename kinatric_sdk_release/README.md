# Kinatric C++ SDK

Kinatric C++ SDK 2.3.0 provides DDS communication and robot control for Kinatric D2 and D2W.

## Target platforms

| Target | SDK library | Compiler and runtime |
| --- | --- | --- |
| Windows x86_64 | `lib/x86_64/windows/kinatric_sdk.lib` | Visual Studio 2019, MSVC v142 |
| Linux x86_64 | `lib/x86_64/linux/libkinatric_sdk.a` | Ubuntu 24.04, GCC 13 |
| Linux AArch64 | `lib/aarch64/libkinatric_sdk.a` | Ubuntu 24.04, GCC 13 |
| Android arm64-v8a | `lib/arm64-v8a/libkinatric_sdk.a` | Android NDK 28.2.13676358, API 28 or newer |

The public SDK headers are in `include/`. The same four target directories shown under `lib/` also appear under `thirdparty/include/` for DDS headers and `thirdparty/lib/` for DDS libraries. Use CMake 3.20 or later and a C++17 toolchain for the target.

## Build the examples

```powershell
cmake -S . -B build -G "Visual Studio 16 2019" -A x64
cmake --build build --config Release
```

The examples are in `example/d2/` and `example/d2w/`. For a native Linux build, configure with `cmake -S . -B build -DCMAKE_BUILD_TYPE=Release`. Deploy both Linux DDS runtime files, `libddsc.so.0` and `libddscxx.so.0`, for the target architecture.

For your own project, point `kinatric_DIR` at this directory's `cmake/` folder. For Android, configure with the NDK toolchain and `ANDROID_ABI=arm64-v8a`. `find_package(kinatric CONFIG REQUIRED)` selects the matching SDK and DDS, and your application links `kinatric::sdk`.

## Documentation

See the Developer Guide in the Kinatric Documentation Center for setup, tutorials, and API reference.

## Licensing policy

Kinatric-owned software is licensed under **GPL-3.0-or-later**. See [LICENSING.md](LICENSING.md), [LICENSE](LICENSE), and [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md) for scope and upstream notices.
