import re

ver = re.search(r'fw_version:\s*"([^"]+)"', open("TrainingClock-OperatingSystem.yaml").read()).group(1)
html = open("index.html", "rb").read()
handler = open("custom_handler.inc").read()

with open("custom_ui.h", "w") as f:
    f.write('#pragma once\n#include <pgmspace.h>\n#include <ESPAsyncWebServer.h>\n#include "esphome.h"\n')
    f.write(f'#define FW_VERSION "{ver}"\n')
    f.write("const uint8_t CUSTOM_UI[] PROGMEM = {" + ",".join(str(b) for b in html) + "};\n")
    f.write(handler)
