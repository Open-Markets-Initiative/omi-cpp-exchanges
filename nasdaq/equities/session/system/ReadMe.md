# Nasdaq Stock Market Session — the components

One process per component, and every link between them a ring in shared memory carrying framed
Nasdaq.NsmEquities.SessionMatchingEngine.Ipc.v2026 messages. The components are the same ones the single binary under `../process/`
runs as threads — they come from `../common/` — so the only difference between the two versions is
what a component writes to.

| Binary | Here | What it is |
| --- | --- | --- |
| `nasdaq_system_gatewaymakerbasic` | `gatewaymakerbasic/` | MakerBasic's order entry over Tcp, a session per client, the orders it has admitted, numbered in an interleave of its own |
| `nasdaq_system_gatewaytakerbasic` | `gatewaytakerbasic/` | TakerBasic's order entry over Tcp, a session per client, the orders it has admitted, numbered in an interleave of its own |
| `nasdaq_system_gatewayreplay` | `gatewayreplay/` | Replay's order entry over Tcp, a session per client, the orders it has admitted, numbered in an interleave of its own |
| `nasdaq_system_gatewayrequests` | `gatewayrequests/` | Requests's order entry over Tcp, a session per client, the orders it has admitted, numbered in an interleave of its own |
| `nasdaq_system_gatewaymakersecond` | `gatewaymakersecond/` | MakerSecond's order entry over Tcp, a session per client, the orders it has admitted, numbered in an interleave of its own |
| `nasdaq_system_gatewaytakersecond` | `gatewaytakersecond/` | TakerSecond's order entry over Tcp, a session per client, the orders it has admitted, numbered in an interleave of its own |
| `nasdaq_system_gatewayfixmaker` | `gatewayfixmaker/` | FixMaker's order entry over Tcp, a session per client, the orders it has admitted, numbered in an interleave of its own |
| `nasdaq_system_gatewayfixtaker` | `gatewayfixtaker/` | FixTaker's order entry over Tcp, a session per client, the orders it has admitted, numbered in an interleave of its own |
| `nasdaq_system_enginea` | `enginea/` | the books of ZVZZT: it matches what the gateways route to it and tells the outbound sequencer what happened |
| `nasdaq_system_engineb` | `engineb/` | the books of ZWZZT, ZXZZT: it matches what the gateways route to it and tells the outbound sequencer what happened |
| `nasdaq_system_outbound` | `outbound/` | the outbound sequencer: every engine's events in one order, the venue's matches numbered once, to the gateways and the feeds |
| `nasdaq_system_sequencera` | `sequencera/` | its engine's sequencer: everything bound for the engine, from every gateway and the day, put in one order and stamped with its place and time |
| `nasdaq_system_sequencerb` | `sequencerb/` | its engine's sequencer: everything bound for the engine, from every gateway and the day, put in one order and stamped with its place and time |
| `nasdaq_system_day` | `day/` | the trading day: each change of phase asked of the engine on the clock, and the auction collecting asked what it would cross at |
| `nasdaq_system_store` | `store/` | the instrument store: each instrument the venue lists said once as it starts, to the sequencer of the engine that trades it, which puts every one first; the engine says each on to the gateways and the feeds |
| `nasdaq_system_totalview` | `totalview/` | the totalview feed: engine events through its transforms, out as multicast and into the recording |
| `nasdaq_system_glimpse` | `glimpse/` | the Glimpse service: the snapshot of TotalView a client logs in for |
| `nasdaq_system_totalviewtcp` | `totalviewtcp/` | the TotalViewTcp service: the stream of TotalView a client logs in for |
| `nasdaq_system_makerbasic` | `makerbasic/` | the trader MakerBasic, a makerbasic trading through the venue's own order entry |
| `nasdaq_system_takerbasic` | `takerbasic/` | the trader TakerBasic, a takerbasic trading through the venue's own order entry |
| `nasdaq_system_replay` | `replay/` | the trader Replay, a capture trading through the venue's own order entry |
| `nasdaq_system_requests` | `requests/` | the trader Requests, a capture trading through the venue's own order entry |
| `nasdaq_system_makersecond` | `makersecond/` | the trader MakerSecond, a makerbasic trading through the venue's own order entry |
| `nasdaq_system_takersecond` | `takersecond/` | the trader TakerSecond, a takerbasic trading through the venue's own order entry |
| `nasdaq_system_fixmaker` | `fixmaker/` | the trader FixMaker, a makerbasic trading through the venue's own order entry |
| `nasdaq_system_fixtaker` | `fixtaker/` | the trader FixTaker, a takerbasic trading through the venue's own order entry |
| `nasdaq_rings` | `rings/` | makes the links, and removes them: run by `launch.sh`, not by hand |

## The topology

