# Hardware Integration Guide — Offline Chat System

## 1. Bill of Materials (BOM)

| Part | Recommended Model | Purpose |
|------|-------------------|---------|
| **Microcontroller** | ESP8266 (NodeMCU v3 / Wemos D1 Mini) or ESP32 | Main system brain and Wi-Fi AP. |
| **Power Supply** | 5V 1A/2A USB Wall Charger | Ensures stable peak performance during high client load. |
| **Enclosure** | 3D Printed Box or Small Plastic Case | Protects circuitry from environment. |
| **External Antenna** | 2.4GHz SMA Antenna (Optional) | Required for enhanced range (ESP-07 or ESP32-WROOM-U). |

---

## 2. Wiring Diagram & Pinouts

For the standard prototype, connectivity is minimal as the core functionality is wireless. However, adding status LEDs provides better local feedback.

### 2.1 ESP8266 (NodeMCU) Wiring

```
[ ESP8266 ]
Vin  ─────────────────►  [ 5V Power Source (+) ]
GND  ─────────────────►  [ 5V Power Source (-) ]

(Optional Status LEDs)
D1 (GPIO5) ──► [Resistor 220Ω] ──► [Green LED] ──► GND (System Online)
D2 (GPIO4) ──► [Resistor 220Ω] ──► [Red LED]   ──► GND (System Error)
```

### 2.2 ESP32 (DevKit v1) Wiring

```
[ ESP32 ]
3V3  ───────── (DO NOT CONNECT TO 5V)
G4 (GPIO4) ──► [Resistor 220Ω] ──► [Green LED] ──► GND
G2 (GPIO2) ──► Internal Blue LED (Flashes on Data Sync)
```

---

## 3. Hardware-Software Connection

The firmware communicates with the hardware via the following mapping:

1.  **Wi-Fi Access Point (AP)**: Managed by the ESP Radio hardware. Software-configurable via `config.h`. No physical wiring needed.
2.  **Flash Memory (LittleFS)**: On-board SPI Flash (usually 4MB). Software writes the `index.html`, `style.css`, and `script.js` here during the `Upload Filesystem` step in PlatformIO.
3.  **Serial Debugging**: Connect the ESP to your computer via USB. The `main.cpp` communicates at **115200 baud**. 
    - **TX Pin**: Transmits logs to computer.
    - **RX Pin**: Receives OTA commands (if enabled).

## 4. Range Optimization

To maximize the "Offline Chat Zone" coverage:
- **Placement**: Mount the device at a height of 1.5–2 meters (5–6 feet).
- **Physical Barriers**: Keep away from concrete walls and large metal objects.
- **Orientation**: Ensure the PCB antenna is pointed away from the power source and walls for maximum 360-degree propagation.

## 5. Deployment for Clustered Nodes (Mesh)
When building a multi-node system:
- Each node should share the same **ESP-NOW Channel** (defined in `config.h`).
- Power each node independently.
- For maximum range, arrange nodes in a triangular grid with ~20 meters between them indoors, or ~100 meters outdoors.
