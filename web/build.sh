#!/bin/sh
# Builds web/pet.wasm from the pet's code. Needs clang and lld.
cd "$(dirname "$0")" || exit 1
${CLANG:-clang} --target=wasm32 -std=c++20 -O2 -flto -Wall -Wextra -ffreestanding -fno-builtin -nostdlibinc -nostdlib \
  -fno-exceptions -fno-rtti -fno-threadsafe-statics -I std -Wl,--no-entry -Wl,--strip-all -Wl,--lto-O2 pet.cpp -o "${1:-pet.wasm}"
