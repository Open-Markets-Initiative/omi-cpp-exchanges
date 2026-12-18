# Investors Exchange Equities Production Schedule

## Schedule

Each change of phase is made of one board's day, in every orderbook listed on that board, and
is announced on the internal messaging, as is each cross completed, with the price it crossed
at and the shares that traded there. The changes the simulator is generated with ([boards](boards.md) gives each board's chart and
what each phase takes):

| Board | Change | Before startup run turn | Served (seconds after start) |
| --- | --- | --- | --- |
|  | PreOpen | 0 | 0 |
| IexListed | OpeningLockIn | 3 | 27 |
| IexListed | OpeningLockOut | 4 | 29 |
| IexListed | Open | 4 | 30 |
| NonIexListed | Open | 4 | 30 |
| IexListed | Halt | 8 | 120 |
| IexListed | Accept | 9 | 135 |
| IexListed | Resume | 10 | 150 |
| IexListed | PreClose | 14 | 240 |
| IexListed | ClosingLockOut | 18 | 269 |
| IexListed | Close | 18 | 270 |
| NonIexListed | Close | 18 | 270 |
|  | End | 20 | 300 |

A turn past the run's last is made after it. The startup run asks for each change between its
turns, so it is the same every run; a served venue makes them on the clock.
