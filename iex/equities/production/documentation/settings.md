# Investors Exchange Equities Production Settings

## Runtime Endpoints

Runtime endpoints are read from simulator.ini at process start:

| Connection | Default |
| --- | --- |
| Order entry (Tcp) | 127.0.0.1:9211 (MakerBasic), 9212 (TakerBasic) |
| Tops feed, line A (Udp multicast) | 233.54.12.21:10201 |
| Tops feed, line B (Udp multicast) | 233.54.12.31:10211 |
| Deep feed, line A (Udp multicast) | 233.54.12.22:10202 |
| Deep feed, line B (Udp multicast) | 233.54.12.32:10212 |
| DeepPlus feed, line A (Udp multicast) | 233.54.12.23:10203 |
| DeepPlus feed, line B (Udp multicast) | 233.54.12.33:10213 |
| DeepSnap snapshot (Tcp) | 127.0.0.1:11579 |
| TopsSnap snapshot (Tcp) | 127.0.0.1:11580 |
| DeepPlusSnap snapshot (Tcp) | 127.0.0.1:11581 |
| DeepGapFill retransmission (Tcp) | 127.0.0.1:11582 |
| TopsGapFill retransmission (Tcp) | 127.0.0.1:11583 |
| DeepPlusGapFill retransmission (Tcp) | 127.0.0.1:11584 |

Recording output (order-entry log, market data captures) lands under `recordings/`.
