# Nasdaq Stock Market Open Boards

The simulator makes no change of phase: the phases below are the chart's, as it answers an order in each.
Each orderbook's facts are in [instruments](instruments.md).

## Venue

| | |
| --- | --- |
| Chart | `Nasdaq.NsmEquities.Equities.Open.TradingSession` |
| Engine | the venue's engine |
| Internal messaging | `Nasdaq.NsmEquities.OpenMatchingEngine.Ipc.v2026`, the venue's |
| Orderbooks | 1 ([instruments](instruments.md#venue)) |

Its orderbooks: ZVZZT.

What each phase takes of an order, as the chart answers it:

| Phase | New | Replace | Cancel |
| --- | --- | --- | --- |
| Continuous | taken or refused, by condition | taken or refused, by condition | taken |
