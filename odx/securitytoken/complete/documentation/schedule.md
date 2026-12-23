# Odx Security Token Complete Schedule

## Schedule

The engine runs `Odx.OdxSecurityToken.SecurityToken.Complete.TradingSession`. Each change of phase is announced on the internal messaging, and
so is each cross completed, with the price it crossed at and the shares that traded there. The changes the simulator is generated with ([boards](boards.md) gives each board's chart and
what each phase takes):

| Change | Before startup run turn | Served (seconds after start) |
| --- | --- | --- |
| Start | 0 | 0 |
| PreOpen | 1 | 2 |
| NoCancel | 6 | 25 |
| Open | 8 | 30 |
| PreClose | 10 | 35 |
| NoCancel | 15 | 55 |
| Close | 17 | 60 |
| End | 20 | 65 |

A turn past the run's last is made after it. The startup run asks for each change between its
turns, so it is the same every run; a served venue makes them on the clock.

While an auction collects, the day asks the engine what it would cross at, and the engine
answers on the internal messaging with the price, the shares that would pair there, and those
left over and on which side. The startup run asks once a turn; a served venue asks on this
cadence, in seconds:

| Auction | First ask after the collection starts | Then every | Then every, over the last part | Last part |
| --- | --- | --- | --- | --- |
| Opening | 0 | 5 | - | - |
| Closing | 0 | 5 | - | - |

The engine keeps one book and one kind of order, so the price it would cross at is the only
one it has: a feed that publishes several prices for an auction is given that one for each,
which is an approximation.
