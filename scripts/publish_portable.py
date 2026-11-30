# Copyright (c) 2026 Chengdu NavBot Technology Co., Ltd.
# SPDX-License-Identifier: GPL-3.0-or-later
"""Build and validate the Linux and Android binary distributions."""

import argparse
import hashlib
import json
import platform
import shutil
import subprocess
import tarfile
import tempfile
import zipfile
from pathlib import Path

from publish import DDS_COMPILER_HEADER_DIRS, RELEASE_DIR, SOURCE, safe_relative, sdk_version
from strip_comments import clang_lexer, release_bytes


LINUX_DDS_SONAMES = {"libddsc.so.0", "libddscxx.so.0"}
ANDROID_DDS_LIBRARY_NAMES = ("libddsc.a", "libddscxx.a")


def run(*command):
    command = list(map(str, command))
    print("+", subprocess.list2cmdline(command), flush=True)
    subprocess.run(command, check=True)


def configure(args, source, build, *options):
    run(args.cmake, "-S", source, "-B", build, "-DCMAKE_BUILD_TYPE=Release", *options)


def build(args, directory, *options):
    run(args.cmake, "--build", directory, "--parallel", args.jobs, *options)


def build_linux_dds(args, work, toolchain):
    prefix = work / "dds"
    for component, generator in (("cyclonedds", "BUILD_IDLC"), ("cyclonedds-cxx", "BUILD_IDLLIB")):
        source = args.dds_source / f"{component}-0.10.5"
        directory = work / component
        configure(
            args, source, directory, *toolchain,
            f"-DCMAKE_INSTALL_PREFIX={prefix}", "-DCMAKE_INSTALL_LIBDIR=lib",
            f"-DCycloneDDS_DIR={prefix / 'lib/cmake/CycloneDDS'}",
            "-DBUILD_SHARED_LIBS=ON", "-DBUILD_TESTING=OFF", "-DBUILD_EXAMPLES=OFF",
            "-DBUILD_DDSPERF=OFF", "-DENABLE_SHM=OFF", "-DENABLE_SECURITY=OFF", "-DENABLE_SSL=OFF",
            "-DCMAKE_INSTALL_RPATH=$ORIGIN", f"-D{generator}={'OFF' if toolchain else 'ON'}",
        )
        build(args, directory)
        run(args.cmake, "--install", directory)
    return prefix


def build_sdk(args, work, dds, idlc, toolchain, system):
    directory = work / "sdk"
    options = [f"-DKINATRIC_DDS_ROOT={dds}", f"-DKINATRIC_IDLC={idlc}", "-DBUILD_EXAMPLES=OFF"]
    if system == "Linux":
        options.extend((f"-DCycloneDDS_DIR={dds / 'lib/cmake/CycloneDDS'}",
                        f"-DCycloneDDS-CXX_DIR={dds / 'lib/cmake/CycloneDDS-CXX'}"))
    configure(args, SOURCE, directory, *toolchain, *options)
    build(args, directory, "--target", "kinatric_sdk")
    return directory / "libkinatric_sdk.a"


def target_directory(architecture, system):
    return Path(architecture, system.lower()) if architecture == "x86_64" else Path(architecture)


def stage_architecture(stage, system, architecture, sdk, headers, dds_libraries):
    target_dir = target_directory(architecture, system)
    sdk_dir = stage / "lib" / target_dir
    sdk_dir.mkdir(parents=True)
    shutil.copy2(sdk, sdk_dir)
    for source in headers.rglob("*"):
        relative = source.relative_to(headers)
        if source.is_file() and relative.parts[0] not in DDS_COMPILER_HEADER_DIRS:
            target = stage / "thirdparty/include" / target_dir / relative
            target.parent.mkdir(parents=True, exist_ok=True)
            shutil.copy2(source, target)
    dds_dir = stage / "thirdparty/lib" / target_dir
    dds_dir.mkdir(parents=True)
    names = ANDROID_DDS_LIBRARY_NAMES if system == "Android" else sorted(LINUX_DDS_SONAMES)
    for name in names:
        shutil.copy2(dds_libraries / name, dds_dir)


def portable_config(system, version):
    template = SOURCE / "packaging/portable/kinatricConfig.cmake.in"
    return template.read_text(encoding="utf-8").replace("@SDK_SYSTEM@", system).replace("@SDK_VERSION@", version)


