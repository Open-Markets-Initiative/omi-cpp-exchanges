# Investors Exchange Equities Open Settings

## Runtime Endpoints

Runtime endpoints are read from simulator.ini at process start:

| Connection | Default |
| --- | --- |
| Order entry (Tcp) | 127.0.0.1:9011 (MakerBasic), 9012 (TakerBasic) |
| Tops feed (Udp multicast) | 233.54.12.1:10001 |
| Deep feed (Udp multicast) | 233.54.12.2:10002 |
| DeepPlus feed (Udp multicast) | 233.54.12.3:10003 |
| DeepSnap snapshot (Tcp) | 127.0.0.1:11379 |
| TopsSnap snapshot (Tcp) | 127.0.0.1:11380 |
| DeepPlusSnap snapshot (Tcp) | 127.0.0.1:11381 |

Recording output (order-entry log, market data captures) lands under `recordings/`.
