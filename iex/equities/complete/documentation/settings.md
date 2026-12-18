# Investors Exchange Equities Complete Settings

## Runtime Endpoints

Runtime endpoints are read from simulator.ini at process start:

| Connection | Default |
| --- | --- |
| Order entry (Tcp) | 127.0.0.1:9111 (MakerBasic), 9112 (TakerBasic) |
| Tops feed (Udp multicast) | 233.54.12.11:10101 |
| Deep feed (Udp multicast) | 233.54.12.12:10102 |
| DeepPlus feed (Udp multicast) | 233.54.12.13:10103 |
| DeepSnap snapshot (Tcp) | 127.0.0.1:11479 |
| TopsSnap snapshot (Tcp) | 127.0.0.1:11480 |
| DeepPlusSnap snapshot (Tcp) | 127.0.0.1:11481 |
| DeepGapFill retransmission (Tcp) | 127.0.0.1:11482 |
| TopsGapFill retransmission (Tcp) | 127.0.0.1:11483 |
| DeepPlusGapFill retransmission (Tcp) | 127.0.0.1:11484 |

Recording output (order-entry log, market data captures) lands under `recordings/`.
