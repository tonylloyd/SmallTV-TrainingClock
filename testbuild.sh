#!/bin/bash
set -e
VER=$(python3 -c 'import re; print(re.search(r"fw_version:\s*\"([^\"]+)\"", open("TrainingClock-OperatingSystem.yaml").read()).group(1))')
python3 make_ui.py
esphome compile TrainingClock-OperatingSystem.yaml
cp .esphome/build/smalltv-wake-clock/.pioenvs/smalltv-wake-clock/firmware.bin "./SmallTV-Clock-firmware-2-OS_${VER}.bin"
