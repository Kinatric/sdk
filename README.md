# Kinatric C++ SDK

The Kinatric C++ SDK provides Cyclone DDS-based state subscriptions, motion control, and low-level joint interfaces for D2 and D2W robots. It connects to robots running the `d2_edge` gateway. For setup instructions, model-specific tutorials, and API references, see the Developer Guide in the Kinatric documentation center.

| Model | Public header | C++ namespace |
| --- | --- | --- |
| D2 | `<kinatric/robot/d2.hpp>` | `kinatric::robot::d2` |
| D2W | `<kinatric/robot/d2w.hpp>` | `kinatric::robot::d2w` |

## Building

Windows x64 release builds use Visual Studio 2019 (MSVC v142), C++17, CMake 3.20 or later, and Python 3.10 or later.

Before the first build, extract `cyclonedds-0.10.5` and `cyclonedds-cxx-0.10.5` into the same directory. Run the following commands from the SDK root to install the DDS dependencies locally in `.deps/dds/`, then build the SDK and examples.

```powershell
python -B ./scripts/bootstrap_dds.py --source-root 'D:\path\to\dds-sources'
cmake --preset windows-release
cmake --build --preset windows-release
```

Examples are located in `example/d2/` and `example/d2w/`. For the first connection, run the state subscription example for your robot model to verify the external DDS domain, network interface, and robot model profile. Before sending motion commands, the robot must have an active motion session and allow the SDK to acquire control.

## Creating a Release Package

Install the local packaging dependencies before creating the first package. The release script reads the version from `CMakeLists.txt`, compiles the SDK, and writes headers with comments removed, examples, and precompiled libraries to `kinatric_sdk_release/`. Before writing the package, it compiles the examples for both robot models using the files to be shipped. It then verifies the checksums of the packaged files.

```powershell
python -m pip install -r scripts/requirements-release.txt --target .deps/release-tools
.\scripts\publish.ps1
```

If a Release build matching the current source already exists, run `.\scripts\publish.ps1 -SkipBuild` to repackage it. Applications import the release package using `find_package(kinatric CONFIG REQUIRED)` and link against `kinatric::sdk`.

### Linux x86_64 and AArch64

On Ubuntu 24.04 x86_64, install CMake, Make, GCC/G++, `g++-aarch64-linux-gnu`, and the Python bindings for libclang. Build the native and AArch64 libraries from the same Cyclone DDS / CXX 0.10.5 sources.

```sh
python3 -B scripts/publish_portable.py linux --dds-source .deps/sources
```

The release script builds the D2 and D2W examples using the staged release files. Once both architectures pass validation, it writes intermediate archives to `build-distribution/archives/`. Use `--aarch64-toolchain` to specify a different cross-compilation toolchain and target system baseline.

### Android arm64-v8a

Build the SDK for API level 28 using Android NDK 28.2.13676358, CMake 3.22.1, and Ninja. By default, the script uses the Android ARM64 DDS libraries, headers, and licenses in `kinatric_sdk_release/thirdparty/`. When creating the first package, use `--dds` to specify an existing Android DDS dependency directory. Set `--idlc` to the version 0.10.5 IDL compiler that runs on the build host.

```powershell
$cmakeBin = 'E:\Android\Sdk\cmake\3.22.1\bin'
python -B scripts/publish_portable.py --cmake "$cmakeBin\cmake.exe" android `
  --ndk 'E:\Android\Sdk\ndk\28.2.13676358' `
  --idlc '.deps\dds\bin\idlc.exe' --ninja "$cmakeBin\ninja.exe"
```

The Android build writes intermediate archives to `build-distribution/archives/`. These are then assembled into the final release directory alongside the Linux libraries. The Android demo can use `-KinatricSdkDir` to point to `kinatric_sdk_release/`.

### Assembling All Platforms

After generating the Windows release files and the Linux and Android intermediate archives, run `python -B scripts/publish_portable.py assemble` from the SDK root. If Linux was built on another host, first copy its intermediate archives to the local `build-distribution/archives/` directory.

The final delivery directory is `kinatric_sdk_release/`. Public SDK headers are in `include/`. The `lib/`, `thirdparty/include/`, and `thirdparty/lib/` directories use the same target subdirectories: `x86_64/windows/`, `x86_64/linux/`, `aarch64/` (Linux), and `arm64-v8a/` (Android). The `manifest.json` file records the four targets and their file checksums.

The DDS `idl/` and `idlc/` directories contain build tool headers. The release package ships generated protocol headers and precompiled libraries. The SDK source project's `idl/` directory retains the protocol definitions, which are processed by `idlc` on the build host.

## Source Layout

- `include/kinatric/robot/` and `src/robot/` organize clients by robot model and function, sharing DDS channels and RPC infrastructure.
- `idl/`, `include/kinatric/idl/`, and `src/idl/` define the wire protocol and its language bindings. When changing DDS type names, field layouts, or API IDs, also verify compatibility with the robot-side implementation.
- `example/` contains C++ usage examples for each robot model. `packaging/` and `scripts/` provide release templates and build tools.

## License

For the license terms covering the SDK and third-party components, see [LICENSE](LICENSE) and [Third-Party Licenses](thirdparty/licenses/).

## Licensing policy

Kinatric-owned software is licensed under **GPL-3.0-or-later**. See [LICENSING.md](LICENSING.md), [LICENSE](LICENSE), and [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md) for scope and upstream notices.
