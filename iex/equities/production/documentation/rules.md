# Investors Exchange Equities Production Rules

## Matching Rules

Beside price and time the engine applies the rules below, each as its matching engine model states it:
where the venue states the rule, the venue's own words, what the engine does of it, and what of that is
the simulator's judgement or not built.

`Iex.IexEquities.Equities.MatchingEngine`

**Pegged** - Investors Exchange Rule Book (2026-10-29), Rule 11.190(b)(3), (9), (13) and (18), pp. 201, 204, 208 and 213

- The venue: A Midpoint Peg Order is "A pegged order that upon entry and when posting to the Order Book, the price of the order is automatically adjusted by the System to be equal to and ranked at the less aggressive of the Midpoint Price or the order's limit price, if any." (Rule 11.190(b)(9))
- The venue: An Offset Peg Order is priced at "the less aggressive of the primary quote (i.e. the NBB for buy orders and NBO for sell orders) plus or minus an offset amount or the order's limit price, if any" (Rule 11.190(b)(13)); a Market Peg Order at "the less aggressive of the contra-side primary quote (i.e., the NBO for buy orders and NBB for sell orders) minus (plus) an offset amount for buy (sell) orders, if any, or the order's limit price, if any" (Rule 11.190(b)(18)).
- The venue: "Note that pegged orders must be non-displayed." (Rule 11.190(b)(3)(A))
- The engine: A pegged order is never shown. A Midpoint Peg rests at the midpoint of the best bid and offer the book shows, no further than its limit - a midpoint between two prices taken at the price away from the other side, a buy's below and a sell's above; an Offset Peg at the best price on its own side, and a Market Peg at the best on the other, each moved by its PegDifference and neither beyond the other side's best. One with nothing to follow waits out of the book, and goes where it is never to rest. As each order arrives, every pegged order the quote has moved posts again at its new price, behind what rests there.
- Judgement: The NBBO is the book's own best shown bid and offer: the simulator has no other market.
- Judgement: A pegged order follows the quote as each order arrives, not as the quote changes otherwise.
- Not built: The Primary, Discretionary, Corporate Discretionary and Market Maker pegs: an order for one is refused as of a type the engine has not.

**PegRoundedToIncrement** - IEX FIX Specification v2.91, PegDifference (211), pp. 36 and 39; IEX Offset Peg Order; IEX Market Peg Order

- The venue: "If the resultant peg calculation creates an impermissible Minimum Price Variant (MPV), the peg calculation will be rounded down for buys and up for sells." (PegDifference (211), of the Offset Peg, p. 36, and of the Market Peg, p. 39)
- The engine: An Offset or Market Peg whose side's best price and PegDifference fall between two increments of the range they are in (the engine model's Increments) is priced at the increment below for a buy and above for a sell, before it is held to the other side's best and to its limit. A Midpoint Peg is not rounded: its midpoint may fall between two increments.

**Hidden** - Investors Exchange Rule Book (2026-10-29), Rule 11.190(b)(3), p. 200; Rule 11.220(a)(1), p. 235

- The venue: A Non-Displayed Order is "An order for which no portion is displayed on the Exchange." (Rule 11.190(b)(3))
- The venue: "Displayed orders and displayed portions of orders will have precedence over non-displayed orders"; "The System shall rank equally priced trading interest with the same display within the System in time priority." (Rule 11.220(a)(1)(B), (C))
- The engine: An order the book does not show - a limit order whose MaxFloor is 0, and every pegged order - rests and trades unseen, behind every shown order at its price and in time order among the unseen.
- Not built: Reserve orders, a displayed portion with the rest non-displayed (Rule 11.190(b)(2)): a MaxFloor above 0 is not carried.

**Expiring** - Investors Exchange Rule Book (2026-10-29), Rule 11.190(c)(6), p. 216; IEX FIX Specification v2.91, ExpireTime (126), p. 12

- The venue: Orders marked GTT "may trade or route during System Hours and expire at the earlier of the User specified expire time or the end of the Post-Market Session." (Rule 11.190(c)(6))
- The venue: ExpireTime: "Required for GTT orders. Must be today's date with a valid value within the remaining trading time." (FIX Specification v2.91)
- The engine: A GTT order expires by its own ExpireTime: once the venue's time, which its day hands the engine, has reached it, it leaves the book and its owner is told. One whose ExpireTime has already come, or that states none, is refused for its time in force.
- Judgement: The venue's time reaches the engine a tick of its day's clock at a time, so an order expires up to a tick late. One whose ExpireTime is not today is refused (ExpireTimeNotTodayRefused). NOT BUILT: one whose ExpireTime is past the end of System Hours is taken, and expires when System Hours end - the engine is handed no end of the day's System Hours ahead of it.

**Instructed** - Investors Exchange Rule Book (2026-10-29), Rule 11.190(b)(6), p. 201; IEX FIX Specification v2.91, ExecInst (18) and Appendix E

- The venue: An IEX Only Order is "An order that is to be ranked and executed on the Exchange pursuant to IEX Rule 11.220 and IEX Rule 11.230(a)(1) or canceled, without routing away to an away trading center." (Rule 11.190(b)(6))
- The engine: An order's instruction says how it is handled beside its type: IEX Only, Router, ISO, Trade-At ISO or Discretionary Limit, each taken only where the day's phase takes it, and the day may take every order of one instruction out as its hours end. Whatever its instruction, an order trades on the book as an IEX Only order does.
- Judgement: The simulator is IEX alone, with no away market and no quote of another venue's: a Router order is never routed, an ISO and a Trade-At ISO trade as IEX Only orders do, and a Discretionary Limit order does not step back while the quote is unstable.
- Not built: Routing to away trading centers (Rule 11.230); the price sliding of an IEX Only order posting to the Order Book (Rule 11.190(h)); the quote instability of a Discretionary Limit order (Rule 11.190(g)).

