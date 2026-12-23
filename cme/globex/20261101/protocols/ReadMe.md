# Cme Globex 20261101 Protocols

Generated, as everything in this repository is: each protocol the simulators beside it speak, every version of
it written once - its C++ - for every simulator that speaks it, which each builds against rather than a copy
of its own, with its Wireshark dissectors beside it. What a simulator's declaration decides - its gateway, the
sides of its sessions, its Ipc bus and transforms, its feeds' publishers - stays in the simulator.

## [External protocols](external)

| Protocol | Encoding | Version | Model |
| --- | --- | --- | --- |
| [iLink3](external/ilink3-sbe) | Sbe | [v8.9](external/ilink3-sbe/v8.9) | Cme.Globex.iLink3.Sbe.v8.9 |
| [Mdp3](external/mdp3-sbe) | Sbe | [v1.13](external/mdp3-sbe/v1.13) | Cme.Globex.Mdp3.Sbe.v1.13 |

## [Internal protocols](internal)

| Protocol | Encoding | Version | Model |
| --- | --- | --- | --- |
| [MatchingEngine](internal/matchingengine-ipc) | Ipc | [v1.0](internal/matchingengine-ipc/v1.0) | Cme.Globex.MatchingEngine.Ipc.v1.0 |

## Building against one

Each version is an INTERFACE library of its headers, included from this directory: a simulator adds the
versions it speaks and includes `"external/<protocol>/<version>/..."` or `"internal/..."` (its CMakeLists.txt, `CME_PROTOCOLS`).
Each version's ReadMe names its dissectors.
