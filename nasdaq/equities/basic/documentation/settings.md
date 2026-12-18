# Nasdaq Stock Market Basic Settings

## Runtime Endpoints

Runtime endpoints are read from simulator.ini at process start:

| Connection | Default |
| --- | --- |
| Order entry (Tcp) | 127.0.0.1:15011 (MakerBasic), 15012 (TakerBasic), 15013 (TESTER) |
| TotalView feed (Udp multicast) | 233.54.12.111:26477 |

Recording output (order-entry log, market data captures) lands under `recordings/`.