**CrossOnly** - Investors Exchange Rule Book (2026-10-29), Rule 11.350(a)(20), (21), (24) and (25), pp. 283-284; Rule 11.350(c)(3)(A) and (d)(3)(A), pp. 292 and 294

- The venue: A "Limit-On-Close" or "LOC" order is "a limit order that specifically requests execution at the IEX Official Closing Price and is designated for execution in the Closing Auction" (Rule 11.350(a)(20)), and a "Limit-On-Open" or "LOO" order "a limit order that specifically requests execution at the IEX Official Opening Price" (Rule 11.350(a)(21)); MOC and MOO orders are the market orders of each (Rule 11.350(a)(24), (25)).
- The venue: "LOO, MOO, and market orders that are not fully executed at the conclusion of the Opening Auction will be canceled immediately after the Opening Auction match." (Rule 11.350(c)(3)(A)) "LOC, MOC, and pegged orders, as well as limit orders with a TIF of DAY that are not fully executed at the conclusion of the Closing Auction will be canceled immediately after the Closing Auction match" (Rule 11.350(d)(3)(A)).
- The engine: An order for one cross alone - At the Opening (TimeInForce 2) or At the Close (TimeInForce 7) - waits aside, unseen and trading with nothing, until that cross collects; it then joins the cross, and what is left of it once the cross completes is eliminated, its owner told. The Opening and the Closing Cross are each done for the day once completed.
- Not built: The Halt Auction's own orders are not checked. An auction order's refusal as a pegged order is the rule PeggedAuctionOrdersRefused.

**MinimumQuantity** - Investors Exchange Rule Book (2026-10-29), Rule 11.190(b)(11), pp. 206-207

- The venue: A Minimum Quantity Order is "A non-displayed, non-routable order which must have at least the minimum indicated share size satisfied in order to execute." (Rule 11.190(b)(11))
- The venue: "If marked Composite, it executes against all willing resting orders of any size, provided that the aggregate execution size is equal to or greater than its effective minimum quantity." "MQTY are not eligible to participate in the Opening Process pursuant to IEX Rule 11.231." (Rule 11.190(b)(11)(G)(iii)(a), (F))
- The engine: An order names the fewest shares it trades as its MinQty. As it arrives it executes only where at least that many rest within its price, counting every resting order it is not too small for, against several orders together; otherwise it posts unseen at its price, or a tick short of the best price on the other side where its price would cross it. Once posted it trades only with an order of at least its minimum, and once fewer shares are left of it than its minimum, what is left is its minimum. It is never shown; one entered to be shown is taken as IOC. It takes no part in a cross: it is set aside while the cross is made, and rejoins behind what rests at its price.
- Judgement: Every Minimum Quantity order is taken as marked Composite, the one of the rule's methods that executes against several resting orders together.
- Not built: MinExec with Cancel Remaining and MinExec with AON Remaining (MinQtyInstruction, Rule 11.190(b)(11)(G)); and the refusal of a displayed order with a MinQty, which the engine takes as IOC instead.

**EffectiveMinimumQuantity** - Investors Exchange Rule Book (2026-10-29), Rule 11.190(b)(11), pp. 206-207

- The venue: "Upon order entry or order amendment by the User the "effective minimum quantity" of an order is equal to the lesser of the submitted minimum quantity or the total share size of the order." (Rule 11.190(b)(11))
- The engine: An order's minimum, as it is entered or replaced, is the lesser of the minimum it states and its own size, so an order stating more than its size trades with as much as its size.

**SelfMatchPrevention** - Investors Exchange Rule Book (2026-10-29), Rule 11.190(e), p. 217; IEX FIX Specification v2.91, Anti-Internalization Qualifiers (7928), pp. 11-12

- The venue: "Any active order that is part of the same AIQ group will be prevented from executing against a resting opposite side order that is part of the same AIQ group. The AIQ modifier on the order with the newer timestamp will control the interaction between the two orders in an AIQ group." (Rule 11.190(e))
- The venue: "If the newer order is marked or designated with the CN AIQ modifier, then the newer order will be cancelled back to the originating User. The older order will remain on the Order Book." "If the newer order is marked or designated with the CB AIQ modifier, then the entire size of both orders will be cancelled back to the originating User." (Rule 11.190(e)(2)(B), (C))
- The venue: "If the newer order is marked or designated with the CO AIQ modifier, then the older order will be canceled back to the originating User." "If the orders are not equivalent in size, then the smaller of the two orders will be cancelled back to the originating User and the larger order will remain on or post to the Order Book." (Rule 11.190(e)(2)(A), (D))
- The engine: Two orders of one group, each stating a modifier, do not trade with each other. The arriving order's modifier says what is done of them: Cancel Newest cancels the arriving order, Cancel Oldest the resting one, the arriving one trading on and posting what is left, Cancel Both both, and Cancel Smallest the smaller - both where they are equal. Each canceled order is told what would have traded, at what price and against which order. Nothing is prevented in a cross.
- Judgement: The group is the one the Ipc carries; who an order's owner is - its port, at the level the port is set at - is the order entry's to say.
- Not built: Decrement Larger (DLO), which lowers the larger order by the smaller's size: an order stating it is taken as stating Cancel Smallest.

**LoweredKeepsPlace** - Investors Exchange Rule Book (2026-11-27), Rule 11.220(a)(1)(C) and (a)(3), pp. 235-236

