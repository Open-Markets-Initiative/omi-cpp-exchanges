# Nasdaq Stock Market Session — the components, across machines

One process per component again, but across machines: every link between them is Tcp carrying the
same framed Nasdaq.NsmEquities.SessionMatchingEngine.Ipc.v2026 messages the other two versions carry in a queue and in a ring. The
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

| Binary | Here | Machine | What it is |
| --- | --- | --- | --- |
| `nasdaq_distributed_gatewaymakerbasic` | `gatewaymakerbasic/` | `entry` | MakerBasic's order entry over Tcp, a session per client, the orders it has admitted, numbered in an interleave of its own |
| `nasdaq_distributed_gatewaytakerbasic` | `gatewaytakerbasic/` | `entry` | TakerBasic's order entry over Tcp, a session per client, the orders it has admitted, numbered in an interleave of its own |
| `nasdaq_distributed_gatewayreplay` | `gatewayreplay/` | `entry` | Replay's order entry over Tcp, a session per client, the orders it has admitted, numbered in an interleave of its own |
| `nasdaq_distributed_gatewayrequests` | `gatewayrequests/` | `entry` | Requests's order entry over Tcp, a session per client, the orders it has admitted, numbered in an interleave of its own |
| `nasdaq_distributed_gatewaymakersecond` | `gatewaymakersecond/` | `entry` | MakerSecond's order entry over Tcp, a session per client, the orders it has admitted, numbered in an interleave of its own |
| `nasdaq_distributed_gatewaytakersecond` | `gatewaytakersecond/` | `entry` | TakerSecond's order entry over Tcp, a session per client, the orders it has admitted, numbered in an interleave of its own |
| `nasdaq_distributed_gatewayfixmaker` | `gatewayfixmaker/` | `entry` | FixMaker's order entry over Tcp, a session per client, the orders it has admitted, numbered in an interleave of its own |
| `nasdaq_distributed_gatewayfixtaker` | `gatewayfixtaker/` | `entry` | FixTaker's order entry over Tcp, a session per client, the orders it has admitted, numbered in an interleave of its own |
| `nasdaq_distributed_enginea` | `enginea/` | `matching` | the books of ZVZZT: it matches what the gateways route to it and tells the outbound sequencer what happened |
| `nasdaq_distributed_engineb` | `engineb/` | `matching` | the books of ZWZZT, ZXZZT: it matches what the gateways route to it and tells the outbound sequencer what happened |
| `nasdaq_distributed_outbound` | `outbound/` | `matching` | the outbound sequencer: every engine's events in one order, the venue's matches numbered once, to the gateways and the feeds |
| `nasdaq_distributed_sequencera` | `sequencera/` | `matching` | its engine's sequencer: everything bound for the engine, from every gateway and the day, put in one order and stamped with its place and time |
| `nasdaq_distributed_sequencerb` | `sequencerb/` | `matching` | its engine's sequencer: everything bound for the engine, from every gateway and the day, put in one order and stamped with its place and time |
| `nasdaq_distributed_day` | `day/` | `day` | the trading day: each change of phase asked of the engine on the clock, and the auction collecting asked what it would cross at |
| `nasdaq_distributed_store` | `store/` | `matching` | the instrument store: each instrument the venue lists said once as it starts, to the sequencer of the engine that trades it, which puts every one first; the engine says each on to the gateways and the feeds |
| `nasdaq_distributed_totalview` | `totalview/` | `data` | the totalview feed: engine events through its transforms, out as multicast and into the recording |
| `nasdaq_distributed_glimpse` | `glimpse/` | `recovery` | the Glimpse service: the snapshot of TotalView a client logs in for |
| `nasdaq_distributed_totalviewtcp` | `totalviewtcp/` | `recovery` | the TotalViewTcp service: the stream of TotalView a client logs in for |
| `nasdaq_distributed_makerbasic` | `makerbasic/` | `clients` | the trader MakerBasic, a makerbasic trading through the venue's own order entry |
| `nasdaq_distributed_takerbasic` | `takerbasic/` | `clients` | the trader TakerBasic, a takerbasic trading through the venue's own order entry |
| `nasdaq_distributed_replay` | `replay/` | `clients` | the trader Replay, a capture trading through the venue's own order entry |
| `nasdaq_distributed_requests` | `requests/` | `clients` | the trader Requests, a capture trading through the venue's own order entry |
| `nasdaq_distributed_makersecond` | `makersecond/` | `clients` | the trader MakerSecond, a makerbasic trading through the venue's own order entry |
| `nasdaq_distributed_takersecond` | `takersecond/` | `clients` | the trader TakerSecond, a takerbasic trading through the venue's own order entry |
| `nasdaq_distributed_fixmaker` | `fixmaker/` | `clients` | the trader FixMaker, a makerbasic trading through the venue's own order entry |
| `nasdaq_distributed_fixtaker` | `fixtaker/` | `clients` | the trader FixTaker, a takerbasic trading through the venue's own order entry |

