#!/bin/sh
# Puts the whole page in web/site: the live pet, and the firmware for both screens. Needs clang, lld, esphome.
set -e
cd "$(dirname "$0")"
VERSION=${VERSION:-$(git rev-parse --short HEAD)}
mkdir -p site/firmware
cp index.html site/
./build.sh site/pet.wasm
for board in st7789 gc9a01; do
  esphome compile espet-$board.yaml
  cp "${ESPHOME_DATA_DIR:-.esphome}/build/espet/build/firmware.factory.bin" site/firmware/espet-$board.bin
  cat > site/firmware/espet-$board.json <<END
{
  "name": "ESPet",
  "version": "$VERSION",
  "home_assistant_domain": "esphome",
  "new_install_prompt_erase": true,
  "builds": [{"chipFamily": "ESP32-C3", "improv": true, "parts": [{"path": "espet-$board.bin", "offset": 0}]}]
}
END
done