- The venue: "In the event that an order is decremented by the User by means of a Cancel/Replace pursuant to IEX Rule 11.190(d) the order will not receive a new timestamp except for routable orders queued for the Opening Process in accordance with paragraph (2)(A)(ii)." (Rule 11.220(a)(3))
- The venue: "Orders maintain their time priority once booked until one of the following occur, at which time the order will receive a new timestamp: (i) Order is incremented by the User by means of a Cancel/Replace pursuant to IEX Rule 11.190(d). (ii) Order is re-priced by the User by means of a Cancel/Replace pursuant to IEX Rule 11.190(d). (iii) Minimum Quantity is amended by the User by means of a Cancel/Replace pursuant to IEX Rule 11.190(d)." (Rule 11.220(a)(1)(C))
- The engine: A replace that only lowers a resting order's quantity, at the price it rests at and naming the minimum it named, keeps the order's place in time and its id (the selection Amend.QuantityDecrease KeepsPlace); its owner is told it is replaced. A replace raising the quantity, changing the price or amending the minimum takes the order out and gives the replacement a new place, as any other replace.
- Not built: A pegged order lowered, and an order queued for the Opening Auction lowered before the open: each is given a new place, as the engine takes them out to replace them.

**PeggedAuctionOrdersRefused** - IEX FIX Specification v2.91, OrdType (40), p. 7; IEX Auction Process Specification v1.20, p. 17

- The venue: "At the open and At the close orders (59=2,7) with 40=P will be rejected upon receipt." (FIX Specification v2.91, p. 7)
- The venue: "In addition, On-Open or On-Close orders with OrdType(40) = P will be rejected." (Auction Process Specification, p. 17)
- The engine: A pegged order for the Opening or the Closing Auction alone is refused for its type, in every phase that takes orders, before it would wait for its cross.

**PeggedOutsideRegularSessionRefused** - IEX FIX Specification v3.12, Appendix E: TIF Matrix, p. 113; Investors Exchange Rule Book (2026-11-27), Rule 11.190(a)(3)(E)(iii)

- The venue: In the TIF Matrix every pegged order (40=P) of the Pre-Market Session is Reject but a DAY one (59=0), which is "Queue until Open", and every pegged order of the Post-Market Session is Reject. (FIX Specification v3.12, Appendix E, p. 113)
- The venue: "any pegged order that is marked with a TIF other than DAY will be rejected when submitted to the System during the Pre-Market Session." (Rule 11.190(b)(19)(F), as Rule 11.190(a)(3)(E)(iii) provides)
- The engine: A pegged order entered before the Regular Market Session - in the Pre-Market Session or either Opening Auction lock - is refused for its type unless it is DAY, which is queued until the open; one entered in the Post-Market Session is refused for its type, whatever its time in force.

**MinQtyDayMarketPreMarketRefused** - IEX FIX Specification v3.12, Market, MinQty (110), p. 28

- The venue: "Not compatible with 59=0 when submitted during the Pre-Market Session" (FIX Specification v3.12, Market, MinQty (110), p. 28)
- Judgement: IEX ties no reject reason to it; it is refused for its time in force, which the gateway answers OrderInvalidInCurrentMarketSession.
- The engine: A DAY market order naming a minimum quantity, entered before the Regular Market Session - in the Pre-Market Session or either Opening Auction lock - is refused for its time in force; one naming none is queued for the Opening Auction as before.

**ExpireTimeNotTodayRefused** - IEX FIX Specification v3.12, ExpireTime (126), p. 13

- The venue: ExpireTime: "Required for GTT orders. Must be today's date with a valid value within the remaining trading time." (FIX Specification v3.12, p. 13)
- Judgement: Today is the date of the venue's time now in its zone, Eastern Time ("all times are Eastern Time", FIX Specification v3.12, p. 3), and an ExpireTime's date is read there too. IEX ties no reject reason to it; it is refused for its time in force, as one whose ExpireTime has come is.
- The engine: A GTT order whose ExpireTime falls on another date than the venue's time now is refused for its time in force, in every phase that takes orders.

**OffsetPegNeverImmediate** - Investors Exchange Rule Book (2026-11-27), Rule 11.190(a)(3)(A); IEX FIX Specification v2.91, revision 2.90

- The venue: "Offset Peg orders may not have a TIF of IOC or FOK." (Rule 11.190(a)(3)(A))
- The venue: "Updated Order Transaction Fix Tags to note that O-Peg orders cannot be submitted with TIF of IOC or FOK (59)" (FIX Specification v2.91, revision history, 2.90)
- The engine: An Offset Peg - one following the best price on its own side - entered IOC or FOK is refused for its time in force, in every phase that takes orders, on a security IEX lists and on one another exchange lists alike.

**NonIexListedAuctionOrdersRefused** - IEX FIX Specification v2.91, TimeInForce (59), p. 9; IEX Auction Process Specification v1.20, p. 3

- The venue: "[2,7]=At the open, At the close orders submitted for non-IEX-listed securities will be rejected upon receipt." (FIX Specification v2.91, p. 9)
- The venue: "On-Open and On-Close orders submitted for non-IEX-listed securities will be rejected." (Auction Process Specification, p. 3)
- The engine: On a security another exchange lists, an order for the Opening or the Closing Auction alone is refused for its cross, in every phase that takes orders: IEX holds no auction for one.

**NonIexListedPreMarketMarketOrdersRefused** - Investors Exchange Rule Book (2026-11-27), Rule 11.190(a)(2)(E)(iii); IEX FIX Specification v2.91, pp. 9 and 22

- The venue: "Market orders marked DAY submitted before the open of the Regular Market Session are rejected for non-IEX-listed securities, but will be queued by the System until the Opening Auction (or Halt Auction, as applicable) for IEX-listed securities pursuant to IEX Rule 11.350" (Rule 11.190(a)(2)(E)(iii))
- The engine: On a security another exchange lists, a market order entered before the Regular Market Session is refused for its type, a DAY one too; on an IEX-listed one a DAY market order is queued for the Opening Auction.

**MinimumPriceVariation** - Investors Exchange Rule Book (2026-11-27), Rule 11.210; IEX FIX Specification v2.91, Price (44), p. 8

