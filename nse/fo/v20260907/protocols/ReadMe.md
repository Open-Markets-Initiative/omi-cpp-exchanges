# Nse Fo v20260907 Protocols

Generated, as everything in this repository is: each protocol the simulators beside it speak, every version of
it written once - its C++ - for every simulator that speaks it, which each builds against rather than a copy
of its own, with its Wireshark dissectors beside it. What a simulator's declaration decides - its gateway, the
sides of its sessions, its Ipc bus and transforms, its feeds' publishers - stays in the simulator.

## [External protocols](external)

| Protocol | Encoding | Version | Model |
| --- | --- | --- | --- |
| [Mtbt](external/mtbt-tbt) | Tbt | [v7.1](external/mtbt-tbt/v7.1) | NseIndia.NseFo.Mtbt.Tbt.v7.1 |
| [OrderEntry](external/orderentry-nnf) | Nnf | [v9.50](external/orderentry-nnf/v9.50) | NseIndia.NseFo.OrderEntry.Nnf.v9.50 |
| [OrderEntry](external/orderentry-nnfdirect) | NnfDirect | [v9.50](external/orderentry-nnfdirect/v9.50) | NseIndia.NseFo.OrderEntry.NnfDirect.v9.50 |
| [Recovery](external/recovery-tbt) | Tbt | [v7.1](external/recovery-tbt/v7.1) | NseIndia.NseFo.Recovery.Tbt.v7.1 |
| [Snapshot](external/snapshot-tbt) | Tbt | [v7.1](external/snapshot-tbt/v7.1) | NseIndia.NseFo.Snapshot.Tbt.v7.1 |

## [Internal protocols](internal)

| Protocol | Encoding | Version | Model |
| --- | --- | --- | --- |
| [Complete InboundSequencerMatchingEngine](internal/complete-inboundsequencermatchingengine-ipc) | Ipc | [v2026](internal/complete-inboundsequencermatchingengine-ipc/v2026) | NseIndia.NseFo.Complete.v20260907.InboundSequencerMatchingEngine.Ipc.v2026 |
| [Complete MarketOperationsInboundSequencer](internal/complete-marketoperationsinboundsequencer-ipc) | Ipc | [v2026](internal/complete-marketoperationsinboundsequencer-ipc/v2026) | NseIndia.NseFo.Complete.v20260907.MarketOperationsInboundSequencer.Ipc.v2026 |
| [Complete MarketOperationsTradingDay](internal/complete-marketoperationstradingday-ipc) | Ipc | [v2026](internal/complete-marketoperationstradingday-ipc/v2026) | NseIndia.NseFo.Complete.v20260907.MarketOperationsTradingDay.Ipc.v2026 |
| [Complete MatchingEngineMtbtFeed](internal/complete-matchingenginemtbtfeed-ipc) | Ipc | [v2026](internal/complete-matchingenginemtbtfeed-ipc/v2026) | NseIndia.NseFo.Complete.v20260907.MatchingEngineMtbtFeed.Ipc.v2026 |
| [Complete MatchingEngineNnfDirectGateway](internal/complete-matchingenginennfdirectgateway-ipc) | Ipc | [v2026](internal/complete-matchingenginennfdirectgateway-ipc/v2026) | NseIndia.NseFo.Complete.v20260907.MatchingEngineNnfDirectGateway.Ipc.v2026 |
| [Complete MatchingEngineNnfGateway](internal/complete-matchingenginennfgateway-ipc) | Ipc | [v2026](internal/complete-matchingenginennfgateway-ipc/v2026) | NseIndia.NseFo.Complete.v20260907.MatchingEngineNnfGateway.Ipc.v2026 |
| [Complete NnfDirectGatewayInboundSequencer](internal/complete-nnfdirectgatewayinboundsequencer-ipc) | Ipc | [v2026](internal/complete-nnfdirectgatewayinboundsequencer-ipc/v2026) | NseIndia.NseFo.Complete.v20260907.NnfDirectGatewayInboundSequencer.Ipc.v2026 |
| [Complete NnfGatewayInboundSequencer](internal/complete-nnfgatewayinboundsequencer-ipc) | Ipc | [v2026](internal/complete-nnfgatewayinboundsequencer-ipc/v2026) | NseIndia.NseFo.Complete.v20260907.NnfGatewayInboundSequencer.Ipc.v2026 |
| [Complete TradingDayInboundSequencer](internal/complete-tradingdayinboundsequencer-ipc) | Ipc | [v2026](internal/complete-tradingdayinboundsequencer-ipc/v2026) | NseIndia.NseFo.Complete.v20260907.TradingDayInboundSequencer.Ipc.v2026 |
| [Complete TradingDayMarketOperations](internal/complete-tradingdaymarketoperations-ipc) | Ipc | [v2026](internal/complete-tradingdaymarketoperations-ipc/v2026) | NseIndia.NseFo.Complete.v20260907.TradingDayMarketOperations.Ipc.v2026 |
| [MatchingEngine](internal/matchingengine-ipc) | Ipc | [v2026.open](internal/matchingengine-ipc/v2026.open) | NseIndia.NseFo.MatchingEngine.Ipc.v2026.Open |
| [MatchingEngine](internal/matchingengine-ipc) | Ipc | [v2026.session](internal/matchingengine-ipc/v2026.session) | NseIndia.NseFo.MatchingEngine.Ipc.v2026.Session |
| [Open MatchingEngineMtbtFeed](internal/open-matchingenginemtbtfeed-ipc) | Ipc | [v2026](internal/open-matchingenginemtbtfeed-ipc/v2026) | NseIndia.NseFo.Open.v20260907.MatchingEngineMtbtFeed.Ipc.v2026 |
| [Open MatchingEngineNnfGateway](internal/open-matchingenginennfgateway-ipc) | Ipc | [v2026](internal/open-matchingenginennfgateway-ipc/v2026) | NseIndia.NseFo.Open.v20260907.MatchingEngineNnfGateway.Ipc.v2026 |
| [Open NnfGatewayMatchingEngine](internal/open-nnfgatewaymatchingengine-ipc) | Ipc | [v2026](internal/open-nnfgatewaymatchingengine-ipc/v2026) | NseIndia.NseFo.Open.v20260907.NnfGatewayMatchingEngine.Ipc.v2026 |

MatchingEngine Ipc v2026.open is the types the routes' own Ipcs share; no route carries it.

MatchingEngine Ipc v2026.session is the types the routes' own Ipcs share; no route carries it.

## Building against one

Each version is an INTERFACE library of its headers, included from this directory: a simulator adds the
versions it speaks and includes `"external/<protocol>/<version>/..."` or `"internal/..."` (its CMakeLists.txt, `NSE_PROTOCOLS`).
Each version's ReadMe names its dissectors.
