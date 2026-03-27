## Documentation Links
- [Hardware Integration Guide](hardware_guide.md) - **Read this first** for wiring and parts selection.
- [API Reference](api_reference.md) - For developers.

## Hardware Requirements
- **Microcontroller**: ESP8266 (NodeMCU v3 / Wemos D1 Mini) or ESP32 (DevKit v1).
- **Power**: Micro-USB cable + 5V/1A power adapter (recommended for AP mode stability).
- **USB Cable**: Multi-strand data cable (avoid "charge only" cables).

## Software Requirements
- **IDE**: [VS Code](https://code.visualstudio.com/) with [PlatformIO extension](https://platformio.org/).
- **Drivers**: CP210x or CH340 drivers (depending on your board).
- **Python**: 3.x (required by PlatformIO).

## Flashing Instructions

### 1. Project Initialization
1.  Open VS Code and navigate to the `firmware/` directory.
2.  Open `src/config.h` and customize your `AP_SSID` and `AP_PASSWORD`.

### 2. Uploading Filesystem (Critical)
The chat UI must be stored in the device's flash memory via LittleFS.
1.  Connect your ESP board via USB.
2.  In the PlatformIO sidebar, go to `Projects` > `Default` (or your specific board).
3.  Click `Platform` > `Upload Filesystem Image` (or run `pio run -t uploadfs` in terminal).
4.  Wait for the "SUCCESS" message.

### 3. Uploading Firmware
1.  Build and upload the main firmware by clicking the `→` arrow in the PlatformIO status bar.
2.  Open the Serial Monitor (plug icon) and set the baud rate to **115200**.

## First Boot Checklist
1.  **Serial Monitor**: Should display `AP Started: OfflineChat` and `HTTP server started on port 80`.
2.  **Wi-Fi Search**: Search for Wi-Fi networks on your phone/laptop.
3.  **Connect**: Select "OfflineChat" and enter the password (default: `chat1234`).
4.  **Navigate**: Open a browser and go to `http://192.168.4.1`.

## Troubleshooting
| Issue | Potential Fix |
|-------|---------------|
| UI not loading | Ensure `Upload Filesystem Image` was successful. |
| AP not visible | Check USB power. Some laptop ports don't provide enough current for AP mode. |
| Cannot connect | Ensure the password is at least 8 characters if using WPA2. |
| Serial garbage | Match baud rate to 115200 in `platformio.ini`. |
