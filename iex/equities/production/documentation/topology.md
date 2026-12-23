# Investors Exchange Equities Production Topology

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

As `system/`, a process per component on this host. Orders enter at the top and market data leaves at the bottom. The gateways of a protocol are drawn 1 to n: as declared, the exchange runs 2 Fix.

```mermaid
flowchart TD
    participants(["participants<br/><small>order entry</small>"])
    supervisor([supervisor])
    subgraph gateways1["Fix gateways<br/><small>order entry</small>"]
        direction TB
        gateways1_1["Fix gateway 1"]
        gateways1_n["Fix gateway n"]
    end
    subgraph engine["engine<br/><small>matching</small>"]
        direction TB
        engine_board1["IexListed"]
        engine_board2["NonIexListed"]
    end
    sequencer["sequencer<br/><small>sequencer, scheduler</small>"]
    store["store<br/><small>instrument store</small>"]
    exchangestate["exchangestate<br/><small>exchange state</small>"]
    operations["operations<br/><small>market operations</small>"]
    listing["listing<br/><small>listing market</small>"]
    tops["tops<br/><small>feed</small>"]
    deep["deep<br/><small>feed</small>"]
    deepplus["deepplus<br/><small>feed</small>"]
    topssnap["topssnap<br/><small>replay</small>"]
    deepsnap["deepsnap<br/><small>replay</small>"]
    deepplussnap["deepplussnap<br/><small>replay</small>"]
    deepgapfill["deepgapfill<br/><small>replay</small>"]
    topsgapfill["topsgapfill<br/><small>replay</small>"]
    deepplusgapfill["deepplusgapfill<br/><small>replay</small>"]
    marketdata(["participants<br/><small>market data</small>"])
    participants <-->|OrderEntry Fix v3.12 Tcp| gateways1
    deep -->|Deep IexTp v1.08 Udp| marketdata
    tops -->|Tops IexTp v1.66 Udp| marketdata
    deepplus -->|DeepPlus IexTp v1.05 Udp| marketdata
    deepsnap -->|Deep Snap v1.6 Tcp| marketdata
    topssnap -->|Tops Snap v1.6 Tcp| marketdata
    deepplussnap -->|DeepPlus Snap v1.06 Tcp| marketdata
    deepgapfill -->|IexTpGapFill Tcp v1.26 Tcp| marketdata
    topsgapfill -->|IexTpGapFill Tcp v1.26 Tcp| marketdata
    deepplusgapfill -->|IexTpGapFill Tcp v1.26 Tcp| marketdata
    supervisor <-->|Supervisor Ipc v2026 Tcp| operations
    gateways1 -->|MatchingEngine Ipc v2026 ring| sequencer
    operations -->|MatchingEngine Ipc v2026 ring| sequencer
    listing -->|MatchingEngine Ipc v2026 ring| sequencer
    store -->|MatchingEngine Ipc v2026 ring| sequencer
    sequencer -->|MatchingEngine Ipc v2026 ring| engine
    engine -->|MatchingEngine Ipc v2026 ring| gateways1
    engine -->|MatchingEngine Ipc v2026 ring| deep
    engine -->|MatchingEngine Ipc v2026 ring| tops
    engine -->|MatchingEngine Ipc v2026 ring| deepplus
    deep -->|Deep IexTp v1.08 ring| deepsnap
    tops -->|Tops IexTp v1.66 ring| topssnap
    deepplus -->|DeepPlus IexTp v1.05 ring| deepplussnap
    deep -->|Deep IexTp v1.08 ring| deepgapfill
    tops -->|Tops IexTp v1.66 ring| topsgapfill
    deepplus -->|DeepPlus IexTp v1.05 ring| deepplusgapfill
    sequencer -->|MatchingEngine Ipc v2026 ring| exchangestate
    engine -->|MatchingEngine Ipc v2026 ring| exchangestate
    exchangestate -->|MatchingEngine Ipc v2026 ring| sequencer
```
