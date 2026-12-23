# Nasdaq Stock Market Production Topology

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

As `system/`, a process per component on this host. Orders enter at the top and market data leaves at the bottom. The gateways of a protocol are drawn 1 to n: as declared, the exchange runs 8 Ouch and 2 Fix.

```mermaid
flowchart TD
    participants(["participants<br/><small>order entry</small>"])
    supervisor([supervisor])
    subgraph gateways1["Ouch gateways<br/><small>order entry</small>"]
        direction TB
        gateways1_1["Ouch gateway 1"]
        gateways1_n["Ouch gateway n"]
    end
    subgraph gateways2["Fix gateways<br/><small>order entry</small>"]
        direction TB
        gateways2_1["Fix gateway 1"]
        gateways2_n["Fix gateway n"]
    end
    subgraph sequencers["sequencers<br/><small>one for each board</small>"]
        direction TB
        sequencera["A<br/><small>Sequencer, scheduler</small>"]
        sequencerb["B<br/><small>Sequencer, scheduler</small>"]
    end
    subgraph boards["boards<br/><small>matching engines</small>"]
        direction TB
        boarda["Board A<br/><small>matching</small>"]
        boardb["Board B<br/><small>matching</small>"]
    end
    outbound["outbound<br/><small>outbound sequencer</small>"]
    store["store<br/><small>instrument store</small>"]
    exchangestate["exchangestate<br/><small>exchange state</small>"]
    operations["operations<br/><small>market operations</small>"]
    totalview["totalview<br/><small>feed</small>"]
    glimpse["glimpse<br/><small>replay</small>"]
    totalviewtcp["totalviewtcp<br/><small>gateway</small>"]
    totalviewrerequest["totalviewrerequest<br/><small>replay</small>"]
    marketdata(["participants<br/><small>market data</small>"])
    participants <-->|Orders Ouch v5.0 Tcp| gateways1
    participants <-->|OrderEntry Fix v4.2 Tcp| gateways2
    totalview -->|TotalView Itch v5.0.2026 Udp| marketdata
    glimpse -->|TotalView Glimpse v5.0.2026 Tcp| marketdata
    totalviewtcp -->|TotalView Itch v5.0.2026 Tcp| marketdata
    totalviewrerequest -->|Mold64Rerequest Udp v1.0 Tcp| marketdata
    supervisor <-->|Supervisor Ipc v2026 Tcp| operations
    gateways1 -->|CompleteOuchGatewayInboundSequencer Ipc v2026 ring| sequencers
    operations -->|CompleteMarketOperationsOutboundSequencer Ipc v2026 ring| outbound
    store -->|CompleteInstrumentsStoreInboundSequencer Ipc v2026 ring| sequencers
    sequencera -->|CompleteInboundSequencerMatchingEngine Ipc v2026 ring| boarda
    sequencerb -->|CompleteInboundSequencerMatchingEngine Ipc v2026 ring| boardb
    boarda -->|CompleteMatchingEngineOutboundSequencer Ipc v2026 ring| outbound
    boardb -->|CompleteMatchingEngineOutboundSequencer Ipc v2026 ring| outbound
    outbound -->|CompleteOutboundSequencerInboundSequencer Ipc v2026 ring| sequencers
    outbound -->|CompleteOutboundSequencerOuchGateway Ipc v2026 ring| gateways1
    outbound -->|CompleteOutboundSequencerTotalViewFeed Ipc v2026 ring| totalview
    totalview -->|TotalView Itch v5.0.2026 ring| glimpse
    totalview -->|TotalView Itch v5.0.2026 ring| totalviewtcp
    totalview -->|TotalView Itch v5.0.2026 ring| totalviewrerequest
    sequencers -->|CompleteInboundSequencerExchangeState Ipc v2026 ring| exchangestate
    outbound -->|CompleteOutboundSequencerExchangeState Ipc v2026 ring| exchangestate
    exchangestate -->|CompleteExchangeStateInboundSequencer Ipc v2026 ring| sequencers
    gateways2 <-->|Orders Ouch v5.0 Tcp| gateways1
```

## Machines

As `distributed/`, a process per component across machines, the tiers run on 2 machines. A tier is what fails together inside a
machine, and a machine what fails together as a whole: a hot standby and a recovery service run on a machine apart from
the one they stand in for. The machines are drawn in `distributed/ReadMe.md` and `distributed/topology.dot`.

| Machine | Holds | Tiers |
|---------|-------|-------|
| primary | the venue's | entry, matching, operations, data |
| backup | the venue's | standby, recovery |
