# Nse Futures and Options Basic Topology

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

As `process/`, one binary with a thread per component. Orders enter at the top and market data leaves at the bottom. The gateways of a protocol are drawn 1 to n: as declared, the exchange runs 3 Nnf.

```mermaid
flowchart TD
    participants(["participants<br/><small>order entry</small>"])
    subgraph gateways1["Nnf gateways<br/><small>order entry</small>"]
        direction TB
        gateways1_1["Nnf gateway 1"]
        gateways1_n["Nnf gateway n"]
    end
    mtbt["mtbt<br/><small>feed</small>"]
    engine["engine<br/><small>matching</small>"]
    sequencer["sequencer<br/><small>sequencer</small>"]
    marketdata(["participants<br/><small>market data</small>"])
    participants <-->|OrderEntry Nnf v9.50 Tcp| gateways1
    mtbt -->|Mtbt Tbt v7.1 Udp| marketdata
    gateways1 -->|NseIndia.NseFo.BasicMatchingEngine.Ipc.v2026.Basic queue| sequencer
    sequencer -->|NseIndia.NseFo.BasicMatchingEngine.Ipc.v2026.Basic queue| engine
    engine -->|NseIndia.NseFo.BasicMatchingEngine.Ipc.v2026.Basic queue| gateways1
    engine -->|NseIndia.NseFo.BasicMatchingEngine.Ipc.v2026.Basic queue| mtbt
```
