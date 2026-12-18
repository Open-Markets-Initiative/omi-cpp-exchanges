# Investors Exchange Equities Basic Topology

## Layout

```
CMakeLists.txt         every target: the single binary and the tests
Dockerfile             the venue as one image
simulator.ini          runtime endpoints, read at process start (docker/ holds the container copy)
common/                everything the deployments share, generated once
  protocols/           the generated structs, messages and sessions of each protocol
  engine/ traders/     the matching engine and the venue's own traders
  run/                 the links: a queue, a ring in shared memory, a socket
process/               one binary, a thread per component - deterministic, the reference
```

`process/` has a ReadMe saying what it is and what it is not.

## Map

As `process/`, one binary with a thread per component. Orders enter at the top and market data leaves at the bottom. The gateways of a protocol are drawn 1 to n: as declared, the exchange runs 3 Fix.

```mermaid
flowchart TD
    participants(["participants<br/><small>order entry</small>"])
    subgraph gateways1["Fix gateways<br/><small>order entry</small>"]
        direction TB
        gateways1_1["Fix gateway 1"]
        gateways1_n["Fix gateway n"]
    end
    deepplus["deepplus<br/><small>feed</small>"]
    engine["engine<br/><small>matching</small>"]
    sequencer["sequencer<br/><small>sequencer</small>"]
    marketdata(["participants<br/><small>market data</small>"])
    participants <-->|OrderEntry Fix v3.12 Tcp| gateways1
    deepplus -->|DeepPlus IexTp v1.05 Udp| marketdata
    gateways1 -->|BasicFixGatewayInboundSequencer Ipc v2026 queue| sequencer
    sequencer -->|BasicInboundSequencerMatchingEngine Ipc v2026 queue| engine
    engine -->|BasicMatchingEngineFixGateway Ipc v2026 queue| gateways1
    engine -->|BasicMatchingEngineDeepPlusFeed Ipc v2026 queue| deepplus
```
