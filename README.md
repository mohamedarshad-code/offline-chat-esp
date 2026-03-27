# Offline Chat System (ESP8266/ESP32)

📡 **A production-grade, offline-first chat system for ESP8266 and ESP32 microcontrollers.**

This project allows you to deploy a local chat network without any internet connection. It features a WhatsApp-inspired UI, an asynchronous HTTP server, and a scalable mesh architecture using ESP-NOW.

## 🚀 Key Features
- **WhatsApp UI**: A familiar, responsive dark-mode interface with separate CSS and JS.
- **Offline First**: All assets (HTML/CSS/JS/Fonts) are stored directly on the ESP flash memory (LittleFS).
- **Scalable Mesh**: Supports 1,000+ users via multi-node clustering (ESP32).
- **Production Grade**: Static memory allocation, non-blocking async handlers, and robust input validation.
- **Premium Typography**: High-quality system font stack optimized for offline readability.

## 📂 Project Structure
- `/firmware`: PlatformIO source code and LittleFS data.
- `/system-design`: Architecture diagrams and data flow docs.
- `/docs`: Setup, Hardware, and API guides.
- `/web`: Standalone frontend for development.

## 🛠️ Quick Start
1. **Hardware**: Get an ESP8266 (NodeMCU) or ESP32.
2. **Setup**: Follow the [Setup Guide](docs/setup_guide.md).
3. **Hardware Assembly**: See the [Hardware Integration Guide](docs/hardware_guide.md).
4. **Flash**: Use PlatformIO to upload the filesystem and then the firmware.

## 📖 Documentation
- [Architecture Overview](system-design/architecture_overview.md)
- [Scalability Plan](system-design/scalability_plan.md)
- [API Reference](docs/api_reference.md)

---
*Built for resilient communication in disconnected environments.*
