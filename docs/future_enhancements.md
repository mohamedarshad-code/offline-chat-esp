# Future Enhancements — Offline Chat System

## Roadmap Priorities

| Priority | Feature | Complexity | Notes |
|----------|---------|-----------|-------|
| **High** | User authentication (cookie token) | Medium | Requires session management. |
| **High** | Persistent JSON storage (Flash) | Low | Replay messages after power cycle. |
| **High** | Named chat channels | Medium | Segment messages by topic ID. |
| **Medium** | ESP-NOW Mesh Encryption | Low | Enable PMK/LMK in config. |
| **Medium** | MQTT Gateway Bridge | High | Allows external sync via RPi. |
| **Low** | End-to-End Encryption (E2EE) | Very High | Requires ESP32 hardware acceleration. |
| **Low** | WebSocket Real-time Push | Medium | Reduce polling latency for 1-on-1 chats. |
| **Low** | Over-The-Air (OTA) Updates | Medium | Remote firmware management. |

## Technical Implementation Notes

### Persistent Storage
Integrate `LittleFS` JSON serialization in `MessageStore::add()` to ensure messages survive a reboot. This requires careful write-cycle management to prevent NAND wear.

### WebSocket Integration
Swap the 2s polling mechanism for a persistent `AsyncWebSocket` connection. This will reduce latency to < 5ms for local delivery but increase memory consumption per client.

### E2EE (ChaCha20)
For ESP32 nodes, implement ChaCha20-Poly1305 encryption for mesh traffic to ensure privacy even if the AP password is leaked.
