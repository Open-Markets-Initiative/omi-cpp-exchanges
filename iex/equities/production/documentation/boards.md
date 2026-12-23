# Investors Exchange Equities Production Boards

Each phase of a board's day decides whether an order for one of its orderbooks trades, waits for the next
cross, or is refused; the changes between them are the [schedule](schedule.md).
Each orderbook's facts are in [instruments](instruments.md).

## IexListed

| | |
| --- | --- |
| Chart | `Iex.IexEquities.Equities.Session.TradingSession` |
| Engine | the venue's engine |
| Internal messaging | `Iex.IexEquities.MatchingEngine.Ipc.v2026`, the venue's |
| Orderbooks | 3 ([instruments](instruments.md#iexlisted)) |

Its orderbooks: ZEXIT, ZIEXT, ZXIET.

What each phase takes of an order, as the chart answers it:

| Phase | New | Replace | Cancel |
| --- | --- | --- | --- |
| Closed | refused | refused | taken |
| PreMarket | taken or refused, by condition | taken | taken |
| OpeningLockIn | taken or refused, by condition | taken | taken |
| OpeningLockOut | taken or refused, by condition | taken | taken |
| Continuous | taken or refused, by condition | taken | taken |
| OperationallyHalted | refused | refused | taken |
| Halted | refused | refused | taken |
| HaltAccepting | taken or refused, by condition | taken | taken |
| PreOpenHalted | refused | refused | taken |
| ClosingHalted | refused | refused | taken |
| ClosingHaltAccepting | taken or refused, by condition | taken | taken |
| PostMarketHalted | refused | refused | taken |
| Paused | taken or refused, by condition | taken | taken |
| ClosingAuction | taken or refused, by condition | taken | taken |
| ClosingLockOut | taken or refused, by condition | taken | taken |
| PostMarket | taken or refused, by condition | taken or refused, by condition | taken |

## NonIexListed

| | |
| --- | --- |
| Chart | `Iex.IexEquities.Equities.Session.NonIexListed.TradingSession` |
| Engine | the venue's engine |
| Internal messaging | `Iex.IexEquities.MatchingEngine.Ipc.v2026`, the venue's |
| Orderbooks | 1 ([instruments](instruments.md#noniexlisted)) |

Its orderbooks: ZJZZT.

What each phase takes of an order, as the chart answers it:

| Phase | New | Replace | Cancel |
| --- | --- | --- | --- |
| Closed | refused | refused | taken |
| PreMarket | taken or refused, by condition | taken | taken |
| Continuous | taken or refused, by condition | taken | taken |
| OperationallyHalted | refused | refused | taken |
| Halted | refused | refused | taken |
| PreOpenHalted | refused | refused | taken |
| OpeningDeferred | refused | refused | taken |
| PostMarketHalted | refused | refused | taken |
| PostMarket | taken or refused, by condition | taken or refused, by condition | taken |
