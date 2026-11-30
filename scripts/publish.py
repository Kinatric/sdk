# Copyright (c) 2026 Chengdu NavBot Technology Co., Ltd.
# SPDX-License-Identifier: GPL-3.0-or-later
"""Build, verify and update the binary SDK distribution.

Stage the complete distribution in a temporary directory, then apply the update
using the previous release manifest.
"""
from pathlib import Path
import argparse,json,hashlib,shutil,subprocess,tempfile,os,re
from strip_comments import clang_lexer, release_bytes
SOURCE=Path(__file__).resolve().parents[1]
RELEASE_DIR=SOURCE/'kinatric_sdk_release'
DDS_COMPILER_HEADER_DIRS = {"idl", "idlc"}


def sdk_version():
    cmake_source = (SOURCE / "CMakeLists.txt").read_text(encoding="utf-8")
    match = re.search(r"(?im)^\s*project\(\s*kinatric_sdk\s+VERSION\s+(\d+\.\d+\.\d+)\b", cmake_source)
    if not match:
        raise RuntimeError("Could not find the Kinatric SDK version in CMakeLists.txt")
    return match.group(1)


def run(args):
    print('+',' '.join(map(str,args)),flush=True)
    subprocess.run(list(map(str,args)),check=True)
def put(root,relative,content):
    p=root/relative;p.parent.mkdir(parents=True,exist_ok=True)
    if isinstance(content,bytes):p.write_bytes(content)
    else:p.write_text(content,encoding='utf-8')
def safe_relative(name):
    p=Path(name)
    if p.is_absolute() or '..' in p.parts:raise RuntimeError('unsafe manifest path')
    return p
def update_release(stage, version):
    destination = RELEASE_DIR.resolve()
    if destination != RELEASE_DIR:
        raise RuntimeError('release directory redirects to another path: ' + str(destination))
    marker=destination/'.release/manifest.json'
    if destination.exists() and any(destination.iterdir()) and not marker.exists():
        raise RuntimeError('nonempty destination is not managed by this publisher')
    previous=json.loads(marker.read_text(encoding='utf-8')).get('files',{}) if marker.exists() else {}
    files={str(p.relative_to(stage)).replace('\\','/'):hashlib.sha256(p.read_bytes()).hexdigest() for p in stage.rglob('*')if p.is_file()}
    for name,digest in files.items():
        path=destination/safe_relative(name)
        if path.is_file() and hashlib.sha256(path.read_bytes()).hexdigest()==digest:
            continue
        path.parent.mkdir(parents=True,exist_ok=True)
        with tempfile.TemporaryDirectory(prefix='.publish-',dir=path.parent) as folder:
            pending=Path(folder)/path.name
            shutil.copy2(stage/name,pending)
            pending.replace(path)
    # Remove obsolete files only if they were recorded in the previous release manifest.
    for name in previous.keys()-files.keys():
        path=destination/safe_relative(name)
        if path.is_file():
            path.unlink()
            parent=path.parent
            while parent != destination and parent.is_relative_to(destination):
                try:parent.rmdir()
                except OSError:break
                parent=parent.parent
    for name, digest in files.items():
        if hashlib.sha256((destination / name).read_bytes()).hexdigest() != digest:
            raise RuntimeError(f"Release file checksum mismatch: {name}")
    put(destination,'.release/manifest.json',json.dumps({'version':version,'platform':'windows-x86_64-msvc-v142-release','files':files},ensure_ascii=False,indent=2))
def main():
    parser = argparse.ArgumentParser(description="Build and package the Kinatric SDK for Windows x64.")
    parser.add_argument('--skip-build', action='store_true')
    parser.add_argument('--cmake', default=shutil.which('cmake') or 'cmake')
    args = parser.parse_args()
    if os.name!='nt':raise RuntimeError('this first binary packaging recipe targets Windows x64')
    clang_lexer()
    version = sdk_version()
    build=SOURCE/'build-d2'
    if not args.skip_build:
        run([args.cmake,'-S',SOURCE,'-B',build,'-G','Visual Studio 16 2019','-A','x64'])
        run([args.cmake,'--build',build,'--config','Release','--parallel','2'])
    with tempfile.TemporaryDirectory(prefix='kinatric-sdk2-release-')as tmp:
        stage=Path(tmp)
        for sub in ['include','example']:
            for p in (SOURCE/sub).rglob('*'):
                if not p.is_file():continue
                content=release_bytes(p)
                put(stage,p.relative_to(SOURCE),p.read_bytes() if content is None else content)
        dds=SOURCE/'.deps/dds'
        for p in (dds/'include').rglob('*'):
            relative = p.relative_to(dds / 'include')
            if p.is_file() and relative.parts[0] not in DDS_COMPILER_HEADER_DIRS:
                content=release_bytes(p)
                put(stage,Path('thirdparty/include/x86_64/windows')/relative,p.read_bytes() if content is None else content)
        for name,folder in [('ddsc.lib','lib'),('ddscxx.lib','lib'),('ddsc.dll','bin'),('ddscxx.dll','bin')]:
            put(stage,'thirdparty/lib/x86_64/windows/'+name,(dds/folder/name).read_bytes())
        put(stage,'lib/x86_64/windows/kinatric_sdk.lib',(build/'Release/kinatric_sdk.lib').read_bytes())
        for p in (SOURCE/'thirdparty/licenses').iterdir():
            if p.is_file():put(stage,'thirdparty/licenses/'+p.name,p.read_bytes())
        for name in ['CMakeLists.txt','kinatricConfig.cmake']:
            target='cmake/'+name if name.endswith('.cmake')else name
            put(stage,target,release_bytes(SOURCE/'packaging'/name))
        put(stage,'cmake/KinatricRuntime.cmake',release_bytes(SOURCE/'cmake/KinatricRuntime.cmake'))
        put(stage,'README.md',(SOURCE/'packaging/README.md').read_bytes())
        for name in ['LICENSE', 'LICENSING.md', 'THIRD_PARTY_NOTICES.md', 'LICENSES/GPL-3.0-or-later.txt']:
            put(stage,name,(SOURCE/name).read_bytes())
        for p in stage.rglob('*'):
            if not p.is_file():continue
            content=release_bytes(p)
            if content is not None and content!=p.read_bytes():
                raise RuntimeError('comment stripping changed a staged file: '+str(p.relative_to(stage)))
        # Build against the staged SDK to verify its headers and transitive link dependencies.
        with tempfile.TemporaryDirectory(prefix='kinatric-consumer-check-') as check_build:
            run([args.cmake,'-S',stage,'-B',check_build,'-G','Visual Studio 16 2019','-A','x64'])
            run([args.cmake,'--build',check_build,'--config','Release','--parallel','2'])
        update_release(stage, version)
    print(f'Published Kinatric SDK {version} for D2 and D2W to {RELEASE_DIR}')
if __name__=='__main__':main()
