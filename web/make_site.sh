#!/bin/sh
# Puts the page in web/site, ready to publish. Needs clang and lld.
set -e
cd "$(dirname "$0")"
mkdir -p site
cp index.html site/
./build.sh site/pet.wasm
