# Security Notes — Offline Chat System

## 1. Threat Model & Scope
The system is designed for **local, offline use**. In-scope threats include malicious local actors, script injection, and denial of service via packet storms. Out-of-scope: Internet-based attacks, nation-state actors.

## 2. Mitigations

### Input Validation
- **Server-side**: All API endpoints enforce strict length checks (128 bytes for body, 20 bytes for username).
- **Sanitization**: Whitespace is trimmed; empty or non-printable payloads are rejected with `400 Bad Request`.

### XSS Prevention
- **Frontend Enforcement**: User-generated content is injected using `.textContent` only. 
- **No `innerHTML`**: Use of `innerHTML` for message bubbles is strictly prohibited to prevent `<script>` execution.

### Rate Limiting
- **Per-IP Tracking**: The firmware tracks the timestamp of the last message sent by each client IP.
- **Threshold**: Minimum 500ms between messages. Violation returns `429 Too Many Requests`.

### Denial of Service (DoS)
- **Memory Safety**: Use of a fixed-size static circular buffer ensures that memory cannot be exhausted by a flood of messages. Oldest messages are overwritten automatically.
- **Payload Limits**: Bodies > 512 bytes are rejected before parsing to prevent buffer overflow or memory exhaustion.

### Network Security
- **AP Security**: Mandatory WPA2 password on the Access Point. 
- **Mesh Encryption**: ESP-NOW uses a Primary Master Key (PMK) and Local Master Key (LMK) to encrypt peer-to-peer traffic.

## 3. Limitations
- **No TLS on ESP8266**: Hardware constraints prevent robust HTTPS. The system relies on physical Wi-Fi proximity for basic security.
- **Username Spoofing**: The prototype does not include a centralized authentication server. Trust is based on local peer identification.
