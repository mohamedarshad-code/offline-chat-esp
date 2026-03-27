// ============================================================
// FILE: /firmware/src/message_store.h
// ============================================================
#ifndef MESSAGE_STORE_H
#define MESSAGE_STORE_H

#include <Arduino.h>
#include "config.h"

struct Message {
    uint32_t id;
    unsigned long timestamp;
    char username[MAX_USER_LEN + 1];
    char body[MAX_MSG_LEN + 1];
};

class MessageStore {
public:
    MessageStore();
    
    bool add(const char* username, const char* body, const char* ip);
    uint16_t getAll(Message* out, uint16_t maxCount);
    uint16_t getSince(uint32_t sinceId, Message* out, uint16_t maxCount);
    uint16_t count() const { return _count; }
    void clear();
    uint32_t getNextId() const { return _nextId; }

private:
    Message _buffer[MAX_MESSAGES];
    uint16_t _head;
    uint16_t _count;
    uint32_t _nextId;

    // Rate limiting
    struct ClientRate {
        char ip[16];
        unsigned long lastMsgMs;
    };
    ClientRate _rates[AP_MAX_CLIENTS];
    uint8_t _rateCount;

    bool isRateLimited(const char* ip);
    void updateRate(const char* ip);
};

#endif // MESSAGE_STORE_H