```mermaid
flowchart LR
    clients([clients])
    gatewaymakerbasic["gatewaymakerbasic<br/><small>order entry</small>"]
    gatewaytakerbasic["gatewaytakerbasic<br/><small>order entry</small>"]
    gatewayreplay["gatewayreplay<br/><small>order entry</small>"]
    gatewayrequests["gatewayrequests<br/><small>order entry</small>"]
    gatewaymakersecond["gatewaymakersecond<br/><small>order entry</small>"]
    gatewaytakersecond["gatewaytakersecond<br/><small>order entry</small>"]
    gatewayfixmaker["gatewayfixmaker<br/><small>order entry</small>"]
    gatewayfixtaker["gatewayfixtaker<br/><small>order entry</small>"]
    enginea["enginea<br/><small>matching</small>"]
    engineb["engineb<br/><small>matching</small>"]
    outbound["outbound<br/><small>outbound sequencer</small>"]
    sequencera["sequencera<br/><small>sequencer</small>"]
    sequencerb["sequencerb<br/><small>sequencer</small>"]
    store["store<br/><small>instrument store</small>"]
    day["day<br/><small>trading day</small>"]
    totalview["totalview<br/><small>feed</small>"]
    glimpse["glimpse<br/><small>replay</small>"]
    totalviewtcp["totalviewtcp<br/><small>replay</small>"]
    makerbasic["makerbasic<br/><small>trader</small>"]
    takerbasic["takerbasic<br/><small>trader</small>"]
    replay["replay<br/><small>trader</small>"]
    requests["requests<br/><small>trader</small>"]
    makersecond["makersecond<br/><small>trader</small>"]
    takersecond["takersecond<br/><small>trader</small>"]
    fixmaker["fixmaker<br/><small>trader</small>"]
    fixtaker["fixtaker<br/><small>trader</small>"]
    totalview_out([TotalView Udp])
    clients -->|SoupBin Tcp| gatewaymakerbasic
    clients -->|SoupBin Tcp| gatewaytakerbasic
    clients -->|SoupBin Tcp| gatewayreplay
    clients -->|SoupBin Tcp| gatewayrequests
    clients -->|SoupBin Tcp| gatewaymakersecond
    clients -->|SoupBin Tcp| gatewaytakersecond
    clients -->|SoupBin Tcp| gatewayfixmaker
    clients -->|SoupBin Tcp| gatewayfixtaker
    gatewaymakerbasic -->|ipc ring| sequencera
    gatewaymakerbasic -->|ipc ring| sequencerb
    gatewaytakerbasic -->|ipc ring| sequencera
    gatewaytakerbasic -->|ipc ring| sequencerb
    gatewayreplay -->|ipc ring| sequencera
    gatewayreplay -->|ipc ring| sequencerb
    gatewayrequests -->|ipc ring| sequencera
    gatewayrequests -->|ipc ring| sequencerb
    gatewaymakersecond -->|ipc ring| sequencera
    gatewaymakersecond -->|ipc ring| sequencerb
    gatewaytakersecond -->|ipc ring| sequencera
    gatewaytakersecond -->|ipc ring| sequencerb
    gatewayfixmaker -->|ipc ring| sequencera
    gatewayfixmaker -->|ipc ring| sequencerb
    gatewayfixtaker -->|ipc ring| sequencera
    gatewayfixtaker -->|ipc ring| sequencerb
    day -->|ipc ring| sequencera
    day -->|ipc ring| sequencerb
    day -->|ipc ring| outbound
    store -->|ipc ring| sequencera
    store -->|ipc ring| sequencerb
    sequencera -->|ipc ring| enginea
    sequencerb -->|ipc ring| engineb
    enginea -->|ipc ring| outbound
    engineb -->|ipc ring| outbound
    outbound -->|ipc ring| sequencera
    outbound -->|ipc ring| sequencerb
    outbound -->|ipc ring| gatewaymakerbasic
    outbound -->|ipc ring| gatewaytakerbasic
    outbound -->|ipc ring| gatewayreplay
    outbound -->|ipc ring| gatewayrequests
    outbound -->|ipc ring| gatewaymakersecond
    outbound -->|ipc ring| gatewaytakersecond
    outbound -->|ipc ring| gatewayfixmaker
    outbound -->|ipc ring| gatewayfixtaker
    outbound -->|ipc ring| totalview
    totalview -->|messages ring| glimpse
    totalview -->|messages ring| totalviewtcp
    gatewaymakerbasic -->|messages ring| makerbasic
    makerbasic -->|messages ring| gatewaymakerbasic
    gatewaytakerbasic -->|messages ring| takerbasic
    takerbasic -->|messages ring| gatewaytakerbasic
    gatewayreplay -->|messages ring| replay
    replay -->|messages ring| gatewayreplay
    gatewayrequests -->|messages ring| requests
    requests -->|messages ring| gatewayrequests
    gatewaymakersecond -->|messages ring| makersecond
    makersecond -->|messages ring| gatewaymakersecond
    gatewaytakersecond -->|messages ring| takersecond
    takersecond -->|messages ring| gatewaytakersecond
    gatewayfixmaker -->|messages ring| fixmaker
    fixmaker -->|messages ring| gatewayfixmaker
    gatewayfixtaker -->|messages ring| fixtaker
    fixtaker -->|messages ring| gatewayfixtaker
    totalview -.-> totalview_out
```

The same graph is in `topology.dot`, for a picture rather than a sketch:

```bash
dot -Tsvg topology.dot -o topology.svg
```

Both come from the exchange's own declaration, so neither can go stale against what was built.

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