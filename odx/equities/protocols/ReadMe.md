# Odx Equities Protocols

Generated, as everything in this repository is: each protocol the simulators beside it speak, every version of
it written once - its C++ - for every simulator that speaks it, which each builds against rather than a copy
of its own, with its Wireshark dissectors beside it. What a simulator's declaration decides - its gateway, the
sides of its sessions, its Ipc bus and transforms, its feeds' publishers - stays in the simulator.

## [External protocols](external)

| Protocol | Encoding | Version | Model |
| --- | --- | --- | --- |
| [Pts](external/pts-glimpse) | Glimpse | [v2.0](external/pts-glimpse/v2.0) | Odx.OdxEquities.Pts.Glimpse.v2.0 |
| [Pts](external/pts-itch) | Itch | [v2.2](external/pts-itch/v2.2) | Odx.OdxEquities.Pts.Itch.v2.2 |
| [Pts](external/pts-ouch) | Ouch | [v2.0](external/pts-ouch/v2.0) | Odx.OdxEquities.Pts.Ouch.v2.0 |
| [TcpPts](external/tcppts-itch) | Itch | [v2.2](external/tcppts-itch/v2.2) | Odx.OdxEquities.TcpPts.Itch.v2.2 |

## [Internal protocols](internal)

| Protocol | Encoding | Version | Model |
| --- | --- | --- | --- |
| [CompleteInboundSequencerMatchingEngine](internal/completeinboundsequencermatchingengine-ipc) | Ipc | [v2026](internal/completeinboundsequencermatchingengine-ipc/v2026) | Odx.OdxEquities.CompleteInboundSequencerMatchingEngine.Ipc.v2026 |
| [CompleteMatchingEngineItchFeed](internal/completematchingengineitchfeed-ipc) | Ipc | [v2026](internal/completematchingengineitchfeed-ipc/v2026) | Odx.OdxEquities.CompleteMatchingEngineItchFeed.Ipc.v2026 |
| [CompleteMatchingEngineOuchGateway](internal/completematchingengineouchgateway-ipc) | Ipc | [v2026](internal/completematchingengineouchgateway-ipc/v2026) | Odx.OdxEquities.CompleteMatchingEngineOuchGateway.Ipc.v2026 |
| [CompleteOuchGatewayInboundSequencer](internal/completeouchgatewayinboundsequencer-ipc) | Ipc | [v2026](internal/completeouchgatewayinboundsequencer-ipc/v2026) | Odx.OdxEquities.CompleteOuchGatewayInboundSequencer.Ipc.v2026 |
| [CompleteTradingDayInboundSequencer](internal/completetradingdayinboundsequencer-ipc) | Ipc | [v2026](internal/completetradingdayinboundsequencer-ipc/v2026) | Odx.OdxEquities.CompleteTradingDayInboundSequencer.Ipc.v2026 |
| [MatchingEngine](internal/matchingengine-ipc) | Ipc | [v2026](internal/matchingengine-ipc/v2026) | Odx.OdxEquities.MatchingEngine.Ipc.v2026 |
| [OpenInboundSequencerMatchingEngine](internal/openinboundsequencermatchingengine-ipc) | Ipc | [v2026](internal/openinboundsequencermatchingengine-ipc/v2026) | Odx.OdxEquities.OpenInboundSequencerMatchingEngine.Ipc.v2026 |
| [OpenMatchingEngineItchFeed](internal/openmatchingengineitchfeed-ipc) | Ipc | [v2026](internal/openmatchingengineitchfeed-ipc/v2026) | Odx.OdxEquities.OpenMatchingEngineItchFeed.Ipc.v2026 |
| [OpenMatchingEngineOuchGateway](internal/openmatchingengineouchgateway-ipc) | Ipc | [v2026](internal/openmatchingengineouchgateway-ipc/v2026) | Odx.OdxEquities.OpenMatchingEngineOuchGateway.Ipc.v2026 |
| [OpenOuchGatewayInboundSequencer](internal/openouchgatewayinboundsequencer-ipc) | Ipc | [v2026](internal/openouchgatewayinboundsequencer-ipc/v2026) | Odx.OdxEquities.OpenOuchGatewayInboundSequencer.Ipc.v2026 |
| [OpenTradingDayInboundSequencer](internal/opentradingdayinboundsequencer-ipc) | Ipc | [v2026](internal/opentradingdayinboundsequencer-ipc/v2026) | Odx.OdxEquities.OpenTradingDayInboundSequencer.Ipc.v2026 |

MatchingEngine Ipc v2026 is the types the routes' own Ipcs share; no route carries it.

## Building against one

Each version is an INTERFACE library of its headers, included from this directory: a simulator adds the
versions it speaks and includes `"external/<protocol>/<version>/..."` or `"internal/..."` (its CMakeLists.txt, `ODX_PROTOCOLS`).
Each version's ReadMe names its dissectors.
