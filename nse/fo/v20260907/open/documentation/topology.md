# Nse Futures and Options Topology

## Layout

```
CMakeLists.txt         every target: the single binary, a binary per component, the tests
Dockerfile             the venue as one image; distributed/compose.yaml runs a component per container
simulator.ini          runtime endpoints, read at process start (docker/ holds the container copy)
common/                everything the deployments share, generated once
  protocols/           the generated structs, messages and sessions of each protocol
  engine/ traders/     the matching engine and the venue's own traders
  run/                 the links: a queue, a ring in shared memory, a socket
process/               one binary, a thread per component - deterministic, the reference
system/                a process per component on one host, rings in shared memory
distributed/           a process per component across machines, Tcp, tiers that fail apart
```

Each of `process/`, `system/`, `distributed/` has a ReadMe saying what it is and what it is not; the separated ones have a `launch.sh`
and a `verify.sh` that runs the venue and checks what its components carried.

## Map

As `system/`, a process per component on this host. Orders enter at the top and market data leaves at the bottom. The gateways of a protocol are drawn 1 to n: as declared, the exchange runs 1 Nnf.

```mermaid
flowchart TD
    participants(["participants<br/><small>order entry</small>"])
    subgraph gateways1["Nnf gateways<br/><small>order entry</small>"]
        direction TB
        gateways1_1["Nnf gateway 1"]
        gateways1_n["Nnf gateway n"]
    end
    engine["engine<br/><small>matching</small>"]
    mtbt["mtbt<br/><small>feed</small>"]
    marketdata(["participants<br/><small>market data</small>"])
    participants <-->|OrderEntry Nnf v9.50 Tcp| gateways1
    mtbt -->|Mtbt Tbt v7.1 Udp| marketdata
    gateways1 -->|NnfGatewayMatchingEngine Ipc v2026 ring| engine
    engine -->|MatchingEngineNnfGateway Ipc v2026 ring| gateways1
    engine -->|MatchingEngineMtbtFeed Ipc v2026 ring| mtbt
```
