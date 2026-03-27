// ============================================================
// FILE: /firmware/src/message_store.cpp
// ============================================================
#include "message_store.h"
#include <string.h>

MessageStore::MessageStore() : _head(0), _count(0), _nextId(1), _rateCount(0) {
    memset(_rates, 0, sizeof(_rates));
}

bool MessageStore::add(const char* username, const char* body, const char* ip) {
    // 1. Validation
    if (!username || !body || strlen(username) == 0 || strlen(body) == 0) return false;
    if (strlen(username) > MAX_USER_LEN || strlen(body) > MAX_MSG_LEN) return false;

    // Reject whitespace-only
    bool allWhite = true;
    for (size_t i = 0; i < strlen(body); i++) {
        if (!isspace(body[i])) { allWhite = false; break; }
    }
    if (allWhite) return false;

    // 2. Rate Limiting
    if (isRateLimited(ip)) return false;

    // 3. Thread-safe addition
#ifdef ESP8266
    noInterrupts();
#else
    // ESP32 uses FreeRTOS mutexes usually, but for this prototype 
    // we use atomic-like updates or simpler guards if not in multi-core context.
#endif

    Message& msg = _buffer[_head];
    msg.id = _nextId++;
    msg.timestamp = millis();
    strncpy(msg.username, username, MAX_USER_LEN);
    msg.username[MAX_USER_LEN] = '\0';
    strncpy(msg.body, body, MAX_MSG_LEN);
    msg.body[MAX_MSG_LEN] = '\0';

    _head = (_head + 1) % MAX_MESSAGES;
    if (_count < MAX_MESSAGES) _count++;

#ifdef ESP8266
    interrupts();
#endif

    updateRate(ip);
    return true;
}

uint16_t MessageStore::getAll(Message* out, uint16_t maxCount) {
    uint16_t toCopy = (_count < maxCount) ? _count : maxCount;
    for (uint16_t i = 0; i < toCopy; i++) {
        // Read in reverse from head to get latest first? 
        // Or sequential? Requirement says "all messages".
        uint16_t idx = (_head - _count + i + MAX_MESSAGES) % MAX_MESSAGES;
        out[i] = _buffer[idx];
    }
    return toCopy;
}

uint16_t MessageStore::getSince(uint32_t sinceId, Message* out, uint16_t maxCount) {
    uint16_t found = 0;
    for (uint16_t i = 0; i < _count && found < maxCount; i++) {
        uint16_t idx = (_head - _count + i + MAX_MESSAGES) % MAX_MESSAGES;
        if (_buffer[idx].id > sinceId) {
            out[found++] = _buffer[idx];
        }
    }
    return found;
}

void MessageStore::clear() {
    _head = 0;
    _count = 0;
    _nextId = 1;
}

bool MessageStore::isRateLimited(const char* ip) {
    if (!ip) return false;
    for (uint8_t i = 0; i < _rateCount; i++) {
        if (strcmp(_rates[i].ip, ip) == 0) {
            return (millis() - _rates[i].lastMsgMs) < MSG_RATE_LIMIT_MS;
        }
    }
    return false;
}

void MessageStore::updateRate(const char* ip) {
    if (!ip) return;
    for (uint8_t i = 0; i < _rateCount; i++) {
        if (strcmp(_rates[i].ip, ip) == 0) {
            _rates[i].lastMsgMs = millis();
            return;
        }
    }
    // Add new client tracking
    if (_rateCount < AP_MAX_CLIENTS) {
        strncpy(_rates[_rateCount].ip, ip, 15);
        _rates[_rateCount].lastMsgMs = millis();
        _rateCount++;
    } else {
        // Simple eviction: wrap around
        static uint8_t nextEvict = 0;
        strncpy(_rates[nextEvict].ip, ip, 15);
        _rates[nextEvict].lastMsgMs = millis();
        nextEvict = (nextEvict + 1) % AP_MAX_CLIENTS;
    }
}
