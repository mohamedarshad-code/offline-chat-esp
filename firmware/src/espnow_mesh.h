// ============================================================
// FILE: /firmware/src/espnow_mesh.h
// ============================================================
#ifndef ESPNOW_MESH_H
#define ESPNOW_MESH_H

#include <Arduino.h>
#include "message_store.h"

#ifdef ESP32
#include <esp_now.h>
#include <WiFi.h>

struct MeshMessage {
    uint8_t version;
    uint8_t type; // 0=NEW, 1=SYNC_REQ, 2=SYNC_ACK, 3=HEARTBEAT
    uint32_t msgId;
    char username[MAX_USER_LEN + 1];
    char body[MAX_MSG_LEN + 1];
    unsigned long originTimestamp;
    uint8_t originMac[6];
};

class MeshLayer {
public:
    void begin(MessageStore& store);
    void addPeer(const uint8_t* mac);
    void broadcast(const Message& msg);
    void loop();

    static void onDataReceive(const uint8_t *mac, const uint8_t *data, int len);

private:
    static MessageStore* _store;
    uint32_t _seenIds[50];
    uint8_t _seenCount;

    bool isDuplicate(uint32_t id);
    void addSeen(uint32_t id);
};

#else
// Mock for ESP8266 prototype as per "JUST DO SINGLE NODE"
class MeshLayer {
public:
    void begin(MessageStore& store) {}
    void loop() {}
    void broadcast(const Message& msg) {}
};
#endif

#endif // ESPNOW_MESH_H
