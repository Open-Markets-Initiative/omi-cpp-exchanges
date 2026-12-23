# London Stock Exchange Basic Rules

## Matching Rules

Beside price and time the engine applies the rules below, each as its matching engine model states it:
where the venue states the rule, the venue's own words, what the engine does of it, and what of that is
the simulator's judgement or not built.

`Lseg.Lse.Equities.Basic.v20260727.MatchingEngine`

**AmendPriority** - MIT201, Table 9, Impact of order modification on order priority

- The venue: A decrease of an order's size has "No impact" on its priority.
- The engine: A replace that only lowers an order's quantity, at the price it rests at, keeps its place (Amend.QuantityDecrease, KeepsPlace). Any other is given as a new order.

**AmendsTotal** - MIT203 21.3, 3.2.2.4; MIT801 22.1, 3000

- The venue: "Invalid order quantity (less than filled quantity)" (MIT801 22.1, 3000), and "Clients may not amend orders that are fully filled" (MIT203 21.3, 3.2.2.4).
- The engine: The quantity an amendment states is the order's new total, what it has executed included: the engine takes off it what the order has executed by the time it makes the amendment, a fill made while the amendment was on its way among it, and refuses one the fills have reached or passed (Amend.StatedQuantity, Total).