def stage_common(stage, system, version):
    for name in ("include", "example"):
        for source in sorted((SOURCE / name).rglob("*")):
            if source.is_file():
                output = stage / source.relative_to(SOURCE)
                output.parent.mkdir(parents=True, exist_ok=True)
                sanitized = release_bytes(source)
                output.write_bytes(source.read_bytes() if sanitized is None else sanitized)

    cmake = stage / "cmake"
    cmake.mkdir()
    templates = SOURCE / "packaging/portable"
    (cmake / "kinatricConfig.cmake").write_text(portable_config(system, version), encoding="utf-8")
    shutil.copy2(templates / "KinatricDds.cmake", cmake)
    shutil.copy2(SOURCE / "cmake/KinatricRuntime.cmake", cmake)
    shutil.copy2(templates / "CMakeLists.txt", stage)
    for name in ("LICENSE", "LICENSING.md", "THIRD_PARTY_NOTICES.md"):
        shutil.copy2(SOURCE / name, stage)
    shutil.copytree(SOURCE / "licenses", stage / "licenses")
    shutil.copytree(SOURCE / "thirdparty/licenses", stage / "thirdparty/licenses")
    shutil.copy2(templates / f"README-{system.lower()}.md", stage / "README.md")


def validate(args, stage, directory, toolchain=()):
    configure(args, stage, directory, *toolchain)
    build(args, directory)


