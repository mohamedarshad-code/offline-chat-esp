// ============================================================
// FILE: /firmware/src/config.h
// ============================================================
#ifndef CONFIG_H
#define CONFIG_H

// Network
#define AP_SSID          "OfflineChat"
#define AP_PASSWORD      "chat1234"      // Min 8 chars for WPA2
#define AP_CHANNEL       6
#define AP_MAX_CLIENTS   10              // ESP8266 hardware limit
#define AP_IP            "192.168.4.1"

// Message constraints
#define MAX_MESSAGES     100             // Circular buffer capacity
#define MAX_MSG_LEN      128             // Max message body (bytes)
#define MAX_USER_LEN     20              // Max username length
#define MSG_RATE_LIMIT_MS 500            // Min ms between msgs per client

// Server
#define HTTP_PORT        80
#define POLL_INTERVAL_MS 2000            // Client polling interval hint

// Memory
#define JSON_BUFFER_SIZE 4096            // ArduinoJson buffer for response

// ESP-NOW (multi-node mode, ESP32 only)
#define ESPNOW_CHANNEL   1
#define ESPNOW_MAX_PEERS 20
#define SYNC_INTERVAL_MS 500

#endif // CONFIG_H
