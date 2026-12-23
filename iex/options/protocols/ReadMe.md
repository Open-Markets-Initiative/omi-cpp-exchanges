# Iex Options Protocols

Generated, as everything in this repository is: each protocol the simulators beside it speak, every version of
it written once - its C++ - for every simulator that speaks it, which each builds against rather than a copy
of its own, with its Wireshark dissectors beside it. What a simulator's declaration decides - its gateway, the
sides of its sessions, its Ipc bus and transforms, its feeds' publishers - stays in the simulator.

## [External protocols](external)

| Protocol | Encoding | Version | Model |
| --- | --- | --- | --- |
| [OrderEntry](external/orderentry-fix) | Fix | [v1.04](external/orderentry-fix/v1.04) | Iex.IexOptions.OrderEntry.Fix.v1.04 |

## [Internal protocols](internal)

| Protocol | Encoding | Version | Model |
| --- | --- | --- | --- |
| [BasicFixGatewayInboundSequencer](internal/basicfixgatewayinboundsequencer-ipc) | Ipc | [v2026](internal/basicfixgatewayinboundsequencer-ipc/v2026) | Iex.IexOptions.BasicFixGatewayInboundSequencer.Ipc.v2026 |
| [BasicInboundSequencerMatchingEngine](internal/basicinboundsequencermatchingengine-ipc) | Ipc | [v2026](internal/basicinboundsequencermatchingengine-ipc/v2026) | Iex.IexOptions.BasicInboundSequencerMatchingEngine.Ipc.v2026 |
| [BasicMatchingEngineDeepFeed](internal/basicmatchingenginedeepfeed-ipc) | Ipc | [v2026](internal/basicmatchingenginedeepfeed-ipc/v2026) | Iex.IexOptions.BasicMatchingEngineDeepFeed.Ipc.v2026 |
| [BasicMatchingEngineFixGateway](internal/basicmatchingenginefixgateway-ipc) | Ipc | [v2026](internal/basicmatchingenginefixgateway-ipc/v2026) | Iex.IexOptions.BasicMatchingEngineFixGateway.Ipc.v2026 |
| [MatchingEngine](internal/matchingengine-ipc) | Ipc | [v2026](internal/matchingengine-ipc/v2026) | Iex.IexOptions.MatchingEngine.Ipc.v2026 |

MatchingEngine Ipc v2026 is the types the routes' own Ipcs share; no route carries it.

## Building against one

Each version is an INTERFACE library of its headers, included from this directory: a simulator adds the
versions it speaks and includes `"external/<protocol>/<version>/..."` or `"internal/..."` (its CMakeLists.txt, `IEX_PROTOCOLS`).
Each version's ReadMe names its dissectors.
