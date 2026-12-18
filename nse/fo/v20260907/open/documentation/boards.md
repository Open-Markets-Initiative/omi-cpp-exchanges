# Nse Futures and Options Boards

The simulator makes no change of phase: the phases below are the chart's, as it answers an order in each.

## Venue

| | |
| --- | --- |
| Chart | `NseIndia.NseFo.FuturesAndOptions.Open.v20260907.TradingSession` |
| Engine | the venue's engine |
| Internal messaging | `NseIndia.NseFo.MatchingEngine.Ipc.v2026.Open`, the venue's |
| Orderbooks | 1 |

Its orderbooks: BANKNIFTY26DEC.

What each phase takes of an order, as the chart answers it:

| Phase | New | Replace | Cancel |
| --- | --- | --- | --- |
| Continuous | taken or refused, by condition | taken or refused, by condition | taken |
