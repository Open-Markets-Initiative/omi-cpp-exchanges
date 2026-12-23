# Nasdaq Equities Protocols

Generated, as everything in this repository is: each protocol the simulators beside it speak, every version of
it written once - its C++ - for every simulator that speaks it, which each builds against rather than a copy
of its own, with its Wireshark dissectors beside it. What a simulator's declaration decides - its gateway, the
sides of its sessions, its Ipc bus and transforms, its feeds' publishers - stays in the simulator.

## [External protocols](external)

| Protocol | Encoding | Version | Model |
| --- | --- | --- | --- |
| [Mold64Rerequest](external/mold64rerequest-udp) | Udp | [v1.0](external/mold64rerequest-udp/v1.0) | Nasdaq.Common.Mold64Rerequest.Udp.v1.0 |
| [OrderEntry](external/orderentry-fix) | Fix | [v4.2](external/orderentry-fix/v4.2) | Nasdaq.NsmEquities.OrderEntry.Fix.v4.2 |
| [Orders](external/orders-ouch) | Ouch | [v5.0](external/orders-ouch/v5.0) | Nasdaq.NsmEquities.Orders.Ouch.v5.0 |
| [TotalView](external/totalview-glimpse) | Glimpse | [v5.0.2026](external/totalview-glimpse/v5.0.2026) | Nasdaq.NsmEquities.TotalView.Glimpse.v5.0.2026 |
| [TotalView](external/totalview-itch) | Itch | [v5.0.2026](external/totalview-itch/v5.0.2026) | Nasdaq.NsmEquities.TotalView.Itch.v5.0.2026 |

## [Internal protocols](internal)

