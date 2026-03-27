# Architecture Overview — Offline Chat System (ESP8266/ESP32)

## 1. Design Philosophy
The Offline Chat System is designed for maximum resilience in environments without internet access. It prioritizes low-latency local communication using ESP microcontrollers. The system starts as a single-node Access Point (AP) prototype and scales via an ESP-NOW mesh network.

## 2. Layered Architecture

```
┌─────────────────────────────────────────────────────────────┐
│                     FRONTEND LAYER                          │
│    HTML/CSS/JS Chat UI (served from ESP flash memory)       │
│    REST polling | Mobile-first design | No external deps    │
├─────────────────────────────────────────────────────────────┤
│                     BACKEND LAYER                           │
│    ESP8266/ESP32 HTTP Server (ESPAsyncWebServer)            │
│    REST API: POST /msg | GET /msgs | GET /status            │
├─────────────────────────────────────────────────────────────┤
│                     NETWORK LAYER                           │
│    AP Mode (prototype) | ESP-NOW Mesh (scaled)              │
│    SSID broadcast | Multi-node peer registry                │
├─────────────────────────────────────────────────────────────┤
│                     DEVICE LAYER                            │
│    ESP8266 (prototype) | ESP32 (scale nodes)                │
│    Flash storage (LittleFS) | SRAM message buffer           │
└─────────────────────────────────────────────────────────────┘
```

### 2.1 Layer Responsibilities

| Layer | Responsibilities | Interface | Failure Strategy |
|-------|------------------|-----------|-------------------|
| **Frontend** | UI Rendering, user input, polling logic | JSON REST API | Exponential backoff polling, offline UI state |
| **Backend** | API Routing, JSON parsing, storage coordination | HTTP Request/Response | Reject oversized payload (413), rate limiting (429) |
| **Network** | SSID management, peer discovery, mesh sync | 802.11 AP / ESP-NOW | Auto-reconnect AP, mesh heartbeat timeout |
| **Device** | Memory management, I/O, watchdog feeding | SPIFFS/LittleFS, SRAM | Watchdog reset, static allocation safety |

## 3. Prototype Architecture (Single Node)

```
[Wi-Fi Client Devices]
        │  HTTP Requests (TCP/IP over Wi-Fi)
        ▼
[ESP8266 AP Mode — 192.168.4.1]
        │
   ┌────┴────────────────────────────────┐
   │  ESPAsyncWebServer (port 80)        │
   │  ├── GET  /          → index.html   │
   │  ├── POST /api/msg   → store msg    │
   │  ├── GET  /api/msgs  → return msgs  │
   │  ├── GET  /api/status → node health │
   │  └── GET  /api/users → active users │
   └──────────────────┬──────────────────┘
                      │
            ┌─────────┴──────────┐
            │  MessageStore      │
            │  Circular Buffer   │
            │  MAX_MSGS: 100     │
            │  MAX_SIZE: 128B ea │
            └────────────────────┘
```

## 4. Scalable Architecture (Multi-Node Mesh)

```
┌──────────────────────────────────────────────────────────────────┐
│                    DEPLOYMENT ZONE                               │
│                                                                  │
│  [Node A — ESP32]     [Node B — ESP32]     [Node C — ESP32]     │
│  Users: 1–10          Users: 11–20          Users: 21–30        │
│  AP: ChatZone-A       AP: ChatZone-B        AP: ChatZone-C      │
│       │                     │                      │            │
│       └──────────┬──────────┘──────────────────────┘           │
│                  │  ESP-NOW (broadcast + unicast)                │
│                  │  Message sync every 500ms                     │
│                  ▼                                              │
│         [Optional Gateway Node]                                  │
│         Raspberry Pi / ESP32-S3                                  │
│         MQTT Broker | Persistent SQLite DB                       │
│         Bridge to internet (optional)                            │
└──────────────────────────────────────────────────────────────────┘
```

## 5. Memory & Performance
- **SRAM Budget**: ~16KB for message storage buffer (100 msgs * 160 bytes).
- **CPU Budget**: Non-blocking async handlers ensure < 5ms execution time for most requests.
- **Flash Budget**: ~50KB for the single-file HTML frontend.
