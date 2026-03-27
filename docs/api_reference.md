# API Reference — Offline Chat System

## Base URL: `http://192.168.4.1`

All endpoints return JSON and expect `Content-Type: application/json` for POST requests.

---

### 1. `GET /api/msgs`
Retrieves messages from the circular buffer.

- **Query Params**: 
  - `since` (optional): Returns messages with ID > `since`.
- **Response 200**:
```json
{
  "ok": true,
  "messages": [
    {"id": 1, "ts": 12345, "user": "Alice", "body": "Hello!"}
  ],
  "count": 1,
  "nodeId": "AA:BB:CC:DD:EE:FF"
}
```

---

### 2. `POST /api/msg`
Submits a new message to the chat.

- **Request Body**:
```json
{
  "username": "Alice",
  "body": "Hi there!"
}
```
- **Response 201**: `{"ok": true, "id": 2}`
- **Response 429**: `{"ok": false, "error": "rate limited"}`
- **Response 400**: `{"ok": false, "error": "validation failure"}`

---

### 3. `GET /api/status`
Returns node health and statistics.

- **Response 200**:
```json
{
  "ok": true,
  "nodeId": "AA:BB:CC:DD:EE:FF",
  "freeHeap": 45000,
  "msgCount": 10,
  "uptime": 3600,
  "clients": 2,
  "version": "1.0.0"
}
```

---

### 4. `GET /api/users`
Returns a list of users active in the last 30 seconds.

- **Response 200**: `{"ok": true, "users": ["Alice", "Bob"], "count": 2}`

---

## Example cURL
```bash
# Send a message
curl -X POST -H "Content-Type: application/json" -d '{"username":"dev","body":"test"}' http://192.168.4.1/api/msg

# Get new messages
curl http://192.168.4.1/api/msgs?since=5
```
