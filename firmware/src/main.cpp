// ============================================================
// FILE: /firmware/src/main.cpp
// ============================================================
#include <Arduino.h>
#include "config.h"
#include "message_store.h"
#include "chat_server.h"
#include "espnow_mesh.h"

// Global instances
MessageStore store;
ChatServer chatServer(store);
MeshLayer mesh;

void setup() {
    // 1. Hardware Init
    Serial.begin(115200);
    delay(1000);
    
    Serial.println("\n\n========================================");
    Serial.println("📡 OFFLINE CHAT SYSTEM v1.0.0");
    Serial.printf("Chip ID: %08X\n", (uint32_t)ESP.getChipId());
    Serial.printf("Flash Size: %u KB\n", ESP.getFlashChipSize() / 1024);
    Serial.printf("Free Heap: %u bytes\n", ESP.getFreeHeap());
    Serial.println("========================================\n");

    // 2. Component Init
    store.clear();
    mesh.begin(store);
    chatServer.begin();

    Serial.println("\nSystem Ready!");
    Serial.printf("SSID: %s\n", AP_SSID);
    Serial.printf("IP:   %s\n", AP_IP);
}

void loop() {
    // Handle HTTP server tasks & monitoring
    chatServer.loop();
    
    // Handle Mesh sync
    mesh.loop();

    // Critical for ESP8266 WDT
    yield();
}
