# London Stock Exchange Open Topology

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

As `system/`, a process per component on this host. Orders enter at the top and market data leaves at the bottom. The gateways of a protocol are drawn 1 to n: as declared, the exchange runs 2 Ntgi.

```mermaid
flowchart TD
    participants(["participants<br/><small>order entry</small>"])
    subgraph gateways1["Ntgi gateways<br/><small>order entry</small>"]
        direction TB
        gateways1_1["Ntgi gateway 1"]
        gateways1_n["Ntgi gateway n"]
    end
    ntgirecovery["ntgirecovery<br/><small>recovery</small>"]
    ordercache["ordercache<br/><small>order cache</small>"]
    engine["engine<br/><small>matching</small>"]
    sequencer["sequencer<br/><small>sequencer</small>"]
    scheduler["scheduler<br/><small>trading day</small>"]
    gtp["gtp<br/><small>feed</small>"]
    marketdata(["participants<br/><small>market data</small>"])
    participants <-->|NativeTradingGateway Ntgi v21.3 Tcp| gateways1
    gtp -->|Level2Incremental Gtp v27.3 Udp| marketdata
    ntgirecovery -->|NativeTradingGatewayRecovery Ntgi v21.3 Tcp| participants
    gateways1 -->|NativeTradingGateway Ntgi v21.3 ring| ordercache
    ordercache -->|OrderCacheInboundSequencer Ipc v2026 ring| sequencer
    scheduler -->|TradingDayInboundSequencer Ipc v2026 ring| sequencer
    sequencer -->|InboundSequencerMatchingEngine Ipc v2026 ring| engine
    engine -->|MatchingEngineOrderCache Ipc v2026 ring| ordercache
    ordercache -->|NativeTradingGateway Ntgi v21.3 ring| gateways1
    engine -->|MatchingEngineGtpFeed Ipc v2026 ring| gtp
    ordercache -->|NativeTradingGateway Ntgi v21.3 ring| ntgirecovery
```
