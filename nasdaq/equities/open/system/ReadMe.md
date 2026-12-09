# Nasdaq Stock Market Open — the components

One process per component, and every link between them a ring in shared memory carrying framed
Nasdaq.NsmEquities.OpenMatchingEngine.Ipc.v2026 messages. The components are the same ones the single binary under `../process/`
runs as threads — they come from `../common/` — so the only difference between the two versions is
what a component writes to.

| Binary | Here | Part | What it is | Reads | Writes |
| --- | --- | --- | --- | --- | --- |
| `nasdaq_system_gatewaymakerbasic` | `gatewaymakerbasic/` | `Nasdaq.NsmEquities.Equities.Open.Ouch.Gateway` | The gateway members enter orders through in OUCH 5.0 over SoupBinTCP: it admits a client's requests, writes each to the engine, and answers the client from the engine's events in OUCH's own messages. | `Nasdaq.NsmEquities.Orders.Ouch.v5.0`: enter_order_message, cancel_order_message, modify_order_message, replace_order_message, mass_cancel_request_message, disable_order_entry_request_message, enable_order_entry_request_message, account_query_message<br>`Nasdaq.NsmEquities.OpenMatchingEngine.Ipc.v2026`: phase_announced_message, order_accepted_message, order_replaced_message, order_refused_message, trade_message, order_rested_message, cancel_pending_message, reduce_refused_message, order_canceled_message, order_reduced_message, order_eliminated_message | `Nasdaq.NsmEquities.OpenMatchingEngine.Ipc.v2026`: new_order_message, cancel_order_message, reduce_order_message, replace_order_message<br>`Nasdaq.NsmEquities.Orders.Ouch.v5.0`: mass_cancel_response_message, disable_order_entry_response_message, enable_order_entry_response_message, rejected_order_message, account_query_response_message, order_accepted_message, replaced_message, order_modified_message, order_executed_message, order_restated_message, order_priority_update_message, cancel_pending_message, cancel_reject_message, aiq_canceled_message, canceled_message |
| `nasdaq_system_gatewaytakerbasic` | `gatewaytakerbasic/` | `Nasdaq.NsmEquities.Equities.Open.Ouch.Gateway` | The gateway members enter orders through in OUCH 5.0 over SoupBinTCP: it admits a client's requests, writes each to the engine, and answers the client from the engine's events in OUCH's own messages. | `Nasdaq.NsmEquities.Orders.Ouch.v5.0`: enter_order_message, cancel_order_message, modify_order_message, replace_order_message, mass_cancel_request_message, disable_order_entry_request_message, enable_order_entry_request_message, account_query_message<br>`Nasdaq.NsmEquities.OpenMatchingEngine.Ipc.v2026`: phase_announced_message, order_accepted_message, order_replaced_message, order_refused_message, trade_message, order_rested_message, cancel_pending_message, reduce_refused_message, order_canceled_message, order_reduced_message, order_eliminated_message | `Nasdaq.NsmEquities.OpenMatchingEngine.Ipc.v2026`: new_order_message, cancel_order_message, reduce_order_message, replace_order_message<br>`Nasdaq.NsmEquities.Orders.Ouch.v5.0`: mass_cancel_response_message, disable_order_entry_response_message, enable_order_entry_response_message, rejected_order_message, account_query_response_message, order_accepted_message, replaced_message, order_modified_message, order_executed_message, order_restated_message, order_priority_update_message, cancel_pending_message, cancel_reject_message, aiq_canceled_message, canceled_message |
| `nasdaq_system_gatewayreplay` | `gatewayreplay/` | `Nasdaq.NsmEquities.Equities.Open.Ouch.Gateway` | The gateway members enter orders through in OUCH 5.0 over SoupBinTCP: it admits a client's requests, writes each to the engine, and answers the client from the engine's events in OUCH's own messages. | `Nasdaq.NsmEquities.Orders.Ouch.v5.0`: enter_order_message, cancel_order_message, modify_order_message, replace_order_message, mass_cancel_request_message, disable_order_entry_request_message, enable_order_entry_request_message, account_query_message<br>`Nasdaq.NsmEquities.OpenMatchingEngine.Ipc.v2026`: phase_announced_message, order_accepted_message, order_replaced_message, order_refused_message, trade_message, order_rested_message, cancel_pending_message, reduce_refused_message, order_canceled_message, order_reduced_message, order_eliminated_message | `Nasdaq.NsmEquities.OpenMatchingEngine.Ipc.v2026`: new_order_message, cancel_order_message, reduce_order_message, replace_order_message<br>`Nasdaq.NsmEquities.Orders.Ouch.v5.0`: mass_cancel_response_message, disable_order_entry_response_message, enable_order_entry_response_message, rejected_order_message, account_query_response_message, order_accepted_message, replaced_message, order_modified_message, order_executed_message, order_restated_message, order_priority_update_message, cancel_pending_message, cancel_reject_message, aiq_canceled_message, canceled_message |
| `nasdaq_system_gatewayrequests` | `gatewayrequests/` | `Nasdaq.NsmEquities.Equities.Open.Ouch.Gateway` | The gateway members enter orders through in OUCH 5.0 over SoupBinTCP: it admits a client's requests, writes each to the engine, and answers the client from the engine's events in OUCH's own messages. | `Nasdaq.NsmEquities.Orders.Ouch.v5.0`: enter_order_message, cancel_order_message, modify_order_message, replace_order_message, mass_cancel_request_message, disable_order_entry_request_message, enable_order_entry_request_message, account_query_message<br>`Nasdaq.NsmEquities.OpenMatchingEngine.Ipc.v2026`: phase_announced_message, order_accepted_message, order_replaced_message, order_refused_message, trade_message, order_rested_message, cancel_pending_message, reduce_refused_message, order_canceled_message, order_reduced_message, order_eliminated_message | `Nasdaq.NsmEquities.OpenMatchingEngine.Ipc.v2026`: new_order_message, cancel_order_message, reduce_order_message, replace_order_message<br>`Nasdaq.NsmEquities.Orders.Ouch.v5.0`: mass_cancel_response_message, disable_order_entry_response_message, enable_order_entry_response_message, rejected_order_message, account_query_response_message, order_accepted_message, replaced_message, order_modified_message, order_executed_message, order_restated_message, order_priority_update_message, cancel_pending_message, cancel_reject_message, aiq_canceled_message, canceled_message |
| `nasdaq_system_engine` | `engine/` | `Nasdaq.NsmEquities.Equities.Open.Matching.Engine` | The matching engine: one engine over every symbol the venue lists, matching what its inbound sequencer hands it by the matching model its trading day names, on the day the venue's schedule runs, and saying what happened to the OUCH gateway and the TotalView feed. | `Nasdaq.NsmEquities.OpenMatchingEngine.Ipc.v2026`: new_order_message, cancel_order_message, phase_request_message, imbalance_request_message, replace_order_message, reduce_order_message, clock_message, book_request_message, break_trade_message, instrument_message | `Nasdaq.NsmEquities.OpenMatchingEngine.Ipc.v2026`: trade_message, order_rested_message, order_canceled_message, order_accepted_message, order_eliminated_message, order_refused_message, order_replaced_message, order_reduced_message, cancel_pending_message, reduce_refused_message, instrument_message, book_order_message, book_end_message |
| `nasdaq_system_sequencer` | `sequencer/` | `Nasdaq.NsmEquities.Equities.Open.Inbound.Sequencer` | The sequencer in front of the matching engine: everything bound for the engine put in one order, each message stamped with its place in that order and the time it was put there, and handed on. | `Nasdaq.NsmEquities.OpenMatchingEngine.Ipc.v2026`: new_order_message, cancel_order_message, phase_request_message, imbalance_request_message, replace_order_message, reduce_order_message, clock_message, book_request_message, break_trade_message, instrument_message | `Nasdaq.NsmEquities.OpenMatchingEngine.Ipc.v2026`: new_order_message, cancel_order_message, phase_request_message, imbalance_request_message, replace_order_message, reduce_order_message, clock_message, book_request_message, break_trade_message, instrument_message |
| `nasdaq_system_store` | `store/` | `Nasdaq.NsmEquities.Equities.Open.Instruments.Store` | The instrument store: each instrument the venue lists said once as it starts, in the Instrument Message, to the sequencer of the engine that trades it, which puts every one in its engine's order before anything else; the engine says each on to the gateways and the feeds. | none | `Nasdaq.NsmEquities.OpenMatchingEngine.Ipc.v2026`: instrument_message |
| `nasdaq_system_totalview` | `totalview/` | `Nasdaq.NsmEquities.Equities.Open.TotalView.Feed` | TotalView-ITCH 5.0 over MoldUDP64, multicast: every displayable order as it rests, executes, is replaced and leaves, every trade and cross, the imbalances and the day's events of the venue, each message made by the transforms from an event of the venue's engines, until End of Messages ends the session. | `Nasdaq.NsmEquities.OpenMatchingEngine.Ipc.v2026`: order_rested_message, trade_message, order_canceled_message, order_replaced_message, order_reduced_message, order_eliminated_message | `Nasdaq.NsmEquities.TotalView.Itch.v5.0.2026`: add_order_no_mpid_attribution_message, add_order_with_mpid_attribution_message, order_delete_message, order_executed_message, order_cancel_message, non_cross_trade_message, order_replace_message |
| `nasdaq_system_glimpse` | `glimpse/` | `Nasdaq.NsmEquities.Equities.Open.Glimpse.Recovery` | GLIMPSE 5.0 over SoupBinTCP: each displayable order as the TotalView feed leaves it, served to a client as it logs in, then End of Snapshot naming the TotalView sequence number to go on from. | `Nasdaq.NsmEquities.TotalView.Itch.v5.0.2026`: add_order_no_mpid_attribution_message, add_order_with_mpid_attribution_message, order_delete_message, order_executed_message, order_cancel_message, non_cross_trade_message, order_replace_message | `Nasdaq.NsmEquities.TotalView.Itch.v5.0.2026`: add_order_no_mpid_attribution_message<br>`Nasdaq.NsmEquities.TotalView.Glimpse.v5.0.2026`: end_of_snapshot_message |
| `nasdaq_system_totalviewtcp` | `totalviewtcp/` | `Nasdaq.NsmEquities.Equities.Open.TotalViewTcp.Recovery` | TotalView-ITCH 5.0 over SoupBinTCP: the TotalView feed's sequenced stream, replayed from the sequence number a client logs in with, then live. | `Nasdaq.NsmEquities.TotalView.Itch.v5.0.2026`: add_order_no_mpid_attribution_message, add_order_with_mpid_attribution_message, order_delete_message, order_executed_message, order_cancel_message, non_cross_trade_message, order_replace_message | `Nasdaq.NsmEquities.TotalView.Itch.v5.0.2026`: add_order_no_mpid_attribution_message, add_order_with_mpid_attribution_message, order_delete_message, order_executed_message, order_cancel_message, non_cross_trade_message, order_replace_message |
| `nasdaq_system_makerbasic` | `makerbasic/` | `Nasdaq.NsmEquities.Equities.Open.Participants` | The simulator's clients and traders of Nasdaq Open: the logins its gateways admit, each with its port's settings, and the traders that trade through them by their strategies. They are the simulator's own, not the venue's. | `Nasdaq.NsmEquities.Orders.Ouch.v5.0`: mass_cancel_response_message, disable_order_entry_response_message, enable_order_entry_response_message, rejected_order_message, account_query_response_message, order_accepted_message, replaced_message, order_modified_message, order_executed_message, order_restated_message, order_priority_update_message, cancel_pending_message, cancel_reject_message, aiq_canceled_message, canceled_message | `Nasdaq.NsmEquities.Orders.Ouch.v5.0`: enter_order_message, cancel_order_message, modify_order_message, replace_order_message, mass_cancel_request_message, disable_order_entry_request_message, enable_order_entry_request_message, account_query_message |
| `nasdaq_system_takerbasic` | `takerbasic/` | `Nasdaq.NsmEquities.Equities.Open.Participants` | The simulator's clients and traders of Nasdaq Open: the logins its gateways admit, each with its port's settings, and the traders that trade through them by their strategies. They are the simulator's own, not the venue's. | `Nasdaq.NsmEquities.Orders.Ouch.v5.0`: mass_cancel_response_message, disable_order_entry_response_message, enable_order_entry_response_message, rejected_order_message, account_query_response_message, order_accepted_message, replaced_message, order_modified_message, order_executed_message, order_restated_message, order_priority_update_message, cancel_pending_message, cancel_reject_message, aiq_canceled_message, canceled_message | `Nasdaq.NsmEquities.Orders.Ouch.v5.0`: enter_order_message, cancel_order_message, modify_order_message, replace_order_message, mass_cancel_request_message, disable_order_entry_request_message, enable_order_entry_request_message, account_query_message |
| `nasdaq_system_replay` | `replay/` | `Nasdaq.NsmEquities.Equities.Open.Participants` | The simulator's clients and traders of Nasdaq Open: the logins its gateways admit, each with its port's settings, and the traders that trade through them by their strategies. They are the simulator's own, not the venue's. | `Nasdaq.NsmEquities.Orders.Ouch.v5.0`: mass_cancel_response_message, disable_order_entry_response_message, enable_order_entry_response_message, rejected_order_message, account_query_response_message, order_accepted_message, replaced_message, order_modified_message, order_executed_message, order_restated_message, order_priority_update_message, cancel_pending_message, cancel_reject_message, aiq_canceled_message, canceled_message | `Nasdaq.NsmEquities.Orders.Ouch.v5.0`: enter_order_message, cancel_order_message, modify_order_message, replace_order_message, mass_cancel_request_message, disable_order_entry_request_message, enable_order_entry_request_message, account_query_message |
| `nasdaq_system_requests` | `requests/` | `Nasdaq.NsmEquities.Equities.Open.Participants` | The simulator's clients and traders of Nasdaq Open: the logins its gateways admit, each with its port's settings, and the traders that trade through them by their strategies. They are the simulator's own, not the venue's. | `Nasdaq.NsmEquities.Orders.Ouch.v5.0`: mass_cancel_response_message, disable_order_entry_response_message, enable_order_entry_response_message, rejected_order_message, account_query_response_message, order_accepted_message, replaced_message, order_modified_message, order_executed_message, order_restated_message, order_priority_update_message, cancel_pending_message, cancel_reject_message, aiq_canceled_message, canceled_message | `Nasdaq.NsmEquities.Orders.Ouch.v5.0`: enter_order_message, cancel_order_message, modify_order_message, replace_order_message, mass_cancel_request_message, disable_order_entry_request_message, enable_order_entry_request_message, account_query_message |
| `nasdaq_rings` | `rings/` | — | makes the links, and removes them: run by `launch.sh`, not by hand | — | — |

