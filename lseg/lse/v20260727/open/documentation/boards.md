# London Stock Exchange Open Boards

Each phase of a board's day decides whether an order for one of its orderbooks trades, waits for the next
cross, or is refused; the changes between them are the [schedule](schedule.md).

## Venue

| | |
| --- | --- |
| Chart | `Lseg.Lse.Sets.Open.v20260727.TradingSession` |
| Engine | the venue's engine |
| Internal messaging | `Lseg.Lse.MatchingEngine.Ipc.v2026`, the venue's |
| Orderbooks | 3 |

Its orderbooks: AAL, MTLN, 3IN.

What each phase takes of an order, as the chart answers it:

| Phase | New | Replace | Cancel |
| --- | --- | --- | --- |
| PreTrading | refused | refused | taken |
| OpeningCall | taken or refused, by condition | taken or refused, by condition | taken |
| OpeningExtended | taken or refused, by condition | taken or refused, by condition | taken |
| OpeningExtendedForMarketOrders | taken or refused, by condition | taken or refused, by condition | taken |
| OpeningExtendedForMarketOrdersAndPrice | taken or refused, by condition | taken or refused, by condition | taken |
| Regular | taken or refused, by condition | taken or refused, by condition | taken |
| Aesp | taken or refused, by condition | taken or refused, by condition | taken |
| ClosingCall | taken or refused, by condition | taken or refused, by condition | taken |
| ClosingExtended | taken or refused, by condition | taken or refused, by condition | taken |
| ClosingExtendedAgain | taken or refused, by condition | taken or refused, by condition | taken |
| ClosingExtendedForMarketOrders | taken or refused, by condition | taken or refused, by condition | taken |
| ClosingExtendedForMarketOrdersAndPrice | taken or refused, by condition | taken or refused, by condition | taken |
| ClosingExtendedForMarketOrdersAndPriceAgain | taken or refused, by condition | taken or refused, by condition | taken |
| DelayedCrossing | taken or refused, by condition | taken or refused, by condition | taken |
| Crossing | taken or refused, by condition | taken or refused, by condition | taken |
| PostClose | refused | refused | taken |
| Closed | refused | refused | taken |