- The venue: "The MPV for orders entered into the System shall be $0.01 for orders priced $1.00 or greater, and $0.0001 for orders priced below $1.00."
- The engine: An order whose price is no multiple of the increment of the range it falls in - the engine model's Increments - is refused for its price, in every phase that takes orders. A market order states no price to hold to one.
- Not built: The $0.005 increment Rule 612 has given, since 2025-11-03, to a stock whose time-weighted average quoted spread was at most $0.015: which stocks those are is not measured here.

**HaltAuctionShownOnly** - IEX Auction Process Specification v1.20, Ineligible Orders, p. 3; Halt Auction Book, pp. 3-4; Pegged Orders, p. 22

- The venue: "Pegged orders are not eligible for the Opening/IPO/Halt/Volatility Auction. Non-displayed interest resting on the continuous order book at the time of a halt/pause dissemination are not eligible for the Halt/Volatility Auction." (p. 3)
- The venue: "Displayed portions of limit orders on the Continuous Book at the time of the halt dissemination." (Halt Auction Book, p. 4)
- The engine: The Halt Auction leaves out every order resting unseen on the Continuous Book as the security halted - its non-displayed orders, pegged ones among them - which rejoin the book once the auction is done; what the Order Acceptance Period collected and the displayed orders that rested through the halt take part.
- Not built: The IEX Auction Information published while halted is not checked to leave them out of its prices. A rejoining order goes behind what rests at its price.

**HaltOrderAcceptancePeriod** - IEX Auction Process Specification v1.20, Order Acceptance Period and Display Only Period, p. 10

- The venue: "No orders will be accepted for an IPO/Halt Auction until the start of the Order Acceptance Period. Orders entered during the Order Acceptance Period can be canceled until the auction match begins."
- The venue: "Halt Auction: 5 minutes prior to the scheduled auction match"
- The venue: "Note that limit orders marked IOC or FOK and market orders received during a Halt Auction Order Acceptance Period are accepted and are not canceled until they have been processed in the auction or they have been explicitly canceled by the User. Such orders that are not filled in the auction will be canceled at the conclusion of the auction." (p. 20)
- The engine: A halted IEX-listed security starts in its Display Only Period, refusing every new order and replacement as halted and taking cancels; the day asks for its Order Acceptance Period (Request.Phase.Accept, before the resumption), announced and published on TOPS, DEEP and DEEP+ as Trading Status O, from which it collects for the Halt Auction - IOC and FOK orders too, what the auction does not fill of them canceled as it concludes. Without this rule the step drops: the halt refuses orders until it resumes, and its auction crosses what rested shown as it halted.
- Not built: The Order Acceptance Period's extensions (unmatched market shares, volatility) and its immediate start after a Market-Wide Circuit Breaker; the schedule asks for it at a fixed time before the resumption, not five minutes before a scheduled match.

**HaltRoutableOrdersRefused** - IEX Auction Process Specification v1.20, Routable Orders, p. 22

- The venue: "Routable orders are rejected during the Order Acceptance Period."
- The engine: A routable order (ExecInst u, and r, s, t taken as u) entered in the Order Acceptance Period is refused as halted.
- Judgement: IEX names no reject reason for it; the security is still halted, so it is refused as any order in the halt is, FIX Text SymbolHalted.

**ShortSaleTest** - Investors Exchange Rule Book (2026-11-27), Rule 11.290(b)-(d), pp. 266-267, and Rule 11.190(h)(4), pp. 231-232; Rule 201 of Regulation SHO

- The venue: "All sell orders entered into the Exchange must be marked long, short, or short exempt." (Rule 11.290)
- The venue: "The System shall not execute, route to an away trading center, or display a short sale order not marked short exempt with respect to a covered security at a price that is less than or equal to the current national best bid if the price of that security decreases by 10% or more, as determined by the listing market for the covered security, from the covered security's closing price on the listing market as of the end of the Regular Market Session on the prior day (the "Trigger Price")." (Rule 11.290(b))
- The venue: "A short sale order not marked short exempt that, at the time of entry, could not be executed or displayed in compliance with Rule 201 of Regulation SHO will be repriced and ranked by the System on the Order Book at a price equal to one MPV above the current NBB (the "Permitted Price")." (Rule 11.190(h)(4)(C))
- The venue: "During a Short Sale Period, orders marked "short exempt" will not be subject to short sale price sliding." (Rule 11.190(h)(4)(E))
- The engine: A sell's Side says whether it is a short sale (5) or one exempt (6). While its security is under the test a short sale priced at or below the best bid the book shows, or unpriced, is priced one increment of the engine model's Increments above it before it is taken; one exempt is held to nothing. A trade at or below the declaration's ShortSaleTrigger - its percent under the security's reference - puts the security under the test for the rest of the day, said once in a Price Test, which TOPS, DEEP and DEEP+ publish as a Short Sale Price Test Status of 1.
- Judgement: The national best bid is the book's own best shown bid, and the prior day's closing price the security's declared reference, its adjusted prior close: the simulator has no other market and keeps no prior day.
- Judgement: For a security IEX does not list the test is "triggered by the listing market" (Rule 11.290(d)); the engine puts it under the test by its own trades, as it does one IEX lists: the simulator has no listing market's word of it.
- Not built: Re-pricing a resting short sale as the NBB declines, and re-pricing with a new timestamp a non-displayed one the NBB would lock or cross (Rule 11.190(h)(4)(C)): a short sale is priced as it is entered only.
- Not built: "The System will not calculate the Trigger Price of a covered security outside of the Regular Market Session" (Rule 11.290(c)(1)): a trade in any session puts its security under the test. The test's lasting "until the close of the Post-Market Session on the next trading day" (Rule 11.290(d)): the day's start says whether a security starts under it.
- Not built: Short sales in an auction match (Rule 11.350(g)(1)(A)): a short sale in a cross is taken as any sell.

