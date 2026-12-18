# Odx Securitytoken Protocols

Generated, as everything in this repository is: each protocol the simulators beside it speak, every version of
it written once - its C++ - for every simulator that speaks it, which each builds against rather than a copy
of its own, with its Wireshark dissectors beside it. What a simulator's declaration decides - its gateway, the
sides of its sessions, its Ipc bus and transforms, its feeds' publishers - stays in the simulator.

## [External protocols](external)

| Protocol | Encoding | Version | Model |
| --- | --- | --- | --- |
| [OrderEntry](external/orderentry-fix) | Fix | [v1.1](external/orderentry-fix/v1.1) | Odx.OdxSecurityToken.OrderEntry.Fix.v1.1 |
| [Pts](external/pts-itch) | Itch | [v1.2](external/pts-itch/v1.2) | Odx.OdxSecurityToken.Pts.Itch.v1.2 |

## [Internal protocols](internal)

| Protocol | Encoding | Version | Model |
| --- | --- | --- | --- |
| [CompleteFixGatewayInboundSequencer](internal/completefixgatewayinboundsequencer-ipc) | Ipc | [v2026](internal/completefixgatewayinboundsequencer-ipc/v2026) | Odx.OdxSecurityToken.CompleteFixGatewayInboundSequencer.Ipc.v2026 |
| [CompleteInboundSequencerMatchingEngine](internal/completeinboundsequencermatchingengine-ipc) | Ipc | [v2026](internal/completeinboundsequencermatchingengine-ipc/v2026) | Odx.OdxSecurityToken.CompleteInboundSequencerMatchingEngine.Ipc.v2026 |
| [CompleteMatchingEngineFixGateway](internal/completematchingenginefixgateway-ipc) | Ipc | [v2026](internal/completematchingenginefixgateway-ipc/v2026) | Odx.OdxSecurityToken.CompleteMatchingEngineFixGateway.Ipc.v2026 |
| [CompleteMatchingEngineItchFeed](internal/completematchingengineitchfeed-ipc) | Ipc | [v2026](internal/completematchingengineitchfeed-ipc/v2026) | Odx.OdxSecurityToken.CompleteMatchingEngineItchFeed.Ipc.v2026 |
| [CompleteTradingDayInboundSequencer](internal/completetradingdayinboundsequencer-ipc) | Ipc | [v2026](internal/completetradingdayinboundsequencer-ipc/v2026) | Odx.OdxSecurityToken.CompleteTradingDayInboundSequencer.Ipc.v2026 |
| [MatchingEngine](internal/matchingengine-ipc) | Ipc | [v2026](internal/matchingengine-ipc/v2026) | Odx.OdxSecurityToken.MatchingEngine.Ipc.v2026 |
| [OpenFixGatewayInboundSequencer](internal/openfixgatewayinboundsequencer-ipc) | Ipc | [v2026](internal/openfixgatewayinboundsequencer-ipc/v2026) | Odx.OdxSecurityToken.OpenFixGatewayInboundSequencer.Ipc.v2026 |
| [OpenInboundSequencerMatchingEngine](internal/openinboundsequencermatchingengine-ipc) | Ipc | [v2026](internal/openinboundsequencermatchingengine-ipc/v2026) | Odx.OdxSecurityToken.OpenInboundSequencerMatchingEngine.Ipc.v2026 |
| [OpenMatchingEngineFixGateway](internal/openmatchingenginefixgateway-ipc) | Ipc | [v2026](internal/openmatchingenginefixgateway-ipc/v2026) | Odx.OdxSecurityToken.OpenMatchingEngineFixGateway.Ipc.v2026 |
| [OpenMatchingEngineItchFeed](internal/openmatchingengineitchfeed-ipc) | Ipc | [v2026](internal/openmatchingengineitchfeed-ipc/v2026) | Odx.OdxSecurityToken.OpenMatchingEngineItchFeed.Ipc.v2026 |
| [OpenTradingDayInboundSequencer](internal/opentradingdayinboundsequencer-ipc) | Ipc | [v2026](internal/opentradingdayinboundsequencer-ipc/v2026) | Odx.OdxSecurityToken.OpenTradingDayInboundSequencer.Ipc.v2026 |

MatchingEngine Ipc v2026 is the types the routes' own Ipcs share; no route carries it.

## Building against one

Each version is an INTERFACE library of its headers, included from this directory: a simulator adds the
versions it speaks and includes `"external/<protocol>/<version>/..."` or `"internal/..."` (its CMakeLists.txt, `ODX_PROTOCOLS`).
Each version's ReadMe names its dissectors.
