# Nasdaq Stock Market Open — the components, across machines

One process per component again, but across machines: every link between them is Tcp carrying the
same framed Nasdaq.NsmEquities.OpenMatchingEngine.Ipc.v2026 messages the other two versions carry in a queue and in a ring. The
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

| Binary | Here | Machine | Part | What it is | Reads | Writes |
| --- | --- | --- | --- | --- | --- | --- |
| `nasdaq_distributed_gatewaymakerbasic` | `gatewaymakerbasic/` | `entry` | `Nasdaq.NsmEquities.Equities.Open.Ouch.Gateway` | The gateway members enter orders through in OUCH 5.0 over SoupBinTCP: it admits a client's requests, writes each to the engine, and answers the client from the engine's events in OUCH's own messages. | `Nasdaq.NsmEquities.Orders.Ouch.v5.0`: enter_order_message, cancel_order_message, modify_order_message, replace_order_message, mass_cancel_request_message, disable_order_entry_request_message, enable_order_entry_request_message, account_query_message<br>`Nasdaq.NsmEquities.OpenMatchingEngine.Ipc.v2026`: phase_announced_message, order_accepted_message, order_replaced_message, order_refused_message, trade_message, order_rested_message, cancel_pending_message, reduce_refused_message, order_canceled_message, order_reduced_message, order_eliminated_message | `Nasdaq.NsmEquities.OpenMatchingEngine.Ipc.v2026`: new_order_message, cancel_order_message, reduce_order_message, replace_order_message<br>`Nasdaq.NsmEquities.Orders.Ouch.v5.0`: mass_cancel_response_message, disable_order_entry_response_message, enable_order_entry_response_message, rejected_order_message, account_query_response_message, order_accepted_message, replaced_message, order_modified_message, order_executed_message, order_restated_message, order_priority_update_message, cancel_pending_message, cancel_reject_message, aiq_canceled_message, canceled_message |
| `nasdaq_distributed_gatewaytakerbasic` | `gatewaytakerbasic/` | `entry` | `Nasdaq.NsmEquities.Equities.Open.Ouch.Gateway` | The gateway members enter orders through in OUCH 5.0 over SoupBinTCP: it admits a client's requests, writes each to the engine, and answers the client from the engine's events in OUCH's own messages. | `Nasdaq.NsmEquities.Orders.Ouch.v5.0`: enter_order_message, cancel_order_message, modify_order_message, replace_order_message, mass_cancel_request_message, disable_order_entry_request_message, enable_order_entry_request_message, account_query_message<br>`Nasdaq.NsmEquities.OpenMatchingEngine.Ipc.v2026`: phase_announced_message, order_accepted_message, order_replaced_message, order_refused_message, trade_message, order_rested_message, cancel_pending_message, reduce_refused_message, order_canceled_message, order_reduced_message, order_eliminated_message | `Nasdaq.NsmEquities.OpenMatchingEngine.Ipc.v2026`: new_order_message, cancel_order_message, reduce_order_message, replace_order_message<br>`Nasdaq.NsmEquities.Orders.Ouch.v5.0`: mass_cancel_response_message, disable_order_entry_response_message, enable_order_entry_response_message, rejected_order_message, account_query_response_message, order_accepted_message, replaced_message, order_modified_message, order_executed_message, order_restated_message, order_priority_update_message, cancel_pending_message, cancel_reject_message, aiq_canceled_message, canceled_message |
| `nasdaq_distributed_gatewayreplay` | `gatewayreplay/` | `entry` | `Nasdaq.NsmEquities.Equities.Open.Ouch.Gateway` | The gateway members enter orders through in OUCH 5.0 over SoupBinTCP: it admits a client's requests, writes each to the engine, and answers the client from the engine's events in OUCH's own messages. | `Nasdaq.NsmEquities.Orders.Ouch.v5.0`: enter_order_message, cancel_order_message, modify_order_message, replace_order_message, mass_cancel_request_message, disable_order_entry_request_message, enable_order_entry_request_message, account_query_message<br>`Nasdaq.NsmEquities.OpenMatchingEngine.Ipc.v2026`: phase_announced_message, order_accepted_message, order_replaced_message, order_refused_message, trade_message, order_rested_message, cancel_pending_message, reduce_refused_message, order_canceled_message, order_reduced_message, order_eliminated_message | `Nasdaq.NsmEquities.OpenMatchingEngine.Ipc.v2026`: new_order_message, cancel_order_message, reduce_order_message, replace_order_message<br>`Nasdaq.NsmEquities.Orders.Ouch.v5.0`: mass_cancel_response_message, disable_order_entry_response_message, enable_order_entry_response_message, rejected_order_message, account_query_response_message, order_accepted_message, replaced_message, order_modified_message, order_executed_message, order_restated_message, order_priority_update_message, cancel_pending_message, cancel_reject_message, aiq_canceled_message, canceled_message |
| `nasdaq_distributed_gatewayrequests` | `gatewayrequests/` | `entry` | `Nasdaq.NsmEquities.Equities.Open.Ouch.Gateway` | The gateway members enter orders through in OUCH 5.0 over SoupBinTCP: it admits a client's requests, writes each to the engine, and answers the client from the engine's events in OUCH's own messages. | `Nasdaq.NsmEquities.Orders.Ouch.v5.0`: enter_order_message, cancel_order_message, modify_order_message, replace_order_message, mass_cancel_request_message, disable_order_entry_request_message, enable_order_entry_request_message, account_query_message<br>`Nasdaq.NsmEquities.OpenMatchingEngine.Ipc.v2026`: phase_announced_message, order_accepted_message, order_replaced_message, order_refused_message, trade_message, order_rested_message, cancel_pending_message, reduce_refused_message, order_canceled_message, order_reduced_message, order_eliminated_message | `Nasdaq.NsmEquities.OpenMatchingEngine.Ipc.v2026`: new_order_message, cancel_order_message, reduce_order_message, replace_order_message<br>`Nasdaq.NsmEquities.Orders.Ouch.v5.0`: mass_cancel_response_message, disable_order_entry_response_message, enable_order_entry_response_message, rejected_order_message, account_query_response_message, order_accepted_message, replaced_message, order_modified_message, order_executed_message, order_restated_message, order_priority_update_message, cancel_pending_message, cancel_reject_message, aiq_canceled_message, canceled_message |
| `nasdaq_distributed_engine` | `engine/` | `matching` | `Nasdaq.NsmEquities.Equities.Open.Matching.Engine` | The matching engine: one engine over every symbol the venue lists, matching what its inbound sequencer hands it by the matching model its trading day names, on the day the venue's schedule runs, and saying what happened to the OUCH gateway and the TotalView feed. | `Nasdaq.NsmEquities.OpenMatchingEngine.Ipc.v2026`: new_order_message, cancel_order_message, phase_request_message, imbalance_request_message, replace_order_message, reduce_order_message, clock_message, book_request_message, break_trade_message, instrument_message | `Nasdaq.NsmEquities.OpenMatchingEngine.Ipc.v2026`: trade_message, order_rested_message, order_canceled_message, order_accepted_message, order_eliminated_message, order_refused_message, order_replaced_message, order_reduced_message, cancel_pending_message, reduce_refused_message, instrument_message, book_order_message, book_end_message |
| `nasdaq_distributed_sequencer` | `sequencer/` | `matching` | `Nasdaq.NsmEquities.Equities.Open.Inbound.Sequencer` | The sequencer in front of the matching engine: everything bound for the engine put in one order, each message stamped with its place in that order and the time it was put there, and handed on. | `Nasdaq.NsmEquities.OpenMatchingEngine.Ipc.v2026`: new_order_message, cancel_order_message, phase_request_message, imbalance_request_message, replace_order_message, reduce_order_message, clock_message, book_request_message, break_trade_message, instrument_message | `Nasdaq.NsmEquities.OpenMatchingEngine.Ipc.v2026`: new_order_message, cancel_order_message, phase_request_message, imbalance_request_message, replace_order_message, reduce_order_message, clock_message, book_request_message, break_trade_message, instrument_message |
| `nasdaq_distributed_store` | `store/` | `matching` | `Nasdaq.NsmEquities.Equities.Open.Instruments.Store` | The instrument store: each instrument the venue lists said once as it starts, in the Instrument Message, to the sequencer of the engine that trades it, which puts every one in its engine's order before anything else; the engine says each on to the gateways and the feeds. | none | `Nasdaq.NsmEquities.OpenMatchingEngine.Ipc.v2026`: instrument_message |
| `nasdaq_distributed_totalview` | `totalview/` | `data` | `Nasdaq.NsmEquities.Equities.Open.TotalView.Feed` | TotalView-ITCH 5.0 over MoldUDP64, multicast: every displayable order as it rests, executes, is replaced and leaves, every trade and cross, the imbalances and the day's events of the venue, each message made by the transforms from an event of the venue's engines, until End of Messages ends the session. | `Nasdaq.NsmEquities.OpenMatchingEngine.Ipc.v2026`: order_rested_message, trade_message, order_canceled_message, order_replaced_message, order_reduced_message, order_eliminated_message | `Nasdaq.NsmEquities.TotalView.Itch.v5.0.2026`: add_order_no_mpid_attribution_message, add_order_with_mpid_attribution_message, order_delete_message, order_executed_message, order_cancel_message, non_cross_trade_message, order_replace_message |
| `nasdaq_distributed_glimpse` | `glimpse/` | `recovery` | `Nasdaq.NsmEquities.Equities.Open.Glimpse.Recovery` | GLIMPSE 5.0 over SoupBinTCP: each displayable order as the TotalView feed leaves it, served to a client as it logs in, then End of Snapshot naming the TotalView sequence number to go on from. | `Nasdaq.NsmEquities.TotalView.Itch.v5.0.2026`: add_order_no_mpid_attribution_message, add_order_with_mpid_attribution_message, order_delete_message, order_executed_message, order_cancel_message, non_cross_trade_message, order_replace_message | `Nasdaq.NsmEquities.TotalView.Itch.v5.0.2026`: add_order_no_mpid_attribution_message<br>`Nasdaq.NsmEquities.TotalView.Glimpse.v5.0.2026`: end_of_snapshot_message |
| `nasdaq_distributed_totalviewtcp` | `totalviewtcp/` | `recovery` | `Nasdaq.NsmEquities.Equities.Open.TotalViewTcp.Recovery` | TotalView-ITCH 5.0 over SoupBinTCP: the TotalView feed's sequenced stream, replayed from the sequence number a client logs in with, then live. | `Nasdaq.NsmEquities.TotalView.Itch.v5.0.2026`: add_order_no_mpid_attribution_message, add_order_with_mpid_attribution_message, order_delete_message, order_executed_message, order_cancel_message, non_cross_trade_message, order_replace_message | `Nasdaq.NsmEquities.TotalView.Itch.v5.0.2026`: add_order_no_mpid_attribution_message, add_order_with_mpid_attribution_message, order_delete_message, order_executed_message, order_cancel_message, non_cross_trade_message, order_replace_message |
| `nasdaq_distributed_makerbasic` | `makerbasic/` | `clients` | `Nasdaq.NsmEquities.Equities.Open.Participants` | The simulator's clients and traders of Nasdaq Open: the logins its gateways admit, each with its port's settings, and the traders that trade through them by their strategies. They are the simulator's own, not the venue's. | `Nasdaq.NsmEquities.Orders.Ouch.v5.0`: mass_cancel_response_message, disable_order_entry_response_message, enable_order_entry_response_message, rejected_order_message, account_query_response_message, order_accepted_message, replaced_message, order_modified_message, order_executed_message, order_restated_message, order_priority_update_message, cancel_pending_message, cancel_reject_message, aiq_canceled_message, canceled_message | `Nasdaq.NsmEquities.Orders.Ouch.v5.0`: enter_order_message, cancel_order_message, modify_order_message, replace_order_message, mass_cancel_request_message, disable_order_entry_request_message, enable_order_entry_request_message, account_query_message |
| `nasdaq_distributed_takerbasic` | `takerbasic/` | `clients` | `Nasdaq.NsmEquities.Equities.Open.Participants` | The simulator's clients and traders of Nasdaq Open: the logins its gateways admit, each with its port's settings, and the traders that trade through them by their strategies. They are the simulator's own, not the venue's. | `Nasdaq.NsmEquities.Orders.Ouch.v5.0`: mass_cancel_response_message, disable_order_entry_response_message, enable_order_entry_response_message, rejected_order_message, account_query_response_message, order_accepted_message, replaced_message, order_modified_message, order_executed_message, order_restated_message, order_priority_update_message, cancel_pending_message, cancel_reject_message, aiq_canceled_message, canceled_message | `Nasdaq.NsmEquities.Orders.Ouch.v5.0`: enter_order_message, cancel_order_message, modify_order_message, replace_order_message, mass_cancel_request_message, disable_order_entry_request_message, enable_order_entry_request_message, account_query_message |
| `nasdaq_distributed_replay` | `replay/` | `clients` | `Nasdaq.NsmEquities.Equities.Open.Participants` | The simulator's clients and traders of Nasdaq Open: the logins its gateways admit, each with its port's settings, and the traders that trade through them by their strategies. They are the simulator's own, not the venue's. | `Nasdaq.NsmEquities.Orders.Ouch.v5.0`: mass_cancel_response_message, disable_order_entry_response_message, enable_order_entry_response_message, rejected_order_message, account_query_response_message, order_accepted_message, replaced_message, order_modified_message, order_executed_message, order_restated_message, order_priority_update_message, cancel_pending_message, cancel_reject_message, aiq_canceled_message, canceled_message | `Nasdaq.NsmEquities.Orders.Ouch.v5.0`: enter_order_message, cancel_order_message, modify_order_message, replace_order_message, mass_cancel_request_message, disable_order_entry_request_message, enable_order_entry_request_message, account_query_message |
| `nasdaq_distributed_requests` | `requests/` | `clients` | `Nasdaq.NsmEquities.Equities.Open.Participants` | The simulator's clients and traders of Nasdaq Open: the logins its gateways admit, each with its port's settings, and the traders that trade through them by their strategies. They are the simulator's own, not the venue's. | `Nasdaq.NsmEquities.Orders.Ouch.v5.0`: mass_cancel_response_message, disable_order_entry_response_message, enable_order_entry_response_message, rejected_order_message, account_query_response_message, order_accepted_message, replaced_message, order_modified_message, order_executed_message, order_restated_message, order_priority_update_message, cancel_pending_message, cancel_reject_message, aiq_canceled_message, canceled_message | `Nasdaq.NsmEquities.Orders.Ouch.v5.0`: enter_order_message, cancel_order_message, modify_order_message, replace_order_message, mass_cancel_request_message, disable_order_entry_request_message, enable_order_entry_request_message, account_query_message |

