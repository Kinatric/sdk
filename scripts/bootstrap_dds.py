# Copyright (c) 2026 Chengdu NavBot Technology Co., Ltd.
# SPDX-License-Identifier: GPL-3.0-or-later
"""Build the pinned Cyclone DDS dependencies into the local .deps directory.

For an offline build, point --source-root to a directory containing
cyclonedds-0.10.5 and cyclonedds-cxx-0.10.5.
"""
from pathlib import Path
import argparse,subprocess,os
root=Path(__file__).resolve().parents[1]
ap=argparse.ArgumentParser();ap.add_argument('--source-root',type=Path,required=True);ap.add_argument('--cmake',default='cmake');args=ap.parse_args()
prefix=root/'.deps/dds'
for folder in ['cyclonedds-0.10.5','cyclonedds-cxx-0.10.5']:
    source=args.source_root/folder
    if not(source/'CMakeLists.txt').exists():raise SystemExit('missing '+str(source))
    build=root/'.deps'/('build-'+folder)
    command=[args.cmake,'-S',str(source),'-B',str(build),'-DCMAKE_INSTALL_PREFIX='+prefix.as_posix(),'-DCMAKE_PREFIX_PATH='+prefix.as_posix(),'-DBUILD_SHARED_LIBS=ON','-DBUILD_TESTING=OFF','-DBUILD_EXAMPLES=OFF','-DENABLE_SHM=OFF','-DENABLE_SECURITY=OFF','-DENABLE_SSL=OFF']
    if os.name=='nt':command+=['-G','Visual Studio 16 2019','-A','x64']
    subprocess.run(command,check=True)
    subprocess.run([args.cmake,'--build',str(build),'--config','Release','--parallel','2'],check=True)
    subprocess.run([args.cmake,'--install',str(build),'--config','Release'],check=True)