def archive(stage, destination, name, version, system, architectures):
    files = {}
    symlinks = {}
    for path in sorted(stage.rglob("*")):
        relative = path.relative_to(stage).as_posix()
        if path.is_symlink():
            symlinks[relative] = path.readlink().as_posix()
        elif path.is_file():
            files[relative] = hashlib.sha256(path.read_bytes()).hexdigest()
    manifest = dict(version=version, system=system, architectures=architectures, files=files, symlinks=symlinks)
    if system == "Android":
        manifest["debug_info"] = "stripped"
    (stage / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    if system == "Linux":
        artifact = destination / f"{name}.tar.gz"
        pending = stage.parent / artifact.name
        with tarfile.open(pending, "w:gz") as package:
            package.add(stage, arcname=name)
    else:
        artifact = destination / f"{name}.zip"
        pending = Path(shutil.make_archive(str(stage.parent / name), "zip", stage.parent, name))
    pending.replace(artifact)
    print(f"Published {artifact}", flush=True)


def publish_android(args, stage, work, validation):
    toolchain = (
        "-G", "Ninja", f"-DCMAKE_MAKE_PROGRAM={args.ninja}",
        f"-DCMAKE_TOOLCHAIN_FILE={args.ndk / 'build/cmake/android.toolchain.cmake'}",
        "-DANDROID_ABI=arm64-v8a", "-DANDROID_PLATFORM=android-28", "-DANDROID_STL=c++_static",
    )
    architecture = "arm64-v8a"
    sdk = build_sdk(args, work, args.dds, args.idlc, toolchain, "Android")
    headers = args.dds / "include"
    if (headers / "android").is_dir():
        headers /= "android"
    elif (headers / architecture).is_dir():
        headers /= architecture
    libraries = args.dds / "lib" / architecture
    if (libraries / "android").is_dir():
        libraries /= "android"
    stage_architecture(stage, "Android", architecture, sdk, headers, libraries)
    shutil.copytree(SOURCE / "thirdparty/include/nlohmann",
                    stage / "thirdparty/include" / architecture / "nlohmann", dirs_exist_ok=True)
    shutil.copytree(args.dds / "licenses", stage / "thirdparty/licenses", dirs_exist_ok=True)
    provenance = args.dds / "dds-provenance.json"
    if not provenance.is_file():
        provenance = args.dds / "provenance.json"
    metadata = json.loads(provenance.read_bytes())
    dds_libraries = {name: stage / "thirdparty/lib" / architecture / name for name in ANDROID_DDS_LIBRARY_NAMES}
    input_hashes = {name: hashlib.sha256(path.read_bytes()).hexdigest() for name, path in dds_libraries.items()}
    if metadata["sha256"] != input_hashes:
        raise RuntimeError("Android DDS input libraries do not match their provenance checksums")

    host = platform.system()
    host_tag = {"Windows": "windows-x86_64", "Linux": "linux-x86_64", "Darwin": "darwin-x86_64"}[host]
    executable = "llvm-strip.exe" if host == "Windows" else "llvm-strip"
    strip = args.ndk / "toolchains/llvm/prebuilt" / host_tag / "bin" / executable
    run(strip, "--strip-debug", stage / "lib" / architecture / sdk.name, *dds_libraries.values())
    metadata.setdefault("unstripped_sha256", input_hashes)
    metadata["sha256"] = {name: hashlib.sha256(path.read_bytes()).hexdigest() for name, path in dds_libraries.items()}
    metadata["debug_info"] = "stripped"
    (stage / "thirdparty/dds-provenance.json").write_text(json.dumps(metadata, indent=2) + "\n", encoding="utf-8")
    shutil.copy2(args.ndk / "NOTICE.toolchain", stage / "thirdparty/licenses/android-ndk-toolchain-NOTICE.txt")
    validate(args, stage, validation, toolchain)
    return [architecture]


def publish_linux(args, stage, work, validation):
    if platform.system() != "Linux" or platform.machine() != "x86_64":
        raise SystemExit("Build the combined Linux distribution on an x86_64 Linux host")
    cross = (f"-DCMAKE_TOOLCHAIN_FILE={args.aarch64_toolchain}",)
    native_dds = build_linux_dds(args, work / "x86_64", ())
    idlc = native_dds / "bin/idlc"
    targets = (("x86_64", (), native_dds),
               ("aarch64", cross, build_linux_dds(args, work / "aarch64", cross)))
    for architecture, toolchain, dds in targets:
        sdk = build_sdk(args, work / architecture, dds, idlc, toolchain, "Linux")
        stage_architecture(stage, "Linux", architecture, sdk, dds / "include", dds / "lib")
        validate(args, stage, validation / architecture, toolchain)
    return [target[0] for target in targets]


def archive_target_paths(path, manifest):
    # Older archives used a shared OS header tree or a flat architecture directory.
    for root in (Path("lib"), Path("thirdparty/lib"), Path("thirdparty/include")):
        if not path.is_relative_to(root):
            continue
        first, *rest = path.relative_to(root).parts
        system = manifest["system"]
        if root == Path("thirdparty/include") and first == system.lower():
            architectures = manifest["architectures"]
        elif first in manifest["architectures"]:
            architectures = [first]
            if rest and rest[0] == system.lower():
                rest = rest[1:]
        else:
            raise RuntimeError(f"Unexpected target in {path}")
        if root == Path("thirdparty/include") and rest[0] in DDS_COMPILER_HEADER_DIRS:
            return []
        return [root / target_directory(arch, system) / Path(*rest) for arch in architectures]
    return [path]


def is_linux_dds_alias(path):
    return (len(path.parts) == 4 and path.parts[:2] == ("thirdparty", "lib")
            and path.name.startswith(("libddsc.so", "libddscxx.so")) and path.name not in LINUX_DDS_SONAMES)


def stage_prebuilts(stage, read, manifest, shared):
    for name, checksum in manifest["files"].items():
        if name in ("LICENSE", "LICENSING.md", "THIRD_PARTY_NOTICES.md") or name.startswith("licenses/") or name.startswith("include/") or (name.startswith("thirdparty/") and name in shared):
            if shared.get(name) != checksum:
                raise RuntimeError(f"The release inputs disagree on {name}")
            continue
        if name.startswith(("lib/", "thirdparty/")):
            relative = safe_relative(name)
            if is_linux_dds_alias(relative):
                continue
            content = read(name)
            if hashlib.sha256(content).hexdigest() != checksum:
                raise RuntimeError(f"Checksum mismatch in platform archive: {name}")
            for destination in archive_target_paths(relative, manifest):
                target = stage / destination
                target.parent.mkdir(parents=True, exist_ok=True)
                target.write_bytes(content)

    for name, link in manifest["symlinks"].items():
        path = safe_relative(name)
        if is_linux_dds_alias(path):
            continue
        if not name.startswith("thirdparty/lib/") or safe_relative(link).parts != (link,):
            raise RuntimeError(f"Invalid DDS library alias: {name} -> {link}")
        content = read(name)
        if hashlib.sha256(content).hexdigest() != manifest["files"].get(path.with_name(link).as_posix()):
            raise RuntimeError(f"DDS library alias does not match its archived target: {name}")
        destination, = archive_target_paths(path, manifest)
        target = stage / destination
        target.parent.mkdir(parents=True, exist_ok=True)
        target.write_bytes(content)


def assemble_release(output, version):
    windows = json.loads((RELEASE_DIR / ".release/manifest.json").read_bytes())
    if windows["version"] != version or not windows["platform"].startswith("windows-x86_64-"):
        raise RuntimeError(f"Expected the Windows x86_64 release for Kinatric SDK {version}")
    for name, checksum in windows["files"].items():
        path = RELEASE_DIR / safe_relative(name)
        if hashlib.sha256(path.read_bytes()).hexdigest() != checksum:
            raise RuntimeError(f"Windows release file checksum mismatch: {name}")
    previous_manifest = RELEASE_DIR / "manifest.json"
    previous = json.loads(previous_manifest.read_bytes()) if previous_manifest.is_file() else {"files": {}}
    prefix = f"kinatric-sdk-{version}"
    targets = {"Windows": ["x86_64"], "Linux": ["x86_64", "aarch64"], "Android": ["arm64-v8a"]}
    with tempfile.TemporaryDirectory(prefix=".assemble-", dir=RELEASE_DIR) as temporary:
        stage = Path(temporary)
        linux = f"{prefix}-linux"
        with tarfile.open(output / f"{linux}.tar.gz") as package:
            def read_linux(name):
                with package.extractfile(f"{linux}/{name}") as entry:
                    return entry.read()

            manifest = json.loads(read_linux("manifest.json"))
            if (manifest["version"], manifest["system"], manifest["architectures"]) != (version, "Linux", targets["Linux"]):
                raise RuntimeError("Unexpected target or version in Linux archive")
            stage_prebuilts(stage, read_linux, manifest, windows["files"])

        android = f"{prefix}-android-arm64-v8a"
        with zipfile.ZipFile(output / f"{android}.zip") as package:
            manifest = json.loads(package.read(f"{android}/manifest.json"))
            if (manifest["version"], manifest["system"], manifest["architectures"]) != (version, "Android", targets["Android"]):
                raise RuntimeError("Unexpected target or version in Android archive")
            if manifest.get("debug_info") != "stripped":
                raise RuntimeError("Rebuild the Android archive with the current publisher before assembling the release")
            stage_prebuilts(stage, lambda name: package.read(f"{android}/{name}"), manifest, windows["files"])

        cmake = stage / "cmake"
        cmake.mkdir()
        portable = cmake / "KinatricPortableConfig.cmake"
        portable.write_text(portable_config("", version), encoding="utf-8")
        shutil.copy2(SOURCE / "packaging/portable/KinatricDds.cmake", cmake)
        files = dict(windows["files"])
        staged = sorted(source for source in stage.rglob("*") if source.is_file())
        for source in staged:
            files[source.relative_to(stage).as_posix()] = hashlib.sha256(source.read_bytes()).hexdigest()
        obsolete = []
        for name in previous["files"].keys() - files.keys():
            path = RELEASE_DIR / safe_relative(name)
            if path.exists():
                if path.resolve() != path or hashlib.sha256(path.read_bytes()).hexdigest() != previous["files"][name]:
                    raise RuntimeError(f"Obsolete file differs from the previous release: {name}")
                obsolete.append(path)
        for source in staged:
            target = RELEASE_DIR / source.relative_to(stage)
            target.parent.mkdir(parents=True, exist_ok=True)
            source.replace(target)
        for path in obsolete:
            path.unlink()
            parent = path.parent
            while parent != RELEASE_DIR:
                try:
                    parent.rmdir()
                except OSError:
                    break
                parent = parent.parent
        manifest_file = stage / "manifest.json"
        manifest_file.write_text(json.dumps({"version": version, "targets": targets, "files": files}, indent=2) + "\n",
                                 encoding="utf-8")
        manifest_file.replace(RELEASE_DIR / "manifest.json")
    print(f"Published four native SDK targets to {RELEASE_DIR}", flush=True)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--cmake", default="cmake")
    parser.add_argument("--jobs", type=int, default=4)
    parser.add_argument("--output", type=Path, default=SOURCE / "build-distribution/archives")
    platforms = parser.add_subparsers(dest="platform", required=True)
    linux = platforms.add_parser("linux")
    linux.add_argument("--dds-source", type=lambda value: Path(value).resolve(), required=True)
    linux.add_argument("--aarch64-toolchain", type=lambda value: Path(value).resolve(),
                       default=SOURCE / "cmake/toolchains/linux-aarch64.cmake")
    android = platforms.add_parser("android")
    android.add_argument("--ndk", type=lambda value: Path(value).resolve(), required=True)
    android.add_argument("--dds", type=lambda value: Path(value).resolve(), default=RELEASE_DIR / "thirdparty",
                         help="Android DDS dependency directory (defaults to the SDK release thirdparty directory)")
    android.add_argument("--idlc", type=lambda value: Path(value).resolve(), required=True)
    android.add_argument("--ninja", default=shutil.which("ninja") or "ninja")
    platforms.add_parser("assemble", help="install Linux and Android SDK libraries into the release directory")
    args = parser.parse_args()
    args.output = args.output.resolve()
    args.output.mkdir(parents=True, exist_ok=True)
    version = sdk_version()
    if args.platform == "assemble":
        assemble_release(args.output, version)
        return

    clang_lexer()
    system = "Linux" if args.platform == "linux" else "Android"
    suffix = "linux" if system == "Linux" else "android-arm64-v8a"
    name = f"kinatric-sdk-{version}-{suffix}"
    work = SOURCE / "build-distribution" / suffix
    publisher = publish_linux if system == "Linux" else publish_android
    with tempfile.TemporaryDirectory(prefix=".publish-", dir=args.output) as temporary:
        stage = Path(temporary) / name
        stage_common(stage, system, version)
        architectures = publisher(args, stage, work, Path(temporary) / "validate")
        archive(stage, args.output, name, version, system, architectures)


if __name__ == "__main__":
    main()
