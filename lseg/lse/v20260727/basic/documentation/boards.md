# London Stock Exchange Basic Boards

The simulator makes no change of phase: the phases below are the chart's, as it answers an order in each.

## Venue

| | |
| --- | --- |
| Chart | `Lseg.Lse.Sets.Basic.v20260727.TradingSession` |
| Engine | the venue's engine |
| Internal messaging | `Lseg.Lse.BasicMatchingEngine.Ipc.v2026`, the venue's |
| Orderbooks | 1 |

Its orderbooks: AAL.

What each phase takes of an order, as the chart answers it:

| Phase | New | Replace | Cancel |
| --- | --- | --- | --- |
| Continuous | taken or refused, by condition | taken | taken |
