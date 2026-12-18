# Nasdaq Stock Market Open Settings

## Runtime Endpoints

Runtime endpoints are read from simulator.ini at process start:

| Connection | Default |
| --- | --- |
| Order entry (Tcp) | 127.0.0.1:15011 (MakerBasic), 15012 (TakerBasic), 15013 (Replay), 15014 (Requests) |
| TotalView feed (Udp multicast) | 233.54.12.111:26477 |
| Glimpse snapshot (Tcp) | 127.0.0.1:15002 |
| TotalViewTcp stream (Tcp) | 127.0.0.1:15003 |

Recording output (order-entry log, market data captures) lands under `recordings/`.
