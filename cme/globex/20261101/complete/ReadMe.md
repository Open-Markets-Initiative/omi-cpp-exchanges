[![Cme](https://github.com/Open-Markets-Initiative/Open-Markets-Initiative/blob/main/Organizations/Cme/Images/Logo.png)](https://github.com/Open-Markets-Initiative/Open-Markets-Initiative/tree/main/Organizations/Cme)

# Cme Globex Complete Simulator

Generated exchange simulator for Cme Globex Complete: an order-entry gateway for each engine, a price-time matching engine running the trading day,
market data feed publishers
and traders that exercise the exchange end to end. Every link between two components carries
framed Cme.Globex.MatchingEngine.Ipc.v1.0 messages: the gateway owns the client sockets, the engine owns the
book, and each feed owns its market data.

Every route of this exchange shares that one Ipc, none speaking its own: Cme.Globex.MatchingEngine.Ipc.v1.0's Order Rested Message marks the end of an event, which no route's Ipc marks for itself yet.

The components are generated once, into `common/`, and deployed three ways - `process/`, one binary with a thread per component, `system/`, a process per component on this host, `distributed/`, a process per component across machines. Each directory has a ReadMe of its own.

## Documentation

- [Schedule](documentation/schedule.md): the changes of phase the simulator makes, and their times.
- [Boards](documentation/boards.md): each board's chart and phases, what each phase takes, its groups, orderbooks and engine.
- [Orders](documentation/orders.md): what a new order may be: its types, its times in force and its crosses.
- [Participants](documentation/participants.md): the clients the order entry admits, and where each logs in.
- [Protocols](documentation/protocols.md): the protocols the exchange speaks with its participants, by role, each linked to its home.
- [Topology](documentation/topology.md): how the simulator is laid out and deployed.
- [Components](documentation/components.md): each component run as a process of its own: what it is, the part it runs, and what it reads and writes.
- [Settings](documentation/settings.md): the runtime endpoints, the recording, and what a restart carries on.

## Build

Requirements: C++20, CMake 3.28+, Boost, and a compiler whose standard library has the C++20 time zone database: GCC 13 or newer (Ubuntu 24.04's default g++ is 13), with tzdata installed for the zones' current rules

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
```

## Run

```bash
./build/cme_simulator                # endpoints from simulator.ini
./build/cme_simulator --config my.ini
./build/simulator_tests              # Boost.Test suite
```

Runtime endpoints are read from simulator.ini at process start ([settings](documentation/settings.md)).

## Latency

What this venue does under load is measured by the latency lab, which reads a capture of it
running in containers through the venue's own declaration: `omi-latency-lab`, generated from
the same specifications, with a worked example per venue. Nothing of the lab is in this tree.