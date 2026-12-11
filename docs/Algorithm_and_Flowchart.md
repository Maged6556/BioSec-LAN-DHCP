# Algorithm and Flowchart

## Packet processing algorithm

1. Initialize the synthetic LAN pool (`192.168.10.100–109`) and register the gateway, DHCP server, and trusted sample clients as self-cells.
2. Accept a user action or scenario instruction and construct a DHCP packet DTO containing message type, frame source MAC, DHCP payload client MAC, transaction ID, and simulator timestamp.
3. Compare Ethernet frame MAC and DHCP client identifier. Reject and alert when either is empty or they differ.
4. For DISCOVER, REQUEST, and RELEASE, update the source's sliding time window. Throttle an untrusted source when it exceeds the configured request count.
5. Add `(source MAC, transaction ID, message type)` to antigen memory. Reject a repeated tuple as a replay.
6. Calculate an anomaly score from spoof, throttling, replay, and unknown-client indicators. Preserve the gateway registry entry even when a packet claims its identity with a mismatched payload MAC.
7. If accepted, observe eligible request traffic in the adaptive profile and apply the DHCP action:
   - DISCOVER: reserve an available pool address and report OFFER, or report NAK when exhausted.
   - REQUEST: ACK the matching active lease or allocate a free address; report NAK if none is free.
   - RELEASE: mark the source's active lease returned to the pool.
   - OFFER, ACK, and NAK: record the observed control message.
8. Append the decision to the event stream and publish an engine snapshot to the GUI observer.
9. For a scenario run, reset to the initial state, execute the prescribed synthetic events, and record pass/fail from the resulting state.

## Flowchart

```mermaid
flowchart TD
    A[Create synthetic DHCP packet] --> B{Frame MAC matches payload MAC?}
    B -- No --> X[Reject and raise spoof alert]
    B -- Yes --> C{Request type needs rate check?}
    C -- Yes --> D[Update client sliding window]
    D --> E{Untrusted client over threshold?}
    E -- Yes --> Y[Throttle and raise starvation alert]
    E -- No --> F{Transaction antigen already seen?}
    C -- No --> F
    F -- Yes --> Z[Reject replay]
    F -- No --> G[Update adaptive profile]
    G --> H{DHCP message}
    H -- DISCOVER --> I[Offer free address or NAK]
    H -- REQUEST --> J[ACK valid lease or allocate; else NAK]
    H -- RELEASE --> K[Return active lease]
    H -- OFFER / ACK / NAK --> L[Record observed message]
    I --> M[Publish snapshot and event]
    J --> M
    K --> M
    L --> M
    X --> M
    Y --> M
    Z --> M
```

## Core modules

- `ImmuneMemory`: trusted device cells, gateway heartbeat timestamps, and custom-hashed replay antigen tuples.
- `CytokineDefense`: frame/payload identity comparison and per-MAC sliding-window throttling.
- `AdaptiveLearner`: exponentially smoothed request-rate estimate. If its learned rate exceeds 5 requests per second, the learner lowers the sliding-window threshold for that client from 8 requests to 4.
- `PhagocytosisEngine`: bounded anomaly score and quarantine threshold.
- `BioSecDhcpEngine`: deterministic clock, pool and lease state, event log, and scenario orchestration.
