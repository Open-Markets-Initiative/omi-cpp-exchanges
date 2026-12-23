# Nasdaq Stock Market Production — the components, across machines

One process per component again, but across machines: every link between them is Tcp carrying the
same framed Ipc messages, each link those of its own route's Ipc, the other two versions carry in a queue and in a ring. The
components are the same code from `../common/`, built against a different adapter — which is the
reason there are three versions of a venue and one implementation of it.

A tier is a machine, or a set of machines that may as well be one. The matching engine is on its
own and so is recovery, because what the venue matches and what tells a client where to resume
should not fail at the same moment.

This is the only version whose links can fail. A queue and a ring cannot lose a message, write
half of one, or go away; Tcp does all three. So a link here carries a sequence and reports a gap
to its reader rather than handing on a stream with a hole in it. It does **not** hold history or
serve a resume — that is what the recovery tier is for, and a second copy of it inside the link
would be the wrong place for it.

A component's binary is `nasdaq_distributed_<name>`, but for these: a board's is `nasdaq_distributed_board<name>` and `control`'s is `nasdaq_distributed_operations`.
Each component's link leads to its full description, and to what it reads and writes.

## Gateways

| Component | What it does |
| --- | --- |
| [`gateways/gatewaymakerbasic/`](../documentation/components.md#gatewaymakerbasic) | Takes MakerBasic's orders, and answers each from what the board does with it. |
| [`gateways/gatewaytakerbasic/`](../documentation/components.md#gatewaytakerbasic) | Takes TakerBasic's orders, and answers each from what the board does with it. |
| [`gateways/gatewayreplay/`](../documentation/components.md#gatewayreplay) | Takes Replay's orders, and answers each from what the board does with it. |
| [`gateways/gatewayrequests/`](../documentation/components.md#gatewayrequests) | Takes Requests' orders, and answers each from what the board does with it. |
| [`gateways/gatewaymakersecond/`](../documentation/components.md#gatewaymakersecond) | Takes MakerSecond's orders, and answers each from what the board does with it. |
| [`gateways/gatewaytakersecond/`](../documentation/components.md#gatewaytakersecond) | Takes TakerSecond's orders, and answers each from what the board does with it. |
| [`gateways/gatewayfixmaker/`](../documentation/components.md#gatewayfixmaker) | Takes FixMaker's orders, and enters each at gatewayfixmakerorders as its client. |
| [`gateways/gatewayfixtaker/`](../documentation/components.md#gatewayfixtaker) | Takes FixTaker's orders, and enters each at gatewayfixtakerorders as its client. |
| [`gateways/gatewayfixmakerorders/`](../documentation/components.md#gatewayfixmakerorders) | Takes FixMakerOrders' orders, and answers each from what the board does with it. |
| [`gateways/gatewayfixtakerorders/`](../documentation/components.md#gatewayfixtakerorders) | Takes FixTakerOrders' orders, and answers each from what the board does with it. |
| [`gateways/totalviewtcp/`](../documentation/components.md#totalviewtcp) | Serves the TotalView feed to each client in its own session, from the sequence it logs in with, then live. |

## Boards

A board is the exchange's matching engine for its market: each runs here as a process of its own, with a
sequencer of its own. A board matches its own orders;
its sequencer puts everything bound for it in one order,
its standby runs the same stream beside it, and is heard once an operator switches it in. The venue publishes no boards:
which symbols each trades is this simulator's choice, not a fact of the venue's. The single process runs one engine over every board.

| Board | Standby | Sequencer |
| --- | --- | --- |
| [`boards/a/`](../documentation/components.md#boarda) | [`boards/standbya/`](../documentation/components.md#standbya) | [`operations/sequencera/`](../documentation/components.md#sequencera) |
| [`boards/b/`](../documentation/components.md#boardb) | [`boards/standbyb/`](../documentation/components.md#standbyb) | [`operations/sequencerb/`](../documentation/components.md#sequencerb) |

## Operations

Each board's sequencer is listed with it, under [Boards](#boards).

| Component | What it does |
| --- | --- |
| [`operations/outbound/`](../documentation/components.md#outbound) | Puts every board's events in one order for the gateways and the feeds. |
| [`operations/store/`](../documentation/components.md#store) | Tells each board the instruments it lists, as the exchange starts. |
| [`operations/exchangestate/`](../documentation/components.md#exchangestate) | Keeps what each board carries into the next trading day, and says it back as the day starts. |
| [`operations/control/`](../documentation/components.md#control) | Takes the supervisor's requests, and puts each in order with the orders. |
| [`operations/totalview/`](../documentation/components.md#totalview) | Publishes the TotalView market data feed. |
| [`operations/glimpse/`](../documentation/components.md#glimpse) | Serves a client the TotalView feed's picture as it stands. |
| [`operations/totalviewrerequest/`](../documentation/components.md#totalviewrerequest) | Serves again the part of the TotalView feed a client asks for. |

## Participants

Each enters orders through the exchange's own order entry, as a member would, by its strategy.

| Component | Strategy | Instrument | Login |
| --- | --- | --- | --- |
| [`participants/makerbasic/`](../documentation/components.md#makerbasic) | MakerBasic | ZVZZT | MAKER1 |
| [`participants/takerbasic/`](../documentation/components.md#takerbasic) | TakerBasic | ZVZZT | TAKER1 |
| [`participants/replay/`](../documentation/components.md#replay) | Capture | — | REPLAY |
| [`participants/requests/`](../documentation/components.md#requests) | Capture | — | ASKER1 |
| [`participants/makersecond/`](../documentation/components.md#makersecond) | MakerBasic | ZWZZT | MAKER2 |
| [`participants/takersecond/`](../documentation/components.md#takersecond) | TakerBasic | ZWZZT | TAKER2 |
| [`participants/fixmaker/`](../documentation/components.md#fixmaker) | MakerBasic | ZWZZT | FIXMKR |
| [`participants/fixtaker/`](../documentation/components.md#fixtaker) | TakerBasic | ZWZZT | FIXTKR |

## The topology

The exchange's map is in its [topology](../documentation/topology.md). This deployment's own components and links are in
`topology.dot`:

```bash
dot -Tsvg topology.dot -o topology.svg
```

Both come from the exchange's own declaration, so neither can disagree with what was built.

## The machines

A tier is what fails together inside a machine, and a machine what fails together as a whole. A hot standby
and a recovery service protect against a machine failing, so they run on a machine apart from the one they
stand in for.

| Machine | Holds | Tiers |
|---------|-------|-------|
| primary | the venue's | entry, matching, operations, data |
| backup | the venue's | standby, recovery |

Each machine is an outer box, its tiers dashed inside it; a line between two machines is drawn heavier, and
each hot standby's line to the engine it stands by is dashed.

```mermaid
flowchart TD
    participants(["participants<br/><small>order entry</small>"])
    supervisor([supervisor])
    subgraph machine_primary["primary<br/><small>machine</small>"]
        subgraph machine_primary_entry["entry"]
            subgraph gateways1["Ouch gateways<br/><small>order entry</small>"]
                direction TB
                gateways1_1["Ouch gateway 1"]
                gateways1_n["Ouch gateway n"]
            end
            subgraph gateways2["Fix gateways<br/><small>order entry</small>"]
                direction TB
                gateways2_1["Fix gateway 1"]
                gateways2_n["Fix gateway n"]
            end
        end
        subgraph machine_primary_matching["matching"]
            subgraph sequencers["sequencers<br/><small>one for each board</small>"]
                direction TB
                sequencera["A<br/><small>Sequencer, scheduler</small>"]
                sequencerb["B<br/><small>Sequencer, scheduler</small>"]
            end
            subgraph boards["boards<br/><small>matching engines</small>"]
                direction TB
                boarda["Board A<br/><small>matching</small>"]
                boardb["Board B<br/><small>matching</small>"]
            end
            outbound["outbound<br/><small>outbound sequencer</small>"]
            store["store<br/><small>instrument store</small>"]
            exchangestate["exchangestate<br/><small>exchange state</small>"]
        end
        subgraph machine_primary_operations["operations"]
            operations["operations<br/><small>market operations</small>"]
        end
        subgraph machine_primary_data["data"]
            totalview["totalview<br/><small>feed</small>"]
        end
    end
    subgraph machine_backup["backup<br/><small>machine</small>"]
        subgraph machine_backup_standby["standby"]
            standbya["standbya<br/><small>hot standby</small>"]
            standbyb["standbyb<br/><small>hot standby</small>"]
        end
        subgraph machine_backup_recovery["recovery"]
            glimpse["glimpse<br/><small>replay</small>"]
            totalviewtcp["totalviewtcp<br/><small>gateway</small>"]
            totalviewrerequest["totalviewrerequest<br/><small>replay</small>"]
        end
    end
    marketdata(["participants<br/><small>market data</small>"])
    style machine_primary stroke:#3d4b5a,stroke-width:2px
    style machine_primary_entry stroke-dasharray:5 5
    style machine_primary_matching stroke-dasharray:5 5
    style machine_primary_operations stroke-dasharray:5 5
    style machine_primary_data stroke-dasharray:5 5
    style machine_backup stroke:#3d4b5a,stroke-width:2px
    style machine_backup_standby stroke-dasharray:5 5
    style machine_backup_recovery stroke-dasharray:5 5
    participants <-->|Orders Ouch v5.0 Tcp| gateways1
    participants <-->|OrderEntry Fix v4.2 Tcp| gateways2
    totalview -->|TotalView Itch v5.0.2026 Udp| marketdata
    glimpse -->|TotalView Glimpse v5.0.2026 Tcp| marketdata
    totalviewtcp -->|TotalView Itch v5.0.2026 Tcp| marketdata
    totalviewrerequest -->|Mold64Rerequest Udp v1.0 Tcp| marketdata
    supervisor <-->|Supervisor Ipc v2026 Tcp| operations
    gateways1 -->|CompleteOuchGatewayInboundSequencer Ipc v2026 Tcp| sequencers
    operations -->|CompleteMarketOperationsOutboundSequencer Ipc v2026 Tcp| outbound
    store -->|CompleteInstrumentsStoreInboundSequencer Ipc v2026 Tcp| sequencers
    sequencera -->|CompleteInboundSequencerMatchingEngine Ipc v2026 Tcp| boarda
    sequencera ==>|CompleteInboundSequencerMatchingEngine Ipc v2026 Tcp| standbya
    sequencerb -->|CompleteInboundSequencerMatchingEngine Ipc v2026 Tcp| boardb
    sequencerb ==>|CompleteInboundSequencerMatchingEngine Ipc v2026 Tcp| standbyb
    boarda -->|CompleteMatchingEngineOutboundSequencer Ipc v2026 Tcp| outbound
    boardb -->|CompleteMatchingEngineOutboundSequencer Ipc v2026 Tcp| outbound
    standbya ==>|CompleteMatchingEngineOutboundSequencer Ipc v2026 Tcp| outbound
    standbyb ==>|CompleteMatchingEngineOutboundSequencer Ipc v2026 Tcp| outbound
    outbound -->|CompleteOutboundSequencerInboundSequencer Ipc v2026 Tcp| sequencers
    outbound -->|CompleteOutboundSequencerOuchGateway Ipc v2026 Tcp| gateways1
    outbound -->|CompleteOutboundSequencerTotalViewFeed Ipc v2026 Tcp| totalview
    totalview ==>|TotalView Itch v5.0.2026 Tcp| glimpse
    totalview ==>|TotalView Itch v5.0.2026 Tcp| totalviewtcp
    totalview ==>|TotalView Itch v5.0.2026 Tcp| totalviewrerequest
    sequencers -->|CompleteInboundSequencerExchangeState Ipc v2026 Tcp| exchangestate
    outbound -->|CompleteOutboundSequencerExchangeState Ipc v2026 Tcp| exchangestate
    exchangestate -->|CompleteExchangeStateInboundSequencer Ipc v2026 Tcp| sequencers
    gateways2 <-->|Orders Ouch v5.0 Tcp| gateways1
    standbya -.->|stands by| boarda
    standbyb -.->|stands by| boardb
```

## Running it

Two ways, and they are for different questions.

**On this machine**, which answers whether the components work over sockets at all:

```bash
cmake -S .. -B ../build -DCMAKE_BUILD_TYPE=Release
cmake --build ../build --parallel

bash launch.sh ../build          # up, until interrupted
```

Every component runs here and the links are loopback. It is a smoke test of the distributed venue
rather than the distributed venue: nothing is on its own machine, so nothing can fail on its own.
The launcher passes `--config ../simulator.ini`, whose link hosts are `127.0.0.1`.

**Across containers**, which answers whether the tiers work when they really are apart:

```bash
docker compose -f compose.yaml up --build        # one container per component
docker compose -f compose.yaml logs -f boarda     # what the matching tier is doing
docker compose -f compose.yaml down
```

Each component is a service on a container network, and every link host is the name of the service
that reads it — Docker's own resolver turns that into wherever the container is. Nothing in the
image knows an address, which is the point: the same image runs the same component on another
machine by being told a different name.

Taking a tier away is how recovery is exercised:

```bash
docker compose -f compose.yaml stop boarda        # the matching tier goes
docker compose -f compose.yaml start boarda        # and comes back
```

The components either side keep running. What was in flight is lost — a producer that dies with
messages buffered loses them whatever the link believes — and the reader reports the gap rather
than carrying on as though the stream were whole.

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

Posix sockets, and for the container route Docker with Compose. Nothing shared: no shared memory,
no shared filesystem, no shared clock. That is what makes this the version that can be spread over
real machines — and what makes it the one where a component can be somewhere else entirely, which
is the only honest way to test recovery.

The feeds are Udp multicast, which a bridged container network does not carry between hosts. A
client on another machine takes the stream off the recovery tier, which is Tcp, or shares the
feed container's network.