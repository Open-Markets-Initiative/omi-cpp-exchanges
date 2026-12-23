# Cme Globex Complete — the components

One process per component, and every link between them a ring in shared memory carrying framed
Cme.Globex.MatchingEngine.Ipc.v1.0 messages. The components are the same ones the single binary under `../process/`
runs as threads — they come from `../common/` — so the only difference between the two versions is
what a component writes to.

A component's binary is `cme_system_<name>`, but for these: a board's is `cme_system_board<name>` and `rings`'s is `cme_rings`.
Each component's link leads to its full description, and to what it reads and writes.

## Gateways

Each board's own gateway is listed with it, under [Boards](#boards).

| Component | What it does |
| --- | --- |
| [`gateways/gatewayconvenience/`](../documentation/components.md#gatewayconvenience) | Takes members' orders for every market segment. |

## Boards

A board is the exchange's matching engine for its market: each runs here as a process of its own, with a
sequencer of its own. A board matches its own orders;
its sequencer puts everything bound for it in one order,
its own gateway takes members' orders for it and answers them,
its maker and taker trade on it as members would. Cme Globex Complete calls one a market segment.

| Board | Sequencer | Gateway | Maker | Taker |
| --- | --- | --- | --- | --- |
| [`boards/50/`](../documentation/components.md#board50) | [`operations/sequencer50/`](../documentation/components.md#sequencer50) | [`gateways/gateway50/`](../documentation/components.md#gateway50) | [`participants/makerbasic50/`](../documentation/components.md#makerbasic50) | [`participants/takerbasic50/`](../documentation/components.md#takerbasic50) |
| [`boards/52/`](../documentation/components.md#board52) | [`operations/sequencer52/`](../documentation/components.md#sequencer52) | [`gateways/gateway52/`](../documentation/components.md#gateway52) | [`participants/makerbasic52/`](../documentation/components.md#makerbasic52) | [`participants/takerbasic52/`](../documentation/components.md#takerbasic52) |
| [`boards/54/`](../documentation/components.md#board54) | [`operations/sequencer54/`](../documentation/components.md#sequencer54) | [`gateways/gateway54/`](../documentation/components.md#gateway54) | [`participants/makerbasic54/`](../documentation/components.md#makerbasic54) | [`participants/takerbasic54/`](../documentation/components.md#takerbasic54) |
| [`boards/56/`](../documentation/components.md#board56) | [`operations/sequencer56/`](../documentation/components.md#sequencer56) | [`gateways/gateway56/`](../documentation/components.md#gateway56) | [`participants/makerbasic56/`](../documentation/components.md#makerbasic56) | [`participants/takerbasic56/`](../documentation/components.md#takerbasic56) |
| [`boards/58/`](../documentation/components.md#board58) | [`operations/sequencer58/`](../documentation/components.md#sequencer58) | [`gateways/gateway58/`](../documentation/components.md#gateway58) | [`participants/makerbasic58/`](../documentation/components.md#makerbasic58) | [`participants/takerbasic58/`](../documentation/components.md#takerbasic58) |
| [`boards/60/`](../documentation/components.md#board60) | [`operations/sequencer60/`](../documentation/components.md#sequencer60) | [`gateways/gateway60/`](../documentation/components.md#gateway60) | [`participants/makerbasic60/`](../documentation/components.md#makerbasic60) | [`participants/takerbasic60/`](../documentation/components.md#takerbasic60) |
| [`boards/61/`](../documentation/components.md#board61) | [`operations/sequencer61/`](../documentation/components.md#sequencer61) | [`gateways/gateway61/`](../documentation/components.md#gateway61) | — | — |
| [`boards/62/`](../documentation/components.md#board62) | [`operations/sequencer62/`](../documentation/components.md#sequencer62) | [`gateways/gateway62/`](../documentation/components.md#gateway62) | [`participants/makerbasic62/`](../documentation/components.md#makerbasic62) | [`participants/takerbasic62/`](../documentation/components.md#takerbasic62) |
| [`boards/64/`](../documentation/components.md#board64) | [`operations/sequencer64/`](../documentation/components.md#sequencer64) | [`gateways/gateway64/`](../documentation/components.md#gateway64) | [`participants/makerbasic64/`](../documentation/components.md#makerbasic64) | [`participants/takerbasic64/`](../documentation/components.md#takerbasic64) |
| [`boards/68/`](../documentation/components.md#board68) | [`operations/sequencer68/`](../documentation/components.md#sequencer68) | [`gateways/gateway68/`](../documentation/components.md#gateway68) | [`participants/makerbasic68/`](../documentation/components.md#makerbasic68) | [`participants/takerbasic68/`](../documentation/components.md#takerbasic68) |
| [`boards/70/`](../documentation/components.md#board70) | [`operations/sequencer70/`](../documentation/components.md#sequencer70) | [`gateways/gateway70/`](../documentation/components.md#gateway70) | [`participants/makerbasic70/`](../documentation/components.md#makerbasic70) | [`participants/takerbasic70/`](../documentation/components.md#takerbasic70) |
| [`boards/71/`](../documentation/components.md#board71) | [`operations/sequencer71/`](../documentation/components.md#sequencer71) | [`gateways/gateway71/`](../documentation/components.md#gateway71) | — | — |
| [`boards/72/`](../documentation/components.md#board72) | [`operations/sequencer72/`](../documentation/components.md#sequencer72) | [`gateways/gateway72/`](../documentation/components.md#gateway72) | [`participants/makerbasic72/`](../documentation/components.md#makerbasic72) | [`participants/takerbasic72/`](../documentation/components.md#takerbasic72) |
| [`boards/74/`](../documentation/components.md#board74) | [`operations/sequencer74/`](../documentation/components.md#sequencer74) | [`gateways/gateway74/`](../documentation/components.md#gateway74) | [`participants/makerbasic74/`](../documentation/components.md#makerbasic74) | [`participants/takerbasic74/`](../documentation/components.md#takerbasic74) |
| [`boards/76/`](../documentation/components.md#board76) | [`operations/sequencer76/`](../documentation/components.md#sequencer76) | [`gateways/gateway76/`](../documentation/components.md#gateway76) | [`participants/makerbasic76/`](../documentation/components.md#makerbasic76) | [`participants/takerbasic76/`](../documentation/components.md#takerbasic76) |
| [`boards/78/`](../documentation/components.md#board78) | [`operations/sequencer78/`](../documentation/components.md#sequencer78) | [`gateways/gateway78/`](../documentation/components.md#gateway78) | [`participants/makerbasic78/`](../documentation/components.md#makerbasic78) | [`participants/takerbasic78/`](../documentation/components.md#takerbasic78) |
| [`boards/80/`](../documentation/components.md#board80) | [`operations/sequencer80/`](../documentation/components.md#sequencer80) | [`gateways/gateway80/`](../documentation/components.md#gateway80) | [`participants/makerbasic80/`](../documentation/components.md#makerbasic80) | [`participants/takerbasic80/`](../documentation/components.md#takerbasic80) |
| [`boards/82/`](../documentation/components.md#board82) | [`operations/sequencer82/`](../documentation/components.md#sequencer82) | [`gateways/gateway82/`](../documentation/components.md#gateway82) | [`participants/makerbasic82/`](../documentation/components.md#makerbasic82) | [`participants/takerbasic82/`](../documentation/components.md#takerbasic82) |
| [`boards/84/`](../documentation/components.md#board84) | [`operations/sequencer84/`](../documentation/components.md#sequencer84) | [`gateways/gateway84/`](../documentation/components.md#gateway84) | [`participants/makerbasic84/`](../documentation/components.md#makerbasic84) | [`participants/takerbasic84/`](../documentation/components.md#takerbasic84) |
| [`boards/88/`](../documentation/components.md#board88) | [`operations/sequencer88/`](../documentation/components.md#sequencer88) | [`gateways/gateway88/`](../documentation/components.md#gateway88) | [`participants/makerbasic88/`](../documentation/components.md#makerbasic88) | [`participants/takerbasic88/`](../documentation/components.md#takerbasic88) |
| [`boards/90/`](../documentation/components.md#board90) | [`operations/sequencer90/`](../documentation/components.md#sequencer90) | [`gateways/gateway90/`](../documentation/components.md#gateway90) | [`participants/makerbasic90/`](../documentation/components.md#makerbasic90) | [`participants/takerbasic90/`](../documentation/components.md#takerbasic90) |

## Operations

Each board's sequencer is listed with it, under [Boards](#boards).

| Component | What it does |
| --- | --- |
| [`operations/scheduler/`](../documentation/components.md#scheduler) | Asks each market segment for its changes of phase, on time. |
| [`operations/equity/`](../documentation/components.md#equity) | Publishes the Equity market data feed. |
| [`operations/equityoptions/`](../documentation/components.md#equityoptions) | Publishes the EquityOptions market data feed. |
| [`operations/rates/`](../documentation/components.md#rates) | Publishes the Rates market data feed. |
| [`operations/rateoptions/`](../documentation/components.md#rateoptions) | Publishes the RateOptions market data feed. |
| [`operations/fxfutures/`](../documentation/components.md#fxfutures) | Publishes the FxFutures market data feed. |
| [`operations/commodityfutures/`](../documentation/components.md#commodityfutures) | Publishes the CommodityFutures market data feed. |
| [`operations/equityfutures318/`](../documentation/components.md#equityfutures318) | Publishes the EquityFutures318 market data feed. |
| [`operations/equityoptions319/`](../documentation/components.md#equityoptions319) | Publishes the EquityOptions319 market data feed. |
| [`operations/fxoptions/`](../documentation/components.md#fxoptions) | Publishes the FxOptions market data feed. |
| [`operations/channel324/`](../documentation/components.md#channel324) | Publishes the Channel324 market data feed. |
| [`operations/eventbasedcontracts/`](../documentation/components.md#eventbasedcontracts) | Publishes the EventBasedContracts market data feed. |
| [`operations/eventcontractsii/`](../documentation/components.md#eventcontractsii) | Publishes the EventContractsIi market data feed. |
| [`operations/cbotcommodityfutures/`](../documentation/components.md#cbotcommodityfutures) | Publishes the CbotCommodityFutures market data feed. |
| [`operations/cbotcommodityoptions/`](../documentation/components.md#cbotcommodityoptions) | Publishes the CbotCommodityOptions market data feed. |
| [`operations/cbotinterestratefutures/`](../documentation/components.md#cbotinterestratefutures) | Publishes the CbotInterestRateFutures market data feed. |
| [`operations/cbotinterestrateoptions/`](../documentation/components.md#cbotinterestrateoptions) | Publishes the CbotInterestRateOptions market data feed. |
| [`operations/cbotinterestratefuturesii/`](../documentation/components.md#cbotinterestratefuturesii) | Publishes the CbotInterestRateFuturesIi market data feed. |
| [`operations/channel352/`](../documentation/components.md#channel352) | Publishes the Channel352 market data feed. |
| [`operations/channel353/`](../documentation/components.md#channel353) | Publishes the Channel353 market data feed. |
| [`operations/comexoptions/`](../documentation/components.md#comexoptions) | Publishes the ComexOptions market data feed. |
| [`operations/nymexcrudeandcruderefinedfutures/`](../documentation/components.md#nymexcrudeandcruderefinedfutures) | Publishes the NymexCrudeAndCrudeRefinedFutures market data feed. |
| [`operations/nymexcrudeandcruderefinedoptions/`](../documentation/components.md#nymexcrudeandcruderefinedoptions) | Publishes the NymexCrudeAndCrudeRefinedOptions market data feed. |
| [`operations/nymexnatgasandothernoncrudeenergyfutures/`](../documentation/components.md#nymexnatgasandothernoncrudeenergyfutures) | Publishes the NymexNatGasAndOtherNonCrudeEnergyFutures market data feed. |
| [`operations/bmdfutures/`](../documentation/components.md#bmdfutures) | Publishes the BmdFutures market data feed. |
| [`operations/equityoptions323/`](../documentation/components.md#equityoptions323) | Publishes the EquityOptions323 market data feed. |
| [`operations/cbotequityindexfutures/`](../documentation/components.md#cbotequityindexfutures) | Publishes the CbotEquityIndexFutures market data feed. |
| [`operations/rings/`](../documentation/components.md#rings) | Makes the links in shared memory and removes them; `launch.sh` runs it. |

## Participants

Each enters orders through the exchange's own order entry, as a member would, by its strategy.

Each board's maker and taker are listed with it, under [Boards](#boards).

## The topology

The exchange's map is in its [topology](../documentation/topology.md). This deployment's own components and links are in
`topology.dot`:

```bash
dot -Tsvg topology.dot -o topology.svg
```

Both come from the exchange's own declaration, so neither can disagree with what was built.

## Running it

```bash
cmake -S .. -B ../build -DCMAKE_BUILD_TYPE=Release
cmake --build ../build --parallel

bash launch.sh ../build          # up, until interrupted
```

`launch.sh` makes the rings, starts the components, and on the way out stops them and removes the
rings. Do not start the components by hand unless you have made the rings first: a component only
ever attaches to a ring, and says so if it is not there.

That is also why the rings are made by a binary rather than by the script. The links are a **cycle**
— the gateway writes to the engine and the engine writes back, and each trader likewise — so there
is no order to start the components in where every reader finds its writer already up. And the size
of a ring is `sizeof(Layout)` in `../common/run/SharedRing.hpp`, which a shell cannot know.

Stopping is ordered the other way, in producer order: traders, then the gateway, then the engine,
then the feeds. A component stopped before the one feeding it has drained would lose whatever was
still on the ring.

## Two things to know before you rely on it

**It is not reproducible.** Every component runs free, and nothing can see that the venue has gone
quiet, so the same run gives different numbers each time. The single binary under `../process/`
takes turns and settles between them, which is what makes *its* counts a fixed number — so a change
is checked against that one, and this one shows the venue working as separate processes.

**Ctrl-C only works in the foreground.** A script started as a background job inherits `SIGINT`
ignored, and bash cannot trap a signal that was ignored when it started — so `bash launch.sh &`
followed by `kill -INT` does nothing at all. Run it in the foreground and Ctrl-C behaves; from a
script, send `SIGTERM`, which is never ignored:

```bash
bash launch.sh ../build &
kill -TERM %1                    # SIGINT would be ignored here
```

## What it needs

Posix shared memory: `shm_open` and `mmap`. The single binary builds anywhere its compiler does;
this version is Linux and the Unixes, and the rings live under `/dev/shm`. A run that ends badly
leaves them there, which costs nothing — `launch.sh` unlinks each ring before it makes it, so the
next run starts on an empty one either way.