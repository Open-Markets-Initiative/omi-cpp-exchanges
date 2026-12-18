# Nasdaq Stock Market Production Schedule

## Schedule

The engine runs `Nasdaq.NsmEquities.Equities.Session.TradingSession`. Each change of phase is announced on the internal messaging, and
so is each cross completed, with the price it crossed at and the shares that traded there. The changes the simulator is generated with ([boards](boards.md) gives each board's chart and
what each phase takes):

| Change | Before startup run turn | Served (seconds after start) |
| --- | --- | --- |
| PreOpen | 0 | 0 |
| Halt | 0 | 0 |
| OpeningLockIn | 2 | 25 |
| OpeningLockOut | 3 | 28 |
| OpeningLate | 4 | 29 |
| Open | 4 | 30 |
| Postpone | 5 | 45 |
| Halt | 5 | 60 |
| Resume | 7 | 85 |
| Quote | 7 | 90 |
| Resume | 8 | 110 |
| Halt | 8 | 120 |
| Quote | 9 | 140 |
| Resume | 10 | 150 |
| PreClose | 14 | 240 |
| ClosingLockOut | 16 | 265 |
| ClosingFreeze | 17 | 268 |
| Close | 18 | 270 |
| ExtendedTradingCloseEnd | 19 | 275 |
| End | 20 | 300 |

A turn past the run's last is made after it. The startup run asks for each change between its
turns, so it is the same every run; a served venue makes them on the clock.

While an auction collects, the day asks the engine what it would cross at, and the engine
answers on the internal messaging with the price, the shares that would pair there, and those
left over and on which side. The startup run asks once a turn; a served venue asks on this
cadence, in seconds:

| Auction | First ask after the collection starts | Then every | Then every, over the last part | Last part |
| --- | --- | --- | --- | --- |
| Opening, early, from OpeningLockIn | 0 | 10 | - | - |
| Opening, from OpeningLockOut | 0 | 1 | - | - |
| Intraday, from Halt (LUDP) | 1 | 1 | - | - |
| Intraday, from Quote | 1 | 1 | - | - |
| Closing, early, from PreClose | 0 | 10 | - | - |
| Closing, from ClosingLockOut | 0 | 1 | - | - |
| Extended, from Close | 5 | 5 | - | - |

A stage "from" a change is asked about from that change, its first ask counted from it, until
the next change that does not go on collecting for its auction; an auction collecting before
its first stage starts is not asked about.

Each security is asked about on its own: a change of one security's day starts or ends the
asking of that security alone, a change of every day each security's, and a security answers
only for the auction asked about - its Ipc's Imbalance Request names both.

Its matching engine model states the Order Imbalance Indicator, so the engine answers with three
prices: what the auction would cross at over its own orders alone (the Far price), over those and
the book trading on (the Near price), and the Current Reference Price the paired and left over
shares are counted at - over the auction's own orders, among the prices at or within the best bid
and offer of the book trading on. A halt's cross answers its one price in all three, and an early
ask is answered with no Far and no Near.
