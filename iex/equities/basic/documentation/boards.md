# Investors Exchange Equities Basic Boards

The simulator makes no change of phase: the phases below are the chart's, as it answers an order in each.

## Venue

| | |
| --- | --- |
| Chart | `Iex.IexEquities.Equities.Basic.TradingSession` |
| Engine | the venue's engine |
| Internal messaging | `Iex.IexEquities.BasicMatchingEngine.Ipc.v2026`, the venue's |
| Orderbooks | 1 |

Its orderbooks: ZIEXT.

What each phase takes of an order, as the chart answers it:

| Phase | New | Replace | Cancel |
| --- | --- | --- | --- |
| Continuous | taken | taken | taken |
