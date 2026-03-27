// ============================================================
// FILE: /firmware/src/api_handlers.h
// ============================================================
#ifndef API_HANDLERS_H
#define API_HANDLERS_H

#include <ESPAsyncWebServer.h>
#include "message_store.h"

// POST /api/msg
void handlePostMsg(AsyncWebServerRequest *request, uint8_t *data, size_t len, size_t index, size_t total, MessageStore& store);

// GET /api/msgs
void handleGetMsgs(AsyncWebServerRequest *request, MessageStore& store);

// GET /api/status
void handleGetStatus(AsyncWebServerRequest *request, MessageStore& store);

// GET /api/users
void handleGetUsers(AsyncWebServerRequest *request, MessageStore& store);

#endif // API_HANDLERS_H
