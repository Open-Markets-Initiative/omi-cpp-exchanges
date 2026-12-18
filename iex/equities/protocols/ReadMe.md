# Iex Equities Protocols

Generated, as everything in this repository is: each protocol the simulators beside it speak, every version of
it written once - its C++ - for every simulator that speaks it, which each builds against rather than a copy
of its own, with its Wireshark dissectors beside it. What a simulator's declaration decides - its gateway, the
sides of its sessions, its Ipc bus and transforms, its feeds' publishers - stays in the simulator.

## [External protocols](external)

| Protocol | Encoding | Version | Model |
| --- | --- | --- | --- |
| [Deep](external/deep-iextp) | IexTp | [v1.08](external/deep-iextp/v1.08) | Iex.IexEquities.Deep.IexTp.v1.08 |
| [Deep](external/deep-snap) | Snap | [v1.6](external/deep-snap/v1.6) | Iex.IexEquities.Deep.Snap.v1.6 |
| [DeepPlus](external/deepplus-iextp) | IexTp | [v1.05](external/deepplus-iextp/v1.05) | Iex.IexEquities.DeepPlus.IexTp.v1.05 |
| [DeepPlus](external/deepplus-snap) | Snap | [v1.06](external/deepplus-snap/v1.06) | Iex.IexEquities.DeepPlus.Snap.v1.06 |
| [IexTpGapFill](external/iextpgapfill-tcp) | Tcp | [v1.26](external/iextpgapfill-tcp/v1.26) | Iex.IexEquities.IexTpGapFill.Tcp.v1.26 |
| [OrderEntry](external/orderentry-fix) | Fix | [v3.12](external/orderentry-fix/v3.12) | Iex.IexEquities.OrderEntry.Fix.v3.12 |
| [Tops](external/tops-iextp) | IexTp | [v1.66](external/tops-iextp/v1.66) | Iex.IexEquities.Tops.IexTp.v1.66 |
| [Tops](external/tops-snap) | Snap | [v1.6](external/tops-snap/v1.6) | Iex.IexEquities.Tops.Snap.v1.6 |

## [Internal protocols](internal)

| Protocol | Encoding | Version | Model |
| --- | --- | --- | --- |
| [BasicFixGatewayInboundSequencer](internal/basicfixgatewayinboundsequencer-ipc) | Ipc | [v2026](internal/basicfixgatewayinboundsequencer-ipc/v2026) | Iex.IexEquities.BasicFixGatewayInboundSequencer.Ipc.v2026 |
| [BasicInboundSequencerMatchingEngine](internal/basicinboundsequencermatchingengine-ipc) | Ipc | [v2026](internal/basicinboundsequencermatchingengine-ipc/v2026) | Iex.IexEquities.BasicInboundSequencerMatchingEngine.Ipc.v2026 |
| [BasicMatchingEngineDeepPlusFeed](internal/basicmatchingenginedeepplusfeed-ipc) | Ipc | [v2026](internal/basicmatchingenginedeepplusfeed-ipc/v2026) | Iex.IexEquities.BasicMatchingEngineDeepPlusFeed.Ipc.v2026 |
| [BasicMatchingEngineFixGateway](internal/basicmatchingenginefixgateway-ipc) | Ipc | [v2026](internal/basicmatchingenginefixgateway-ipc/v2026) | Iex.IexEquities.BasicMatchingEngineFixGateway.Ipc.v2026 |
| [MatchingEngine](internal/matchingengine-ipc) | Ipc | [v2026](internal/matchingengine-ipc/v2026) | Iex.IexEquities.MatchingEngine.Ipc.v2026 |

## Building against one

Each version is an INTERFACE library of its headers, included from this directory: a simulator adds the
versions it speaks and includes `"external/<protocol>/<version>/..."` or `"internal/..."` (its CMakeLists.txt, `IEX_PROTOCOLS`).
Each version's ReadMe names its dissectors.
