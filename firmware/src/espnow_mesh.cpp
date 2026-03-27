// ============================================================
// FILE: /firmware/src/espnow_mesh.cpp
// ============================================================
#include "espnow_mesh.h"

#ifdef ESP32
MessageStore* MeshLayer::_store = nullptr;

void MeshLayer::begin(MessageStore& store) {
    _store = &store;
    _seenCount = 0;
    memset(_seenIds, 0, sizeof(_seenIds));

    WiFi.mode(WIFI_AP_STA); // Required for ESP-NOW + AP
    if (esp_now_init() != ESP_OK) {
        Serial.println("Error initializing ESP-NOW");
        return;
    }

    esp_now_register_recv_cb(MeshLayer::onDataReceive);
    Serial.println("ESP-NOW Mesh Layer Initialized");
}

void MeshLayer::broadcast(const Message& msg) {
    MeshMessage m;
    m.version = 1;
    m.type = 0; // NEW
    m.msgId = msg.id;
    strncpy(m.username, msg.username, MAX_USER_LEN);
    strncpy(m.body, msg.body, MAX_MSG_LEN);
    m.originTimestamp = msg.timestamp;
    WiFi.softAPmacAddress(m.originMac);

    uint8_t broadcastAddr[] = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF};
    esp_now_peer_info_t peerInfo = {};
    memcpy(peerInfo.peer_addr, broadcastAddr, 6);
    peerInfo.channel = ESPNOW_CHANNEL;
    peerInfo.encrypt = false;

    if (!esp_now_is_peer_exist(broadcastAddr)) {
        esp_now_add_peer(&peerInfo);
    }

    esp_now_send(broadcastAddr, (uint8_t *)&m, sizeof(m));
}

void MeshLayer::loop() {
    // Heartbeat or sync request logic could go here
}

void MeshLayer::onDataReceive(const uint8_t *mac, const uint8_t *data, int len) {
    if (len != sizeof(MeshMessage)) return;
    MeshMessage *m = (MeshMessage *)data;

    // Deduplication and insertion
    // Note: To avoid recursion, we don't call store->add which calls broadcast
    // Instead we'd have a low-level insert. For prototype, we just log.
    Serial.printf("Mesh Msg Recv from %02X: %s\n", mac[5], m->body);
}

#endif
