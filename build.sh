#!/bin/bash
set -e
VER=$(python3 -c 'import re; print(re.search(r"fw_version:\s*\"([^\"]+)\"", open("TrainingClock-OperatingSystem.yaml").read()).group(1))')
python3 make_ui.py
esphome compile TrainingClock-OperatingSystem.yaml
cp .esphome/build/smalltv-wake-clock/.pioenvs/smalltv-wake-clock/firmware.bin "./SmallTV-Clock-firmware-2-OS_${VER}.bin"
cp .esphome/build/smalltv-wake-clock/.pioenvs/smalltv-wake-clock/firmware.bin ./latestrelease/firmware.bin

cat << EOF > ./latestrelease/manifest.json
{
  "name": "SmallTV Wake Clock",
  "version": "${VER}",
  "builds": [
    {
      "chipFamily": "ESP8266",
      "parts": [
        { "path": "https://raw.githubusercontent.com/tonylloyd/SmallTV-TrainingClock/main/latestrelease/firmware.bin", "offset": 0 }
      ]
    }
  ]
}
EOF
echo "Built version ${VER} and updated manifest.json!"

git add -A && git commit -m "${VER} Release firmware update" && git push