A component a part runs is described as its part states it, in the part's own model: what it is, and
the messages it reads and writes, each under the model it is a message of. A row naming no part is a
component that is not a part of its own yet, so nothing states what it reads and writes; it is
described as the generator builds it.

## The topology

```mermaid
flowchart LR
    clients([clients])
    subgraph tier_entry[entry]
    gatewaymakerbasic["gatewaymakerbasic<br/><small>order entry</small>"]
    gatewaytakerbasic["gatewaytakerbasic<br/><small>order entry</small>"]
    gatewayreplay["gatewayreplay<br/><small>order entry</small>"]
    gatewayrequests["gatewayrequests<br/><small>order entry</small>"]
    end
    subgraph tier_matching[matching]
    engine["engine<br/><small>matching</small>"]
    sequencer["sequencer<br/><small>sequencer</small>"]
    store["store<br/><small>instrument store</small>"]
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
    end
    totalview_out([TotalView Udp])
    clients -->|SoupBin Tcp| gatewaymakerbasic
    clients -->|SoupBin Tcp| gatewaytakerbasic
    clients -->|SoupBin Tcp| gatewayreplay
    clients -->|SoupBin Tcp| gatewayrequests
    gatewaymakerbasic -->|ipc Tcp| sequencer
    gatewaytakerbasic -->|ipc Tcp| sequencer
    gatewayreplay -->|ipc Tcp| sequencer
    gatewayrequests -->|ipc Tcp| sequencer
    store -->|ipc Tcp| sequencer
    sequencer -->|ipc Tcp| engine
    engine -->|ipc Tcp| gatewaymakerbasic
    engine -->|ipc Tcp| gatewaytakerbasic
    engine -->|ipc Tcp| gatewayreplay
    engine -->|ipc Tcp| gatewayrequests
    engine -->|ipc Tcp| totalview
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