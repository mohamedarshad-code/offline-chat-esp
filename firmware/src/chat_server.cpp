// ============================================================
// FILE: /firmware/src/chat_server.cpp
// ============================================================
#include "chat_server.h"
#include "api_handlers.h"
#include <WiFi.h>
#include <LittleFS.h>

#ifdef ESP8266
#include <ESP8266WiFi.h>
#else
#include <WiFi.h>
#endif

ChatServer::ChatServer(MessageStore& store) 
    : _server(HTTP_PORT), _store(store), _lastHeapLog(0) {}

void ChatServer::begin() {
    Serial.println("Starting Offline Chat Server...");

    // 1. LittleFS
    if (!LittleFS.begin()) {
        Serial.println("ERROR: LittleFS mount failed!");
    } else {
        Serial.println("LittleFS mounted: OK");
    }

    // 2. Wi-Fi AP
    setupWiFi();

    // 3. Routes
    setupRoutes();

    // 4. Start Server
    _server.begin();
    Serial.printf("HTTP server started on port %d\n", HTTP_PORT);
}

void ChatServer::loop() {
    // Periodic heap monitoring
    if (millis() - _lastHeapLog > 30000) {
        Serial.printf("Free Heap: %u bytes\n", ESP.getFreeHeap());
        _lastHeapLog = millis();
    }
}

void ChatServer::setupWiFi() {
    WiFi.mode(WIFI_AP);
    IPAddress ip(192, 168, 4, 1);
    IPAddress subnet(255, 255, 255, 0);
    WiFi.softAPConfig(ip, ip, subnet);
    
    bool ok = WiFi.softAP(AP_SSID, AP_PASSWORD, AP_CHANNEL, 0, AP_MAX_CLIENTS);
    if (ok) {
        Serial.printf("AP Started: %s\n", AP_SSID);
        Serial.printf("AP IP Address: %s\n", WiFi.softAPIP().toString().c_str());
    } else {
        Serial.println("ERROR: AP Start failed!");
    }
}

void ChatServer::setupRoutes() {
    // Serve static files from LittleFS
    _server.serveStatic("/", LittleFS, "/").setDefaultFile("index.html");

    // API Handlers (defined in api_handlers.cpp)
    _server.on("/api/msg", HTTP_POST, [this](AsyncWebServerRequest *request) {
    }, NULL, [this](AsyncWebServerRequest *request, uint8_t *data, size_t len, size_t index, size_t total) {
        handlePostMsg(request, data, len, index, total, _store);
    });

    _server.on("/api/msgs", HTTP_GET, [this](AsyncWebServerRequest *request) {
        handleGetMsgs(request, _store);
    });

    _server.on("/api/status", HTTP_GET, [this](AsyncWebServerRequest *request) {
        handleGetStatus(request, _store);
    });

    _server.on("/api/users", HTTP_GET, [this](AsyncWebServerRequest *request) {
        handleGetUsers(request, _store);
    });

    // CORS for development
    DefaultHeaders::Instance().addHeader("Access-Control-Allow-Origin", "*");
    
    // Global 404
    _server.onNotFound([](AsyncWebServerRequest *request) {
        request->send(404, "application/json", "{\"ok\":false,\"error\":\"not found\"}");
    });
}