| Protocol | Encoding | Version | Model |
| --- | --- | --- | --- |
| [BasicInboundSequencerMatchingEngine](internal/basicinboundsequencermatchingengine-ipc) | Ipc | [v2026](internal/basicinboundsequencermatchingengine-ipc/v2026) | Nasdaq.NsmEquities.BasicInboundSequencerMatchingEngine.Ipc.v2026 |
| [BasicMatchingEngineOuchGateway](internal/basicmatchingengineouchgateway-ipc) | Ipc | [v2026](internal/basicmatchingengineouchgateway-ipc/v2026) | Nasdaq.NsmEquities.BasicMatchingEngineOuchGateway.Ipc.v2026 |
| [BasicMatchingEngineTotalViewFeed](internal/basicmatchingenginetotalviewfeed-ipc) | Ipc | [v2026](internal/basicmatchingenginetotalviewfeed-ipc/v2026) | Nasdaq.NsmEquities.BasicMatchingEngineTotalViewFeed.Ipc.v2026 |
| [BasicOuchGatewayInboundSequencer](internal/basicouchgatewayinboundsequencer-ipc) | Ipc | [v2026](internal/basicouchgatewayinboundsequencer-ipc/v2026) | Nasdaq.NsmEquities.BasicOuchGatewayInboundSequencer.Ipc.v2026 |
| [CompleteExchangeStateInboundSequencer](internal/completeexchangestateinboundsequencer-ipc) | Ipc | [v2026](internal/completeexchangestateinboundsequencer-ipc/v2026) | Nasdaq.NsmEquities.CompleteExchangeStateInboundSequencer.Ipc.v2026 |
| [CompleteInboundSequencerExchangeState](internal/completeinboundsequencerexchangestate-ipc) | Ipc | [v2026](internal/completeinboundsequencerexchangestate-ipc/v2026) | Nasdaq.NsmEquities.CompleteInboundSequencerExchangeState.Ipc.v2026 |
| [CompleteInboundSequencerMatchingEngine](internal/completeinboundsequencermatchingengine-ipc) | Ipc | [v2026](internal/completeinboundsequencermatchingengine-ipc/v2026) | Nasdaq.NsmEquities.CompleteInboundSequencerMatchingEngine.Ipc.v2026 |
| [CompleteInstrumentsStoreInboundSequencer](internal/completeinstrumentsstoreinboundsequencer-ipc) | Ipc | [v2026](internal/completeinstrumentsstoreinboundsequencer-ipc/v2026) | Nasdaq.NsmEquities.CompleteInstrumentsStoreInboundSequencer.Ipc.v2026 |
| [CompleteMarketOperationsInboundSequencer](internal/completemarketoperationsinboundsequencer-ipc) | Ipc | [v2026](internal/completemarketoperationsinboundsequencer-ipc/v2026) | Nasdaq.NsmEquities.CompleteMarketOperationsInboundSequencer.Ipc.v2026 |
| [CompleteMarketOperationsOutboundSequencer](internal/completemarketoperationsoutboundsequencer-ipc) | Ipc | [v2026](internal/completemarketoperationsoutboundsequencer-ipc/v2026) | Nasdaq.NsmEquities.CompleteMarketOperationsOutboundSequencer.Ipc.v2026 |
| [CompleteMatchingEngineExchangeState](internal/completematchingengineexchangestate-ipc) | Ipc | [v2026](internal/completematchingengineexchangestate-ipc/v2026) | Nasdaq.NsmEquities.CompleteMatchingEngineExchangeState.Ipc.v2026 |
| [CompleteMatchingEngineOuchGateway](internal/completematchingengineouchgateway-ipc) | Ipc | [v2026](internal/completematchingengineouchgateway-ipc/v2026) | Nasdaq.NsmEquities.CompleteMatchingEngineOuchGateway.Ipc.v2026 |
| [CompleteMatchingEngineOutboundSequencer](internal/completematchingengineoutboundsequencer-ipc) | Ipc | [v2026](internal/completematchingengineoutboundsequencer-ipc/v2026) | Nasdaq.NsmEquities.CompleteMatchingEngineOutboundSequencer.Ipc.v2026 |
| [CompleteMatchingEngineTotalViewFeed](internal/completematchingenginetotalviewfeed-ipc) | Ipc | [v2026](internal/completematchingenginetotalviewfeed-ipc/v2026) | Nasdaq.NsmEquities.CompleteMatchingEngineTotalViewFeed.Ipc.v2026 |
| [CompleteOuchGatewayInboundSequencer](internal/completeouchgatewayinboundsequencer-ipc) | Ipc | [v2026](internal/completeouchgatewayinboundsequencer-ipc/v2026) | Nasdaq.NsmEquities.CompleteOuchGatewayInboundSequencer.Ipc.v2026 |
| [CompleteOutboundSequencerExchangeState](internal/completeoutboundsequencerexchangestate-ipc) | Ipc | [v2026](internal/completeoutboundsequencerexchangestate-ipc/v2026) | Nasdaq.NsmEquities.CompleteOutboundSequencerExchangeState.Ipc.v2026 |
| [CompleteOutboundSequencerInboundSequencer](internal/completeoutboundsequencerinboundsequencer-ipc) | Ipc | [v2026](internal/completeoutboundsequencerinboundsequencer-ipc/v2026) | Nasdaq.NsmEquities.CompleteOutboundSequencerInboundSequencer.Ipc.v2026 |
| [CompleteOutboundSequencerOuchGateway](internal/completeoutboundsequencerouchgateway-ipc) | Ipc | [v2026](internal/completeoutboundsequencerouchgateway-ipc/v2026) | Nasdaq.NsmEquities.CompleteOutboundSequencerOuchGateway.Ipc.v2026 |
| [CompleteOutboundSequencerTotalViewFeed](internal/completeoutboundsequencertotalviewfeed-ipc) | Ipc | [v2026](internal/completeoutboundsequencertotalviewfeed-ipc/v2026) | Nasdaq.NsmEquities.CompleteOutboundSequencerTotalViewFeed.Ipc.v2026 |
| [MatchingEngine](internal/matchingengine-ipc) | Ipc | [v2026](internal/matchingengine-ipc/v2026) | Nasdaq.NsmEquities.MatchingEngine.Ipc.v2026 |
| [OpenInboundSequencerMatchingEngine](internal/openinboundsequencermatchingengine-ipc) | Ipc | [v2026](internal/openinboundsequencermatchingengine-ipc/v2026) | Nasdaq.NsmEquities.OpenInboundSequencerMatchingEngine.Ipc.v2026 |
| [OpenInstrumentsStoreInboundSequencer](internal/openinstrumentsstoreinboundsequencer-ipc) | Ipc | [v2026](internal/openinstrumentsstoreinboundsequencer-ipc/v2026) | Nasdaq.NsmEquities.OpenInstrumentsStoreInboundSequencer.Ipc.v2026 |
| [OpenMatchingEngineOuchGateway](internal/openmatchingengineouchgateway-ipc) | Ipc | [v2026](internal/openmatchingengineouchgateway-ipc/v2026) | Nasdaq.NsmEquities.OpenMatchingEngineOuchGateway.Ipc.v2026 |
| [OpenMatchingEngineTotalViewFeed](internal/openmatchingenginetotalviewfeed-ipc) | Ipc | [v2026](internal/openmatchingenginetotalviewfeed-ipc/v2026) | Nasdaq.NsmEquities.OpenMatchingEngineTotalViewFeed.Ipc.v2026 |
| [OpenOuchGatewayInboundSequencer](internal/openouchgatewayinboundsequencer-ipc) | Ipc | [v2026](internal/openouchgatewayinboundsequencer-ipc/v2026) | Nasdaq.NsmEquities.OpenOuchGatewayInboundSequencer.Ipc.v2026 |

MatchingEngine Ipc v2026 is the types the routes' own Ipcs share; no route carries it.

## Building against one

Each version is an INTERFACE library of its headers, included from this directory: a simulator adds the
versions it speaks and includes `"external/<protocol>/<version>/..."` or `"internal/..."` (its CMakeLists.txt, `NASDAQ_PROTOCOLS`).
Each version's ReadMe names its dissectors.