## The topology

```mermaid
flowchart LR
    clients([clients])
    subgraph tier_entry[entry]
    gatewaymakerbasic["gatewaymakerbasic<br/><small>order entry</small>"]
    gatewaytakerbasic["gatewaytakerbasic<br/><small>order entry</small>"]
    gatewayreplay["gatewayreplay<br/><small>order entry</small>"]
    gatewayrequests["gatewayrequests<br/><small>order entry</small>"]
    gatewaymakersecond["gatewaymakersecond<br/><small>order entry</small>"]
    gatewaytakersecond["gatewaytakersecond<br/><small>order entry</small>"]
    gatewayfixmaker["gatewayfixmaker<br/><small>order entry</small>"]
    gatewayfixtaker["gatewayfixtaker<br/><small>order entry</small>"]
    end
    subgraph tier_matching[matching]
    enginea["enginea<br/><small>matching</small>"]
    engineb["engineb<br/><small>matching</small>"]
    outbound["outbound<br/><small>outbound sequencer</small>"]
    sequencera["sequencera<br/><small>sequencer</small>"]
    sequencerb["sequencerb<br/><small>sequencer</small>"]
    store["store<br/><small>instrument store</small>"]
    end
    subgraph tier_day[day]
    day["day<br/><small>trading day</small>"]
    end
    subgraph tier_data[data]
    totalview["totalview<br/><small>feed</small>"]
    end
    subgraph tier_recovery[recovery]
    glimpse["glimpse<br/><small>replay</small>"]
    totalviewtcp["totalviewtcp<br/><small>replay</small>"]
    end
    subgraph tier_clients[clients]
    makerbasic["makerbasic<br/><small>trader</small>"]
    takerbasic["takerbasic<br/><small>trader</small>"]
    replay["replay<br/><small>trader</small>"]
    requests["requests<br/><small>trader</small>"]
    makersecond["makersecond<br/><small>trader</small>"]
    takersecond["takersecond<br/><small>trader</small>"]
    fixmaker["fixmaker<br/><small>trader</small>"]
    fixtaker["fixtaker<br/><small>trader</small>"]
    end
    totalview_out([TotalView Udp])
    clients -->|SoupBin Tcp| gatewaymakerbasic
    clients -->|SoupBin Tcp| gatewaytakerbasic
    clients -->|SoupBin Tcp| gatewayreplay
    clients -->|SoupBin Tcp| gatewayrequests
    clients -->|SoupBin Tcp| gatewaymakersecond
    clients -->|SoupBin Tcp| gatewaytakersecond
    clients -->|SoupBin Tcp| gatewayfixmaker
    clients -->|SoupBin Tcp| gatewayfixtaker
    gatewaymakerbasic -->|ipc Tcp| sequencera
    gatewaymakerbasic -->|ipc Tcp| sequencerb
    gatewaytakerbasic -->|ipc Tcp| sequencera
    gatewaytakerbasic -->|ipc Tcp| sequencerb
    gatewayreplay -->|ipc Tcp| sequencera
    gatewayreplay -->|ipc Tcp| sequencerb
    gatewayrequests -->|ipc Tcp| sequencera
    gatewayrequests -->|ipc Tcp| sequencerb
    gatewaymakersecond -->|ipc Tcp| sequencera
    gatewaymakersecond -->|ipc Tcp| sequencerb
    gatewaytakersecond -->|ipc Tcp| sequencera
    gatewaytakersecond -->|ipc Tcp| sequencerb
    gatewayfixmaker -->|ipc Tcp| sequencera
    gatewayfixmaker -->|ipc Tcp| sequencerb
    gatewayfixtaker -->|ipc Tcp| sequencera
    gatewayfixtaker -->|ipc Tcp| sequencerb
    day -->|ipc Tcp| sequencera
    day -->|ipc Tcp| sequencerb
    day -->|ipc Tcp| outbound
    store -->|ipc Tcp| sequencera
    store -->|ipc Tcp| sequencerb
    sequencera -->|ipc Tcp| enginea
    sequencerb -->|ipc Tcp| engineb
    enginea -->|ipc Tcp| outbound
    engineb -->|ipc Tcp| outbound
    outbound -->|ipc Tcp| sequencera
    outbound -->|ipc Tcp| sequencerb
    outbound -->|ipc Tcp| gatewaymakerbasic
    outbound -->|ipc Tcp| gatewaytakerbasic
    outbound -->|ipc Tcp| gatewayreplay
    outbound -->|ipc Tcp| gatewayrequests
    outbound -->|ipc Tcp| gatewaymakersecond
    outbound -->|ipc Tcp| gatewaytakersecond
    outbound -->|ipc Tcp| gatewayfixmaker
    outbound -->|ipc Tcp| gatewayfixtaker
    outbound -->|ipc Tcp| totalview
    totalview -->|messages Tcp| glimpse
    totalview -->|messages Tcp| totalviewtcp
    gatewaymakerbasic -->|messages Tcp| makerbasic
    makerbasic -->|messages Tcp| gatewaymakerbasic
    gatewaytakerbasic -->|messages Tcp| takerbasic
    takerbasic -->|messages Tcp| gatewaytakerbasic
    gatewayreplay -->|messages Tcp| replay
    replay -->|messages Tcp| gatewayreplay
    gatewayrequests -->|messages Tcp| requests
    requests -->|messages Tcp| gatewayrequests
    gatewaymakersecond -->|messages Tcp| makersecond
    makersecond -->|messages Tcp| gatewaymakersecond
    gatewaytakersecond -->|messages Tcp| takersecond
    takersecond -->|messages Tcp| gatewaytakersecond
    gatewayfixmaker -->|messages Tcp| fixmaker
    fixmaker -->|messages Tcp| gatewayfixmaker
    gatewayfixtaker -->|messages Tcp| fixtaker
    fixtaker -->|messages Tcp| gatewayfixtaker
    totalview -.-> totalview_out
```

The same graph is in `topology.dot`, for a picture rather than a sketch:

```bash
dot -Tsvg topology.dot -o topology.svg
```

Both come from the exchange's own declaration, so neither can go stale against what was built.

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
docker compose -f compose.yaml logs -f engine     # what the matching tier is doing
docker compose -f compose.yaml down
```

Each component is a service on a container network, and every link host is the name of the service
that reads it — Docker's own resolver turns that into wherever the container is. Nothing in the
image knows an address, which is the point: the same image runs the same component on another
machine by being told a different name.

Taking a tier away is how recovery is exercised:

```bash
docker compose -f compose.yaml stop engine        # the matching tier goes
docker compose -f compose.yaml start engine        # and comes back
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