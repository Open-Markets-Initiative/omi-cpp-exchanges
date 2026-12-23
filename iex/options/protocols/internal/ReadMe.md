# Iex Options Internal Protocols

Generated: every version the simulators of Iex Options speak or its dissectors read. [How a build uses one](../ReadMe.md) is in the protocols directory above.

| Protocol | Encoding | Version | Model |
| --- | --- | --- | --- |
| [BasicFixGatewayInboundSequencer](basicfixgatewayinboundsequencer-ipc) | Ipc | [v2026](basicfixgatewayinboundsequencer-ipc/v2026) | Iex.IexOptions.BasicFixGatewayInboundSequencer.Ipc.v2026 |
| [BasicInboundSequencerMatchingEngine](basicinboundsequencermatchingengine-ipc) | Ipc | [v2026](basicinboundsequencermatchingengine-ipc/v2026) | Iex.IexOptions.BasicInboundSequencerMatchingEngine.Ipc.v2026 |
| [BasicMatchingEngineDeepFeed](basicmatchingenginedeepfeed-ipc) | Ipc | [v2026](basicmatchingenginedeepfeed-ipc/v2026) | Iex.IexOptions.BasicMatchingEngineDeepFeed.Ipc.v2026 |
| [BasicMatchingEngineFixGateway](basicmatchingenginefixgateway-ipc) | Ipc | [v2026](basicmatchingenginefixgateway-ipc/v2026) | Iex.IexOptions.BasicMatchingEngineFixGateway.Ipc.v2026 |
| [MatchingEngine](matchingengine-ipc) | Ipc | [v2026](matchingengine-ipc/v2026) | Iex.IexOptions.MatchingEngine.Ipc.v2026 |

MatchingEngine Ipc v2026 is the types the routes' own Ipcs share; no route carries it.
