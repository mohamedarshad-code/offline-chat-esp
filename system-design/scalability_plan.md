# Scalability Plan — Offline Chat System

## 1. Scaling Mathematics

To scale the system to 1,000+ concurrent users, we utilize a multi-node clustering strategy.

### Capacity Calculations
- **ESP8266 Limit**: ~10 concurrent Wi-Fi clients (hardware AP limit).
- **ESP32 Limit**: ~15–20 concurrent Wi-Fi clients (higher RAM/better stack).

**Targets for 1,000 Users:**
- **ESP8266 Nodes**: `ceil(1000 / 10) = 100 nodes`.
- **ESP32 Nodes**: `ceil(1000 / 15) = 67 nodes`.

## 2. Network Topology

### Flat Mesh (1–50 Nodes)
- All nodes communicate directly via ESP-NOW broadcast.
- Suitable for areas ~200m–500m in diameter.
- **Latency**: < 100ms propagation across the mesh.

### Clustered Mesh (50–200 Nodes)
- Nodes are grouped into clusters of 10.
- Each cluster has a "Cluster Head" (ESP32-S3).
- Cluster heads bridge traffic between clusters via high-power directional antennas or wired backhaul.

```
[Cluster A] <───> [Gateway/Master] <───> [Cluster B]
    │                   │                   │
[Node A1..10]      [Node G1]           [Node B1..10]
```

## 3. Upgrade Path

1.  **Phase 1 (Prototype)**: Single ESP8266 Node. (0-10 users).
2.  **Phase 2 (Small Group)**: 3x ESP32 Nodes in Flat Mesh. (0-45 users).
3.  **Phase 3 (Enterprise)**: 100x Clustered Nodes + Raspberry Pi Gateway.
    - Raspberry Pi acts as a central MQTT broker and SQLite message archiver.
    - Provides long-term persistence and web hooks for external monitoring.

## 4. Propagation Latency
- **Same-node delivery**: < 10ms (Local poll).
- **Adjacent node (1-hop)**: ~20ms.
- **Multi-hop (Mesh)**: ~50ms per hop. 
- **Target**: Mesh diameter propagation < 300ms.
