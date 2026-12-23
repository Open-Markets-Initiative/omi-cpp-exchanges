# Lseg Lse v20260727 Protocols

Generated, as everything in this repository is: each protocol the simulators beside it speak, every version of
it written once - its C++ - for every simulator that speaks it, which each builds against rather than a copy
of its own, with its Wireshark dissectors beside it. What a simulator's declaration decides - its gateway, the
sides of its sessions, its Ipc bus and transforms, its feeds' publishers - stays in the simulator.

## [External protocols](external)

| Protocol | Encoding | Version | Model |
| --- | --- | --- | --- |
| [NativeTradingGatewayRecovery](external/nativetradinggatewayrecovery-ntgi) | Ntgi | [v21.3](external/nativetradinggatewayrecovery-ntgi/v21.3) | Lseg.Millennium.NativeTradingGatewayRecovery.Ntgi.v21.3 |

## [Internal protocols](internal)

| Protocol | Encoding | Version | Model |
| --- | --- | --- | --- |
| [Basic InboundSequencerMatchingEngine](internal/basic-inboundsequencermatchingengine-ipc) | Ipc | [v2026](internal/basic-inboundsequencermatchingengine-ipc/v2026) | Lseg.Lse.Basic.v20260727.InboundSequencerMatchingEngine.Ipc.v2026 |
| [Basic MatchingEngineGtpFeed](internal/basic-matchingenginegtpfeed-ipc) | Ipc | [v2026](internal/basic-matchingenginegtpfeed-ipc/v2026) | Lseg.Lse.Basic.v20260727.MatchingEngineGtpFeed.Ipc.v2026 |
| [Basic MatchingEngineOrderCache](internal/basic-matchingengineordercache-ipc) | Ipc | [v2026](internal/basic-matchingengineordercache-ipc/v2026) | Lseg.Lse.Basic.v20260727.MatchingEngineOrderCache.Ipc.v2026 |
| [Basic OrderCacheInboundSequencer](internal/basic-ordercacheinboundsequencer-ipc) | Ipc | [v2026](internal/basic-ordercacheinboundsequencer-ipc/v2026) | Lseg.Lse.Basic.v20260727.OrderCacheInboundSequencer.Ipc.v2026 |
| [MatchingEngine](internal/matchingengine-ipc) | Ipc | [v2026](internal/matchingengine-ipc/v2026) | Lseg.Lse.MatchingEngine.Ipc.v2026 |
| [Open InboundSequencerMatchingEngine](internal/open-inboundsequencermatchingengine-ipc) | Ipc | [v2026](internal/open-inboundsequencermatchingengine-ipc/v2026) | Lseg.Lse.Open.v20260727.InboundSequencerMatchingEngine.Ipc.v2026 |
| [Open MatchingEngineGtpFeed](internal/open-matchingenginegtpfeed-ipc) | Ipc | [v2026](internal/open-matchingenginegtpfeed-ipc/v2026) | Lseg.Lse.Open.v20260727.MatchingEngineGtpFeed.Ipc.v2026 |
| [Open MatchingEngineOrderCache](internal/open-matchingengineordercache-ipc) | Ipc | [v2026](internal/open-matchingengineordercache-ipc/v2026) | Lseg.Lse.Open.v20260727.MatchingEngineOrderCache.Ipc.v2026 |
| [Open OrderCacheInboundSequencer](internal/open-ordercacheinboundsequencer-ipc) | Ipc | [v2026](internal/open-ordercacheinboundsequencer-ipc/v2026) | Lseg.Lse.Open.v20260727.OrderCacheInboundSequencer.Ipc.v2026 |
| [Open TradingDayInboundSequencer](internal/open-tradingdayinboundsequencer-ipc) | Ipc | [v2026](internal/open-tradingdayinboundsequencer-ipc/v2026) | Lseg.Lse.Open.v20260727.TradingDayInboundSequencer.Ipc.v2026 |

MatchingEngine Ipc v2026 is the types the routes' own Ipcs share; no route carries it.

## Building against one

Each version is an INTERFACE library of its headers, included from this directory: a simulator adds the
versions it speaks and includes `"external/<protocol>/<version>/..."` or `"internal/..."` (its CMakeLists.txt, `LSEG_PROTOCOLS`).
Each version's ReadMe names its dissectors.
