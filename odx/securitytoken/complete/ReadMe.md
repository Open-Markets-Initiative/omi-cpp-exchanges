[![Odx](https://github.com/Open-Markets-Initiative/Open-Markets-Initiative/blob/main/Organizations/Odx/Images/Logo.png)](https://github.com/Open-Markets-Initiative/Open-Markets-Initiative/tree/main/Organizations/Odx)

# Odx Security Token Complete Simulator

Generated exchange simulator for Odx Security Token Complete: the order-entry gateways it names, each admitting the clients naming it, a price-time matching engine running the trading day,
a market data feed publisher, the replay services a client logs into (ItchTcp),
and traders that exercise the exchange end to end. Every link between two components carries
framed Ipc messages, each link those of its own route's Ipc: the gateway owns the client sockets, the engine owns the
book, and each feed owns its market data.

The components are generated once, into `common/`, and deployed three ways - `process/`, one binary with a thread per component, `system/`, a process per component on this host, `distributed/`, a process per component across machines. Each directory has a ReadMe of its own.

## Documentation

- [Rules](documentation/rules.md): each rule the engine applies: what the venue says, what the engine does, and what of that is a judgement or not built.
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
./build/odx_simulator                # endpoints from simulator.ini
./build/odx_simulator --config my.ini
./build/simulator_tests              # Boost.Test suite
```

Runtime endpoints are read from simulator.ini at process start ([settings](documentation/settings.md)).

## Latency

What this venue does under load is measured by the latency lab, which reads a capture of it
running in containers through the venue's own declaration: `omi-latency-lab`, generated from
the same specifications, with a worked example per venue. Nothing of the lab is in this tree.