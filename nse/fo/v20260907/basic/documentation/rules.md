# Nse Futures and Options Basic Rules

## Matching Rules

Beside price and time the engine applies the rules below, each as its matching engine model states it:
where the venue states the rule, the venue's own words, what the engine does of it, and what of that is
the simulator's judgement or not built.

`NseIndia.NseFo.FuturesAndOptions.Basic.v20260907.MatchingEngine`

**AmendPriority** - NNF Protocol 9.50, Effect of Modifying the Terms of an Order (on Price/Time Priority)

- The venue: Price: "Changing the order price will always result in the order losing its time priority." Quantity: "The quantity of an order can be reduced any number of times without the order losing its time priority. However, increasing the quantity of an order will always result in the order losing its time priority."
- The engine: A replace that only lowers an order's quantity, at the price it rests at, lowers it where it stands. Any other takes the order out and gives it again as an order entered then, behind every order already at its price.
