# Data Flow — Offline Chat System

## 1. Message Lifecycle (Single Node)

The following sequence describes how a message is processed when a user sends it via the browser:

1.  **User Input**: User types a message in the browser. The frontend validates length and content (not empty).
2.  **Request**: JS sends an asynchronous `POST /api/msg` request with a JSON payload.
3.  **Reception**: The ESP microcontroller receives the request on the `ESPAsyncWebServer` handler thread.
4.  **Parsing**: `api_handlers` parse the JSON using `ArduinoJson`, performing server-side validation.
5.  **Storage**: `api_handlers` call `MessageStore::add()`. The message is written to the static circular buffer, and a unique 32-bit ID is assigned.
6.  **Response**: `api_handlers` return a `201 Created` JSON response to the client.
7.  **Client Update**: The browser shows an optimistic UI bubble, then confirms the "sent" status upon receiving the 201 response.
8.  **Polling**: Other connected clients poll `GET /api/msgs?since=<lastId>` every 2 seconds.
9.  **Delta Delivery**: The ESP returns only the new messages (delta) based on the `sinceId`.
10. **Rendering**: The browser appends new bubbles and auto-scrolls if the user is at the bottom.

## 2. Multi-Node Extension

When mesh mode is active (ESP32):

5a. **Broadcast**: `MessageStore::add()` triggers `MeshLayer::broadcast()`.
5b. **Serialization**: `MeshLayer` serializes the message into a `MeshMessage` struct and sends it via `ESP-NOW` (Mac-layer broadcast).
5c. **Peer Reception**: Peer nodes receive the message via the `onReceive` callback.
5d. **Deduplication**: Each peer checks its local deduplication buffer. If the `msgId` is new, it inserts the message into its local `MessageStore`.
5e. **Mesh Dissemination**: Peer clients receive the message on their next 2-second poll cycle.

## 3. Storage Hierarchy
- **L1 (SRAM)**: Active circular buffer (100 messages). Fast, volatile.
- **L2 (Flash)**: LittleFS (optional persistence). Slower, non-volatile.
- **L3 (Gateway)**: Remote MQTT/SQL (Future). Persistent, external.
