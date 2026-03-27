// ============================================================
// FILE: /firmware/src/chat_server.h
// ============================================================
#ifndef CHAT_SERVER_H
#define CHAT_SERVER_H

#include <ESPAsyncWebServer.h>
#include "message_store.h"

class ChatServer {
public:
    ChatServer(MessageStore& store);
    
    void begin();
    void loop();

private:
    AsyncWebServer _server;
    MessageStore& _store;
    unsigned long _lastHeapLog;

    void setupWiFi();
    void setupRoutes();
    void setupStaticFiles();
};

#endif // CHAT_SERVER_H