A component a part runs is described as its part states it, in the part's own model: what it is, and
the messages it reads and writes, each under the model it is a message of. A row naming no part is a
component that is not a part of its own yet, so nothing states what it reads and writes; it is
described as the generator builds it.

## The topology

```mermaid
flowchart LR
    clients([clients])
    gatewaymakerbasic["gatewaymakerbasic<br/><small>order entry</small>"]
    gatewaytakerbasic["gatewaytakerbasic<br/><small>order entry</small>"]
    gatewayreplay["gatewayreplay<br/><small>order entry</small>"]
    gatewayrequests["gatewayrequests<br/><small>order entry</small>"]
    engine["engine<br/><small>matching</small>"]
    sequencer["sequencer<br/><small>sequencer</small>"]
    store["store<br/><small>instrument store</small>"]
    totalview["totalview<br/><small>feed</small>"]
    glimpse["glimpse<br/><small>replay</small>"]
    totalviewtcp["totalviewtcp<br/><small>replay</small>"]
    makerbasic["makerbasic<br/><small>trader</small>"]
    takerbasic["takerbasic<br/><small>trader</small>"]
    replay["replay<br/><small>trader</small>"]
    requests["requests<br/><small>trader</small>"]
    totalview_out([TotalView Udp])
    clients -->|SoupBin Tcp| gatewaymakerbasic
    clients -->|SoupBin Tcp| gatewaytakerbasic
    clients -->|SoupBin Tcp| gatewayreplay
    clients -->|SoupBin Tcp| gatewayrequests
    gatewaymakerbasic -->|ipc ring| sequencer
    gatewaytakerbasic -->|ipc ring| sequencer
    gatewayreplay -->|ipc ring| sequencer
    gatewayrequests -->|ipc ring| sequencer
    store -->|ipc ring| sequencer
    sequencer -->|ipc ring| engine
    engine -->|ipc ring| gatewaymakerbasic
    engine -->|ipc ring| gatewaytakerbasic
    engine -->|ipc ring| gatewayreplay
    engine -->|ipc ring| gatewayrequests
    engine -->|ipc ring| totalview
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