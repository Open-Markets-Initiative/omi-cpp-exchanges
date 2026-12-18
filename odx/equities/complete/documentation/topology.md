# Odx Equities Complete Topology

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

As `system/`, a process per component on this host. Orders enter at the top and market data leaves at the bottom. The gateways of a protocol are drawn 1 to n: as declared, the exchange runs 3 Ouch.

```mermaid
flowchart TD
    participants(["participants<br/><small>order entry</small>"])
    subgraph gateways1["Ouch gateways<br/><small>order entry</small>"]
        direction TB
        gateways1_1["Ouch gateway 1"]
        gateways1_n["Ouch gateway n"]
    end
    engine["engine<br/><small>matching</small>"]
    sequencer["sequencer<br/><small>sequencer</small>"]
    scheduler["scheduler<br/><small>trading day</small>"]
    itch["itch<br/><small>feed</small>"]
    glimpse["glimpse<br/><small>replay</small>"]
    itchtcp["itchtcp<br/><small>gateway</small>"]
    marketdata(["participants<br/><small>market data</small>"])
    participants <-->|Pts Ouch v2.0 Tcp| gateways1
    itch -->|Pts Itch v2.2 Udp| marketdata
    glimpse -->|Pts Glimpse v2.0 Tcp| marketdata
    itchtcp -->|TcpPts Itch v2.2 Tcp| marketdata
    gateways1 -->|CompleteOuchGatewayInboundSequencer Ipc v2026 ring| sequencer
    scheduler -->|CompleteTradingDayInboundSequencer Ipc v2026 ring| sequencer
    sequencer -->|CompleteInboundSequencerMatchingEngine Ipc v2026 ring| engine
    engine -->|CompleteMatchingEngineOuchGateway Ipc v2026 ring| gateways1
    engine -->|CompleteMatchingEngineItchFeed Ipc v2026 ring| itch
    itch -->|Pts Itch v2.2 ring| glimpse
    itch -->|Pts Itch v2.2 ring| itchtcp
```
