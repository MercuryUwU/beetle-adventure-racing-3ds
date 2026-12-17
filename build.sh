#!/usr/bin/env bash
# Builds Beetle Adventure Racing for the 3DS from YOUR OWN ROM.
#   ./build.sh /path/to/your/beetle-adventure-racing-usa.z64
# Needs: Linux (Ubuntu 24.04), devkitARM r66 with libctru/citro3d, makerom +
# bannertool on PATH, cmake, ninja, clang-18, python3-venv, binutils-mips-linux-gnu.
# The ROM must be the USA release (sha1 e5ab4d226c08d22f68a2edcc48870203e67454b8).
set -euo pipefail
ROM=$(realpath "${1:?usage: build.sh your-rom.z64}")
HERE=$(cd "$(dirname "$0")" && pwd)
W=${WORK:-$HERE/work}; mkdir -p "$W"; cd "$W"
echo "e5ab4d226c08d22f68a2edcc48870203e67454b8  $ROM" | sha1sum -c -
[ -d BeetleRecomp ] || git clone https://github.com/bryankruman/BeetleRecomp
cd BeetleRecomp && git checkout -q b2118ba && bash scripts/setup.sh
( cd lib/bar-decomp && cp "$ROM" baserom.us.z64 && python3 -m venv .venv && . .venv/bin/activate \
  && make dependencies && make extract && make -j4 && make recomp )
DECOMP_DIR=$PWD/lib/bar-decomp bash scripts/fetch-elf.sh
rm -f elf/BeetleRecomp.original-bound.toml
python3 scripts/generate-original-bindings.py resolve --elf elf/recomp.elf --policy config/original-functions.us.json \
  --policy-sha256 a785fc8a8552d22e6cd39403535b247af340b0d6287d60082d7483caefb10a11 \
  --base-config BeetleRecomp.toml --output-toml elf/BeetleRecomp.original-bound.toml
./N64Recomp elf/BeetleRecomp.original-bound.toml && bash scripts/fix-recompiled.sh
( cd lib/N64ModernRuntime && git -c user.name=b -c user.email=b@b am -q "$HERE"/patches/n64modernruntime/*.patch )
[ -d ../rt64-3ds ] || git clone --recursive https://github.com/oneup03/rt64-3ds ../rt64-3ds
( cd ../rt64-3ds && git checkout -q 7cfc856 && git submodule update --init --recursive && git apply "$HERE/patches/rt64-3ds.diff" )
( cd lib/N64ModernRuntime/N64Recomp && git -c user.name=b -c user.email=b@b am -q ../../../../rt64-3ds/nmr-patches/n64recomp/*.patch )
rm -rf lib/rt64-3ds && ln -s "$(realpath ../rt64-3ds)" lib/rt64-3ds
mkdir -p platform && cp -r "$HERE/platform/3ds" platform/
mkdir -p build3ds && cd build3ds
cmake ../platform/3ds -DCMAKE_TOOLCHAIN_FILE="$(realpath ../../rt64-3ds)/cmake/devkitARM-3ds.cmake" -G Ninja
ninja all BeetleRecomp3DS.cia
echo "Done: $PWD/BeetleRecomp3DS.cia and BeetleRecomp3DS.3dsx"
