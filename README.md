RBotFirmware
============

Firmware for an ESP32 or Particle device to control robots of various geometries
More information here http://robdobson.com/2017/02/a-line-in-the-sand/

## Build the sand table firmware in VS Code

1. Open the [PlatformIO](./PlatformIO) folder itself in VS Code (from the repository
   root, run `code .\PlatformIO`).
2. Install the recommended **PlatformIO IDE** extension (`platformio.platformio-ide`)
   and let it finish initializing. Visual Studio is not required.
3. In PlatformIO's Project Tasks, select **featheresp32 > General > Build**.
   This targets the Adafruit ESP32 Feather and does not connect to or flash the board.

Alternatively, run this from the repository root with PlatformIO Core on your PATH:

```powershell
pio run --project-dir .\PlatformIO --environment featheresp32
```

The firmware image is written to `PlatformIO\.pio\build\featheresp32\firmware.bin`.
The [project configuration](./PlatformIO/platformio.ini) pins the legacy ESP32
toolchain and library versions so that a new checkout does not rely on an old
local cache. The build checks that the image fits the custom OTA partition.

Before uploading, confirm the controller and pin mapping, and save any existing
board configuration. Leave the motor drivers unpowered or disabled for the first
boot check: the firmware can queue commands from the saved startup configuration.
Use the PlatformIO serial monitor at `115200` to check startup before testing
homing or motion.