**OperationalHalt** - Investors Exchange Rule Book (2026-11-27), Rule 11.280(d); IEX TOPS Specification v1.66, Operational Halt Status Message, p. 12

- The venue: "The Exchange may declare an Operational Halt for any security trading on the Exchange: (A) if it is experiencing Extraordinary Market Activity on the Exchange; or (B) when otherwise necessary to maintain a fair and orderly market or in the public interest." (Rule 11.280(d)(1))
- The venue: "While a security is subject to an Operational Halt pursuant to this Rule the Exchange will not accept orders, and all orders resting on the Order Book will be unavailable for trading or re-sweep during the Operational Halt, but will be available for cancelation by the submitting User." (Rule 11.280(d)(2))
- The venue: "The Exchange may suspend trading of one or more securities on IEX for operational reasons and indicates such operational halt using the Operational Halt Status Message." (TOPS v1.66, p. 12)
- The engine: A security in continuous trading asked to halt for operational reasons (Request.Phase.OperationalHalt, the operator's Make Change) refuses every new order and replacement as halted and takes cancels; its resting orders trade nothing. The halt and its lifting (Request.Phase.OperationalResume) are announced and published on TOPS, DEEP and DEEP+ as Operational Halt Status O and N; the Trading Status is left as it stood.
- Judgement: Trading resumes continuously with no auction: IEX states none for an operational halt, and nothing entered while halted can have crossed the book (INFERRED).
- Not built: An operational halt asked outside continuous trading (the Pre-Market Session, an auction's lock-in, a regulatory halt) or lasting into the Closing Auction Lock-in Time or the close; a snapshot (DEEP SNAP, TOPS SNAP) saying a halt in progress; the notice to the SIP and other Plan participants (Rule 11.280(d)(3)(C)).

**PriceBand** - Investors Exchange Rule Book (2026-11-27), Rule 11.280(b)(1)(A)(i)(d)-(e), pp. 263-264; the Plan to Address Extraordinary Market Volatility (20th Amendment), Sections V(A)-(B), pp. 8-10, and Appendix A, pp. 17-18 (OmiDocuments LuldPlan/Plan); Rule 11.190(h)(5), p. 233, and Rule 11.210(a), p. 234; the Annual Report for 2025 of the Operating Committee of the Plan (submitted 2026-05-05, luldplan.com), p. 4

- The venue: "The System shall not display or execute buy (sell) interest above (below) the Upper (Lower) Price Bands, unless such interest is specifically exempted under the LULD Plan." (Rule 11.280(b)(1)(A)(i)(d))
- The venue: "The System will only execute Market Orders or orders with a TIF of IOC or FOK at or within the Price Bands." (Rule 11.280(b)(1)(A)(i)(e)(1))
- The venue: "If re-pricing is permitted based on a User's instructions, displayable incoming limit-priced interest to buy (sell) that is priced above (below) the Upper (Lower) Price Band shall be re-priced to the Upper (Lower) Price Band." (Rule 11.280(b)(1)(A)(i)(e)(2)(A))
- The venue: "Incoming limit-priced interest that is non-displayable will be cancelled by the System if such interest to buy (sell) is priced above (below) the Upper (Lower) Price Band. Resting, non-displayed limit priced interest will be cancelled if such interest to buy (sell) is priced above (below) the Upper (Lower) Price Band (i.e., aggressively priced through the applicable Price band) or if such interest is priced below (above) the Lower (Upper) Price Band (i.e., non-aggressively priced outside of the applicable Price Band)." (Rule 11.280(b)(1)(A)(i)(e)(2)(B))
- The venue: "The Price Bands shall be based on a Reference Price for each NMS Stock that equals the arithmetic mean price of Eligible Reported Transactions for the NMS stock over the immediately preceding five-minute period" (Plan, Section V(A)(1))
- The venue: "When the Pro-Forma Reference Price has moved by 1% or more from the Reference Price currently in effect, the Pro-Forma Reference Price shall become the Reference Price, and the Processor shall disseminate new Price Bands based on the new Reference Price; provided, however, that each new Reference Price shall remain in effect for at least 30 seconds." (Plan, Section V(A)(2))
- The venue: "The Price Bands are calculated by multiplying the current Reference Price by the applicable Percentage Parameter, and then adding or subtracting that value from the Reference Price and rounding to the nearest penny" (Plan Operating Committee, Annual Report for 2025, p. 4)
- The venue: "An order that would post to the Order Book with a limit price more aggressive than the applicable Upper Price Band (for buy orders) or Lower Price Band (for sell orders) will be posted, and displayed if applicable, at the Price Band." (Rule 11.190(h)(5))
- The engine: While its day runs the Regular Market Session (Send.Band.Start at the open and as it resumes, Send.Band.Stop as it halts and at the close), a book keeps the Limit Up-Limit Down price bands about a reference price worked out from its own trades (the selection Trade.PriceBandSource OwnTrades), the Percentage Parameter chosen by its listing's LULD tier and its Adjusted POC Price. A market, IOC or FOK order trades only within the bands. A shown limit order priced beyond a band trades within them and the rest of it is posted at the band, or at the nearest price within it that Rule 11.210's increments permit; a limit order not shown is canceled as it arrives, untraded (Enter.BeyondPriceBand Reprice). As the reference moves, every order resting beyond a band is canceled, and every one not shown left outside the bands the other way.
- Judgement: The book's own trades stand in for the consolidated tape's Eligible Reported Transactions, as its own best bid and offer stand in for the NBBO (the user's ruling, 2026-12-10): every fill is one, an auction's each at its price. The first trade once the bands start is the first reference: the opening or reopening price, where the auction crossed.
- Judgement: The reference is worked out as each order arrives and at each tick of the day's clock, not continuously, so it may move up to a tick late; the mean is rounded to a whole price unit.
- Judgement: Each band is the Percentage Parameter of the reference rounded to the nearest penny, as the Plan's Operating Committee says the Plan's bands are; neither the Plan's own text nor IEX's rules say how they are rounded (2026-12-14). Half a penny goes up, a reference below $1.00 is rounded no finer, and a band the rounding would carry past a reference of less than a penny stays at that reference: no document says.
- Judgement: An Operational Halt (Rule 11.280(d)) is IEX's own, not a Regulatory Halt, so the bands run on through it: the day sends no Send.Band.Stop there, and the book, trading nothing while halted, keeps its reference until it trades again.
- Not built: The re-pricing of resting, displayed limit-priced interest as the bands move (IEX FIX Restated, ExecType D, ExecRestatementReason 3): an order the bands move past is canceled instead.
- Judgement: An order posted at a band stays there as the band widens: "All other displayed limit interest repriced pursuant to this paragraph (e) will remain at its new price unless the Price Bands move such that the price of resting limit-priced interest to buy (sell) would again be above (below) the Upper (Lower) Price Band" (Rule 11.280(b)(1)(A)(i)(e)(2)(A)), the rule of the LULD mechanism itself. Rule 11.190(h)(5) conflicts: "In the event the Band Price changes such that an order subject to Limit Up-Limit Down Price Constraint would no longer be more aggressive than the Band Price, the order will be re-priced to the most aggressive allowable price and receive a new timestamp." It is not followed (2026-12-16).
- Not built: The User's instruction not to use the re-pricing process, as a port's participants option; a reserve quantity; the doubled Percentage Parameters from 3:35 to 4:00 (Plan, Section V(A)(1)); a pegged order pegged to the band (a pegged order priced beyond one is canceled as one not shown); and bands for a security another exchange lists, of which IEX's store states no tier and no close.
- Not built: A reference worked out from earlier trades where the opening or reopening price comes late: "If the Opening Price on the Primary Listing Exchange in an NMS Stock does not occur within five minutes after the start of Regular Trading Hours, the first Reference Price for a trading day shall be the arithmetic mean price of Eligible Reported Transactions for the NMS Stock over the preceding five minute time period" (Plan, Section V(B)(2)), and "If such Opening or Reopening Price has not occurred within five minutes after the end of the Regulatory Halt, the Reference Price shall be equal to the arithmetic mean price of Eligible Reported Transactions for the NMS Stock over the preceding five minute time period" (Plan, Section V(C)(2)): the book's first trade once the bands start is its first reference, however late it comes.

**LimitState** - The Plan to Address Extraordinary Market Volatility (20th Amendment), Section VI(B), pp. 12-13, and Section VII(A)(1), p. 13 (OmiDocuments LuldPlan/Plan)

- The venue: "All trading for an NMS Stock shall immediately enter a Limit State if the National Best Offer equals the Lower Price Band and does not cross the National Best Bid, or the National Best Bid equals the Upper Price Band and does not cross the National Best Offer." (Section VI(B)(1))
- The venue: "At this point, the Processor shall cease calculating and disseminating updated Reference Prices and Price Bands for the NMS Stock until either trading exits the Limit State or trading resumes with an opening or re-opening as provided in Section V." (Section VI(B)(2))
- The venue: "Trading for an NMS Stock shall exit a Limit State if, within 15 seconds of entering the Limit State, the entire size of all Limit State Quotations are executed or cancelled." (Section VI(B)(3))
- The venue: "If trading for an NMS Stock exits a Limit State within 15 seconds of entry, the Processor shall immediately calculate and disseminate updated Price Bands based on a Reference Price that equals the arithmetic mean price of Eligible Reported Transactions for the NMS Stock over the immediately preceding five-minute period (including the period of the Limit State)." (Section VI(B)(4))
- The engine: While a book keeps its price bands (the rule PriceBand), it is in a Limit State where its best shown bid stands at the upper band and does not cross its best shown offer, or its best shown offer at the lower and does not cross its best shown bid. Its reference and its bands stand while that lasts. Where it no longer does, the bands are worked out again at once from the trades in the window, whatever their hold and their move. One that has lasted fifteen seconds is told to the day, which pauses trading (the rule VolatilityAuction).
- Judgement: IEX's own best shown bid and offer stand in for the National Best Bid and Offer, as its own trades stand in for the consolidated tape's in the rule PriceBand (the user's ruling, 2026-12-10): a Limit State another market's quotes would start is not found. One side alone is enough: with no offer shown, a bid at the upper band crosses none.
- Judgement: It ends where no shown order is left at the band, whichever orders stood there as it started: the Plan ends it as the size of the Limit State Quotations is executed or canceled, and says nothing of orders that join them.
- Judgement: It is asked as the venue's time moves on, each message and each tick of the day's clock, so it is entered at the time of the message that brought it about, and its end and its fifteen seconds are found up to a tick late.
- Not built: The Straddle State, a best price beyond a band the other way, for which a pause is the primary market's to judge (Section VII(A)(2)); no IEX document read says when it would.

**VolatilityAuction** - Investors Exchange Rule Book (2026-11-27), Rule 11.350(f), pp. 300-304, and (a)(31)-(32), pp. 287-288; IEX Auction Process Specification v1.20, pp. 10, 24-26; TOPS v1.66, pp. 10-11; the Plan, Sections V(C)(1), VII(A)(1) and VII(B)(1)

- The venue: "If trading for an NMS Stock does not exit a Limit State within 15 seconds of entry during Regular Trading Hours, then the Primary Listing Exchange shall declare a Trading Pause for such NMS Stock and shall notify the Processor." (Plan, Section VII(A)(1))
- The venue: "The Volatility Auction is used to re-open an IEX-listed security after such security is subject to an LULD trading pause pursuant to IEX Rule 11.280." (Rule 11.350(f))
- The venue: "Auction Eligible Orders may be submitted to the Exchange at the beginning of the five (5) minute Order Acceptance Period for participation in a Volatility Auction." (Rule 11.350(f)(1)(A))
- The venue: "If the Volatility Auction Collar Reference Price is the Lower (Upper) Price Band, the initial lower (upper) threshold of the Volatility Auction Collar is 5% less (greater) than the Volatility Auction Collar Reference Price, rounded to the nearest passive MPV, and the upper (lower) threshold of the Volatility Auction Collar is the Upper (Lower) Price Band" (Rule 11.350(a)(31)(A))
- The venue: "Automatically for five (5) minutes when the Indicative Clearing Price, at the time of the auction match, is an Impermissible Price. Upon extension, the Volatility Auction Collar will be expanded in the direction of the Impermissible Price" (Rule 11.350(f)(2)(C)(ii))
- The venue: "Automatically for five (5) minutes when the Indicative Clearing Price differs by the greater of five percent (5%) or fifty cents ($0.50) from any of the previous fifteen (15) Indicative Clearing Price disseminations at the time of the auction match" (Rule 11.350(f)(2)(C)(i))
- The venue: "The Exchange shall attempt to conduct a Volatility Auction every one (1) second during the course of each Additional Extension Period." (Rule 11.350(f)(2)(D))
- The venue: "If there is insufficient trading interest in the System to execute the Volatility Auction for that security, no Volatility Auction will occur, and the security will be released for trading" (Rule 11.350(f)(2)(E))
- The venue: "Trading paused and Order Acceptance Period on IEX (IEX-listed securities only)" (TOPS v1.66, Trading Status P, p. 10)
- The venue: "IEX disseminates IEX Auction Information every one second between the Lock-in Time and the auction match for the Opening/Closing Auction, and during the Display Only Period for IPO/Halt/Volatility Auction." (Auction Process Specification, p. 10)
- The engine: An IEX-listed security whose Limit State has lasted fifteen seconds is paused, its Trading Status P with no reason. Orders are taken at once for its Volatility Auction, as for a Halt Auction in its Order Acceptance Period: what was shown as it paused takes part, what was not does not, a routable or a pegged order is refused, and an IOC or FOK one waits for the auction. Five minutes on, the auction crosses and trading resumes, its price the first reference of new bands; where it would cross outside its collar, or its price has moved, it is extended five minutes, and from the second extension on it is tried again every second. Crossing nothing, trading resumes with no auction. Every second of the pause TOPS and DEEP publish its Auction Information, with Auction Type V, its collar and its extensions.
- Judgement: Orders are accepted from the start of the pause. Rule 11.280(b)(3) says of any Regulatory Halt that "the Exchange will not accept orders"; Rule 11.350(f)(1)(A) is the specific rule of this auction, and is followed (2026-12-16).
- Judgement: A threshold past the triggering band is rounded towards it, "the nearest passive MPV" being read as the less aggressive price for the side that would cross there.
- Judgement: Market orders the auction would leave make its price Impermissible only where it would cross something: "an indeterminable auction price due to a market order imbalance" (Auction Process Specification, p. 5). One with nothing to cross has insufficient interest, and trading resumes without it (Rule 11.350(f)(2)(E)).
- Judgement: Where the auction crosses nothing, the first reference is the midpoint of the best shown bid and offer trading resumes with, or without both the band whose Limit State paused trading (Plan, Sections I(U) and V(C)(1)).
- Not built: Closing with a Volatility Auction (Rule 11.350(f)(3)): a pause that reaches the Closing Auction Lock-in Time goes on to the end of the Regular Market Session and ends there, its auction crossing then whatever its price and no Closing Auction following; its On-Close orders are canceled rather than brought into it, and its price is said as no Official Closing Price.
- Not built: A regulatory or operational halt asked while a security is paused, which the day does not answer; the contingency procedures (Rule 11.350(f)(2)(H)); the Scheduled Auction Time in the Auction Information, left zero as for every auction; a pause of a security another exchange lists, which its listing market declares (the component Primary Listing).

**PostOnly** - Investors Exchange Rule Book (2026-11-27), Rule 11.190(b)(20), p. 215; Rule 11.190(b)(1)(J), p. 199; IEX FIX Specification v3.12, DisplayInst (9140), p. 16

- The venue: A Post Only Order is "A displayed, non-routable order that will not remove liquidity from the IEX Order Book, other than as described below." (Rule 11.190(b)(20))
- The venue: "(A) A Post Only order will remove contra-side liquidity from the IEX Order Book if the order is an order to buy or sell a security priced below $1.00. (B) A Post Only order will remove contra-side liquidity from the IEX Order Book if the order would receive price improvement (as measured against the less aggressive of the order's limit price or the contra-side Protected Quotation) of at least $0.01." (Rule 11.190(b)(20)(A), (B))
- The engine: An order stating DisplayInst P trades as it arrives only with what rests priced at least an increment better than the less aggressive of its limit and the best price the book shows across from it - which only orders the book does not show can be - and, priced below $1.00, with whatever its limit reaches (the engine's Enter.PostOnlyRemoval ImprovesQuote, Below 1.00).
- The venue: "(C) If not designated by the User to cancel, a Post Only order that, at time of entry, would lock or cross a Protected Quotation of an external market will be ranked and displayed by the System at one (1) MPV below the current NBO (for bids) or one (1) MPV above the current NBB (for offers)." (Rule 11.190(b)(20)(C))
- The engine: What is left of it posts at its limit, or - where that would lock or cross an order the book shows - one increment inside the best such order. Orders the book does not show are not in its way, and it may rest locking them.
- Judgement: The book's own best shown prices stand for the Protected Quotations and the NBBO: the simulator has no other market. The increment is the security's minimum price variation, $0.01 at $1.00 and above, where the rule says $0.01. "a security priced below $1.00" is read as the order's limit below $1.00. An order the book does not show is no Protected Quotation, so (C) does not reprice for one; a buy locking a hidden sell posts beside it, unless that order takes it by Trade Now.
- Not built: A User's designation to cancel rather than reprice (CancelInsteadOfSlide (20003) 3, p. 17, or a port's default): every Post Only order is repriced, IEX's default, "Sliding is the default behavior". The cancel needs the gateway to map CancelInsteadOfSlide onto the order only where it states DisplayInst P, which no transform says yet.
- Not built: (D), display-price sliding of what is left (Rule 11.190(h)(1)): the price sliding of Rule 11.190(h) is not built (ruling, 2026-12-12).
- Not built: The order's own conditions - round or mixed lot, a TIF of DAY, GTX, SYS or GTT, no ISO, OrdType 2, Price at $1.00 or more (Rule 11.190(b)(20)(E)-(G); FIX v3.12 p. 16, App. E) - are field rules of the FIX gateway, not checked here.

**TradeNow** - Investors Exchange Rule Book (2026-11-27), Rule 11.190(b)(21), p. 215; Rule 11.190(b)(1)(H), p. 196; IEX FIX Specification v3.12, RoutingInst (9303), p. 16

- The venue: "Trade Now. An instruction on an order resting on the IEX Order Book that, when locked by an incoming Post Only order that does not remove liquidity pursuant to paragraph (20) of this Rule, causes such order to be converted to an executable order that removes liquidity against such incoming order." (Rule 11.190(b)(21))
- The venue: A limit order "Will include a Trade Now instruction, as defined in IEX Rule 11.190(b)(21) below, if the order is non-displayed" (Rule 11.190(b)(1)(H)); a pegged order may include one: RoutingInst (9303) N, "9303 can only be populated if OrdType(40)=[P]" (FIX v3.12, p. 16).
- The engine: As a Post Only order posts, each order the book does not show on the other side carrying Trade Now that it locks or crosses takes it, best price first and in time order, at the prices of the orders it takes; what is left of the resting order stays where it rests (the engine's Enter.TradeNowLock PostOnly). Every non-displayed order that is not pegged - a limit order whose MaxFloor is 0 - carries Trade Now whatever it states (the engine's Enter.TradeNowCarried UnshownLimits); a pegged order carries it where it states RoutingInst N.
- Judgement: "does not remove liquidity" is read of what is left of the Post Only order as it posts, whether or not it took any as it arrived: the rule names no partial case. It is looked for only as a Post Only order posts, not as one is priced anew.
- Not built: A RoutingInst N on an order that is not pegged, which FIX v3.12 says can only be populated on a pegged order, is a field rule of the FIX gateway; the order is taken with Trade Now.

**FixedPeg** - Investors Exchange Rule Book (2026-11-27), Rule 11.190(b)(19), p. 214; IEX FIX Specification v3.12, ExtendedExecInst (9416), pp. 16 and 37-39

- The venue: A Fixed Midpoint Peg Order is "A pegged order that upon entry and when posting to the Order Book, the price of the order is automatically adjusted by the System to be equal to and ranked at the less aggressive of the Midpoint Price or the order's limit price, if any. However, an incoming fixed midpoint peg order will be canceled by the System if it is received when there is no NBB or NBO, or the NBBO is crossed. The price of a fixed midpoint peg order will not thereafter be repriced based on changes to the NBBO." (Rule 11.190(b)(19))
- The venue: "However, a resting fixed midpoint peg order will be canceled back to the User if any of the following conditions are met: The fixed midpoint peg order to buy (sell) is entered either without a limit price, or with a limit price that is equal to or above (below) the Midpoint Price and is ranked at the Midpoint Price; thereafter, the NBBO changes so that the Midpoint Price changes; The fixed midpoint peg order to buy (sell) is entered at a limit price that is equal to or below (above) the Midpoint Price and is ranked at its limit price; thereafter, the NBBO changes so that the Midpoint Price is lower (higher) than the limit price of the fixed midpoint peg order" (Rule 11.190(b)(19))
- The venue: "Non-displayed order, ExecInst must be [M]=Midpoint Peg with ExtendedExecInst=[F]." (FIX v3.12, p. 38); "'F' will only be accepted when ExecInst(18) = 'M'." (p. 39)
- The engine: A Midpoint Peg stating ExtendedExecInst F is priced as it arrives, or as it posts after waiting for the open, at the less aggressive of the midpoint and its limit, as every Midpoint Peg is, and is never repriced. One with no midpoint to be priced by is canceled rather than waiting for one. As each order arrives, a resting one ranked at the midpoint is canceled where the midpoint has moved, and one ranked at its limit where the midpoint has passed it - below a buy's limit, above a sell's.
- Judgement: The NBBO is the book's own best shown bid and offer, as for every peg; the book trades what would cross, so its quote is never crossed, and the clauses on a crossed NBBO - the cancel of an incoming order, the cancel of a resting one ranked at the midpoint, and the order "ineligible to trade" where the crossing price equals its own (Rule 11.190(b)(19); Rule 11.190(h)(3)(D)(iii)) - have nothing to act on.
- Judgement: A limit equal to the midpoint, named under both conditions, is taken as ranked at the midpoint, so any move of the midpoint cancels it. A resting one ranked at the midpoint is canceled where one side of the book shows nothing, as its midpoint is gone; one ranked at its limit is kept then, no midpoint having passed it.
- Judgement: It is held to the midpoint as each order arrives, as every peg follows it, not as the quote changes otherwise: it may stand a while after the midpoint moved, until the next order arrives.
- Judgement: An ExtendedExecInst F on an order other than a Midpoint Peg is not acted on: "'F' will only be accepted when ExecInst(18) = 'M'" is a field rule of the FIX gateway.
- Not built: Its order conditions - no ISO, no MinQty ("Fixed Midpoint Peg orders cannot be enriched with MinQty (110)", p. 38), F only with ExecInst M - are field rules of the FIX gateway, not checked here.
