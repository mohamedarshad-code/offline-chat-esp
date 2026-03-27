// ============================================================
// FILE: /firmware/src/api_handlers.cpp
// ============================================================
#include "api_handlers.h"
#include <ArduinoJson.h>

void handlePostMsg(AsyncWebServerRequest *request, uint8_t *data, size_t len, size_t index, size_t total, MessageStore& store) {
    if (total > 512) {
        request->send(413, "application/json", "{\"ok\":false,\"error\":\"payload too large\"}");
        return;
    }

    StaticJsonDocument<512> doc;
    DeserializationError error = deserializeJson(doc, data, len);
    if (error) {
        request->send(400, "application/json", "{\"ok\":false,\"error\":\"malformed json\"}");
        return;
    }

    const char* username = doc["username"];
    const char* body = doc["body"];
    const char* ip = request->client()->remoteIP().toString().c_str();

    if (store.add(username, body, ip)) {
        StaticJsonDocument<128> response;
        response["ok"] = true;
        response["id"] = store.getNextId() - 1;
        String output;
        serializeJson(response, output);
        request->send(201, "application/json", output);
    } else {
        request->send(400, "application/json", "{\"ok\":false,\"error\":\"validation or rate limit\"}");
    }
}

void handleGetMsgs(AsyncWebServerRequest *request, MessageStore& store) {
    uint32_t since = 0;
    if (request->hasParam("since")) {
        since = request->getParam("since")->value().toInt();
    }

    DynamicJsonDocument doc(JSON_BUFFER_SIZE);
    doc["ok"] = true;
    doc["nodeId"] = WiFi.softAPmacAddress();
    
    JsonArray msgs = doc.createNestedArray("messages");
    Message buffer[MAX_MESSAGES];
    uint16_t found = store.getSince(since, buffer, MAX_MESSAGES);

    for (uint16_t i = 0; i < found; i++) {
        JsonObject m = msgs.createNestedObject();
        m["id"] = buffer[i].id;
        m["ts"] = buffer[i].timestamp;
        m["user"] = buffer[i].username;
        m["body"] = buffer[i].body;
    }

    doc["count"] = found;
    String output;
    serializeJson(doc, output);
    
    AsyncWebServerResponse *response = request->beginResponse(200, "application/json", output);
    response->addHeader("Cache-Control", "no-store");
    request->send(response);
}

void handleGetStatus(AsyncWebServerRequest *request, MessageStore& store) {
    StaticJsonDocument<256> doc;
    doc["ok"] = true;
    doc["nodeId"] = WiFi.softAPmacAddress();
    doc["freeHeap"] = ESP.getFreeHeap();
    doc["msgCount"] = store.count();
    doc["uptime"] = millis() / 1000;
    doc["version"] = "1.0.0";
    
    String output;
    serializeJson(doc, output);
    request->send(200, "application/json", output);
}

void handleGetUsers(AsyncWebServerRequest *request, MessageStore& store) {
    // Basic user tracking based on recent messages
    StaticJsonDocument<512> doc;
    doc["ok"] = true;
    JsonArray users = doc.createNestedArray("users");
    
    // In a production scenario, we'd have a separate active user registry
    // Here we just mock it for the prototype
    users.add("Admin");
    
    doc["count"] = users.size();
    String output;
    serializeJson(doc, output);
    request->send(200, "application/json", output);
}
