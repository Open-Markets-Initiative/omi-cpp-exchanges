# Cme Globex Complete Topology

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

As `system/`, a process per component on this host. Orders enter at the top and market data leaves at the bottom. The gateways of a protocol are drawn 1 to n: as declared, the exchange runs 22 Sbe.

```mermaid
flowchart TD
    participants(["participants<br/><small>order entry</small>"])
    subgraph gateways1["Sbe gateways<br/><small>order entry</small>"]
        direction TB
        gateways1_1["Sbe gateway 1"]
        gateways1_n["Sbe gateway n"]
    end
    subgraph sequencers["sequencers<br/><small>one for each market segment</small>"]
        direction LR
        sequencer64["64<br/><small>Sequencer</small>"]
        sequencer54["54<br/><small>Sequencer</small>"]
        sequencer50["50<br/><small>Sequencer</small>"]
        sequencer82["82<br/><small>Sequencer</small>"]
        sequencer52["52<br/><small>Sequencer</small>"]
        sequencer56["56<br/><small>Sequencer</small>"]
        sequencer58["58<br/><small>Sequencer</small>"]
        sequencer60["60<br/><small>Sequencer</small>"]
        sequencer61["61<br/><small>Sequencer</small>"]
        sequencer62["62<br/><small>Sequencer</small>"]
        sequencer68["68<br/><small>Sequencer</small>"]
        sequencer70["70<br/><small>Sequencer</small>"]
        sequencer71["71<br/><small>Sequencer</small>"]
        sequencer72["72<br/><small>Sequencer</small>"]
        sequencer74["74<br/><small>Sequencer</small>"]
        sequencer76["76<br/><small>Sequencer</small>"]
        sequencer78["78<br/><small>Sequencer</small>"]
        sequencer80["80<br/><small>Sequencer</small>"]
        sequencer84["84<br/><small>Sequencer</small>"]
        sequencer88["88<br/><small>Sequencer</small>"]
        sequencer90["90<br/><small>Sequencer</small>"]
    end
    subgraph boards["market segments<br/><small>matching engines</small>"]
        direction LR
        board64["Market Segment 64<br/><small>matching</small>"]
        board54["Market Segment 54<br/><small>matching</small>"]
        board50["Market Segment 50<br/><small>matching</small>"]
        board82["Market Segment 82<br/><small>matching</small>"]
        board52["Market Segment 52<br/><small>matching</small>"]
        board56["Market Segment 56<br/><small>matching</small>"]
        board58["Market Segment 58<br/><small>matching</small>"]
        board60["Market Segment 60<br/><small>matching</small>"]
        board61["Market Segment 61<br/><small>matching</small>"]
        board62["Market Segment 62<br/><small>matching</small>"]
        board68["Market Segment 68<br/><small>matching</small>"]
        board70["Market Segment 70<br/><small>matching</small>"]
        board71["Market Segment 71<br/><small>matching</small>"]
        board72["Market Segment 72<br/><small>matching</small>"]
        board74["Market Segment 74<br/><small>matching</small>"]
        board76["Market Segment 76<br/><small>matching</small>"]
        board78["Market Segment 78<br/><small>matching</small>"]
        board80["Market Segment 80<br/><small>matching</small>"]
        board84["Market Segment 84<br/><small>matching</small>"]
        board88["Market Segment 88<br/><small>matching</small>"]
        board90["Market Segment 90<br/><small>matching</small>"]
    end
    scheduler["scheduler<br/><small>trading day</small>"]
    equity["equity<br/><small>feed</small>"]
    equityoptions["equityoptions<br/><small>feed</small>"]
    rates["rates<br/><small>feed</small>"]
    rateoptions["rateoptions<br/><small>feed</small>"]
    fxfutures["fxfutures<br/><small>feed</small>"]
    commodityfutures["commodityfutures<br/><small>feed</small>"]
    equityfutures318["equityfutures318<br/><small>feed</small>"]
    equityoptions319["equityoptions319<br/><small>feed</small>"]
    fxoptions["fxoptions<br/><small>feed</small>"]
    channel324["channel324<br/><small>feed</small>"]
    eventbasedcontracts["eventbasedcontracts<br/><small>feed</small>"]
    eventcontractsii["eventcontractsii<br/><small>feed</small>"]
    cbotcommodityfutures["cbotcommodityfutures<br/><small>feed</small>"]
    cbotcommodityoptions["cbotcommodityoptions<br/><small>feed</small>"]
    cbotinterestratefutures["cbotinterestratefutures<br/><small>feed</small>"]
    cbotinterestrateoptions["cbotinterestrateoptions<br/><small>feed</small>"]
    cbotinterestratefuturesii["cbotinterestratefuturesii<br/><small>feed</small>"]
    channel352["channel352<br/><small>feed</small>"]
    channel353["channel353<br/><small>feed</small>"]
    comexoptions["comexoptions<br/><small>feed</small>"]
    nymexcrudeandcruderefinedfutures["nymexcrudeandcruderefinedfutures<br/><small>feed</small>"]
    nymexcrudeandcruderefinedoptions["nymexcrudeandcruderefinedoptions<br/><small>feed</small>"]
    nymexnatgasandothernoncrudeenergyfutures["nymexnatgasandothernoncrudeenergyfutures<br/><small>feed</small>"]
    bmdfutures["bmdfutures<br/><small>feed</small>"]
    equityoptions323["equityoptions323<br/><small>feed</small>"]
    cbotequityindexfutures["cbotequityindexfutures<br/><small>feed</small>"]
    marketdata(["participants<br/><small>market data</small>"])
    participants <-->|iLink3 Sbe v8.9 Tcp| gateways1
    equity -->|Mdp3 Sbe v1.13 Udp| marketdata
    equityoptions -->|Mdp3 Sbe v1.13 Udp| marketdata
    rates -->|Mdp3 Sbe v1.13 Udp| marketdata
    rateoptions -->|Mdp3 Sbe v1.13 Udp| marketdata
    fxfutures -->|Mdp3 Sbe v1.13 Udp| marketdata
    commodityfutures -->|Mdp3 Sbe v1.13 Udp| marketdata
    equityfutures318 -->|Mdp3 Sbe v1.13 Udp| marketdata
    equityoptions319 -->|Mdp3 Sbe v1.13 Udp| marketdata
    fxoptions -->|Mdp3 Sbe v1.13 Udp| marketdata
    channel324 -->|Mdp3 Sbe v1.13 Udp| marketdata
    eventbasedcontracts -->|Mdp3 Sbe v1.13 Udp| marketdata
    eventcontractsii -->|Mdp3 Sbe v1.13 Udp| marketdata
    cbotcommodityfutures -->|Mdp3 Sbe v1.13 Udp| marketdata
    cbotcommodityoptions -->|Mdp3 Sbe v1.13 Udp| marketdata
    cbotinterestratefutures -->|Mdp3 Sbe v1.13 Udp| marketdata
    cbotinterestrateoptions -->|Mdp3 Sbe v1.13 Udp| marketdata
    cbotinterestratefuturesii -->|Mdp3 Sbe v1.13 Udp| marketdata
    channel352 -->|Mdp3 Sbe v1.13 Udp| marketdata
    channel353 -->|Mdp3 Sbe v1.13 Udp| marketdata
    comexoptions -->|Mdp3 Sbe v1.13 Udp| marketdata
    nymexcrudeandcruderefinedfutures -->|Mdp3 Sbe v1.13 Udp| marketdata
    nymexcrudeandcruderefinedoptions -->|Mdp3 Sbe v1.13 Udp| marketdata
    nymexnatgasandothernoncrudeenergyfutures -->|Mdp3 Sbe v1.13 Udp| marketdata
    bmdfutures -->|Mdp3 Sbe v1.13 Udp| marketdata
    equityoptions323 -->|Mdp3 Sbe v1.13 Udp| marketdata
    cbotequityindexfutures -->|Mdp3 Sbe v1.13 Udp| marketdata
    gateways1 -->|MatchingEngine Ipc v1.0 ring| sequencers
    scheduler -->|MatchingEngine Ipc v1.0 ring| sequencers
    sequencer64 -->|MatchingEngine Ipc v1.0 ring| board64
    sequencer54 -->|MatchingEngine Ipc v1.0 ring| board54
    sequencer50 -->|MatchingEngine Ipc v1.0 ring| board50
    sequencer82 -->|MatchingEngine Ipc v1.0 ring| board82
    sequencer52 -->|MatchingEngine Ipc v1.0 ring| board52
    sequencer56 -->|MatchingEngine Ipc v1.0 ring| board56
    sequencer58 -->|MatchingEngine Ipc v1.0 ring| board58
    sequencer60 -->|MatchingEngine Ipc v1.0 ring| board60
    sequencer61 -->|MatchingEngine Ipc v1.0 ring| board61
    sequencer62 -->|MatchingEngine Ipc v1.0 ring| board62
    sequencer68 -->|MatchingEngine Ipc v1.0 ring| board68
    sequencer70 -->|MatchingEngine Ipc v1.0 ring| board70
    sequencer71 -->|MatchingEngine Ipc v1.0 ring| board71
    sequencer72 -->|MatchingEngine Ipc v1.0 ring| board72
    sequencer74 -->|MatchingEngine Ipc v1.0 ring| board74
    sequencer76 -->|MatchingEngine Ipc v1.0 ring| board76
    sequencer78 -->|MatchingEngine Ipc v1.0 ring| board78
    sequencer80 -->|MatchingEngine Ipc v1.0 ring| board80
    sequencer84 -->|MatchingEngine Ipc v1.0 ring| board84
    sequencer88 -->|MatchingEngine Ipc v1.0 ring| board88
    sequencer90 -->|MatchingEngine Ipc v1.0 ring| board90
    board64 -->|MatchingEngine Ipc v1.0 ring| gateways1
    board54 -->|MatchingEngine Ipc v1.0 ring| gateways1
    board50 -->|MatchingEngine Ipc v1.0 ring| gateways1
    board82 -->|MatchingEngine Ipc v1.0 ring| gateways1
    board52 -->|MatchingEngine Ipc v1.0 ring| gateways1
    board56 -->|MatchingEngine Ipc v1.0 ring| gateways1
    board58 -->|MatchingEngine Ipc v1.0 ring| gateways1
    board60 -->|MatchingEngine Ipc v1.0 ring| gateways1
    board61 -->|MatchingEngine Ipc v1.0 ring| gateways1
    board62 -->|MatchingEngine Ipc v1.0 ring| gateways1
    board68 -->|MatchingEngine Ipc v1.0 ring| gateways1
    board70 -->|MatchingEngine Ipc v1.0 ring| gateways1
    board71 -->|MatchingEngine Ipc v1.0 ring| gateways1
    board72 -->|MatchingEngine Ipc v1.0 ring| gateways1
    board74 -->|MatchingEngine Ipc v1.0 ring| gateways1
    board76 -->|MatchingEngine Ipc v1.0 ring| gateways1
    board78 -->|MatchingEngine Ipc v1.0 ring| gateways1
    board80 -->|MatchingEngine Ipc v1.0 ring| gateways1
    board84 -->|MatchingEngine Ipc v1.0 ring| gateways1
    board88 -->|MatchingEngine Ipc v1.0 ring| gateways1
    board90 -->|MatchingEngine Ipc v1.0 ring| gateways1
    board64 -->|MatchingEngine Ipc v1.0 ring| equity
    board54 -->|MatchingEngine Ipc v1.0 ring| equityoptions
    board82 -->|MatchingEngine Ipc v1.0 ring| rates
    board50 -->|MatchingEngine Ipc v1.0 ring| rateoptions
    board88 -->|MatchingEngine Ipc v1.0 ring| fxfutures
    board70 -->|MatchingEngine Ipc v1.0 ring| commodityfutures
    board68 -->|MatchingEngine Ipc v1.0 ring| equityfutures318
    board72 -->|MatchingEngine Ipc v1.0 ring| equityoptions319
    board52 -->|MatchingEngine Ipc v1.0 ring| fxoptions
    board62 -->|MatchingEngine Ipc v1.0 ring| channel324
    board74 -->|MatchingEngine Ipc v1.0 ring| eventbasedcontracts
    board90 -->|MatchingEngine Ipc v1.0 ring| eventcontractsii
    board70 -->|MatchingEngine Ipc v1.0 ring| cbotcommodityfutures
    board60 -->|MatchingEngine Ipc v1.0 ring| cbotcommodityoptions
    board84 -->|MatchingEngine Ipc v1.0 ring| cbotinterestratefutures
    board58 -->|MatchingEngine Ipc v1.0 ring| cbotinterestrateoptions
    board82 -->|MatchingEngine Ipc v1.0 ring| cbotinterestratefuturesii
    board71 -->|MatchingEngine Ipc v1.0 ring| channel352
    board61 -->|MatchingEngine Ipc v1.0 ring| channel353
    board76 -->|MatchingEngine Ipc v1.0 ring| comexoptions
    board80 -->|MatchingEngine Ipc v1.0 ring| nymexcrudeandcruderefinedfutures
    board56 -->|MatchingEngine Ipc v1.0 ring| nymexcrudeandcruderefinedoptions
    board78 -->|MatchingEngine Ipc v1.0 ring| nymexnatgasandothernoncrudeenergyfutures
    board60 -->|MatchingEngine Ipc v1.0 ring| bmdfutures
    board54 -->|MatchingEngine Ipc v1.0 ring| equityoptions323
    board68 -->|MatchingEngine Ipc v1.0 ring| cbotequityindexfutures
```
