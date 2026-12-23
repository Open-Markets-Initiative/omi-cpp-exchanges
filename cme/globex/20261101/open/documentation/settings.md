# Cme Globex Open Settings

## Runtime Endpoints

Runtime endpoints are read from simulator.ini at process start:

| Connection | Default |
| --- | --- |
| Order entry (Tcp) | 127.0.0.1:a port for each of its 22 gateways, below |
| Equity feed (Udp multicast) | 239.255.31.10:14310 |
| EquityOptions feed (Udp multicast) | 239.255.31.11:14311 |
| Rates feed (Udp multicast) | 239.255.31.12:14312 |
| RateOptions feed (Udp multicast) | 239.255.31.13:14313 |
| FxFutures feed (Udp multicast) | 239.255.31.14:14314 |
| CommodityFutures feed (Udp multicast) | 239.255.31.16:14316 |
| EquityFutures318 feed (Udp multicast) | 239.255.31.18:14318 |
| EquityOptions319 feed (Udp multicast) | 239.255.31.19:14319 |
| FxOptions feed (Udp multicast) | 239.255.31.21:14321 |
| Channel324 feed (Udp multicast) | 239.255.31.24:14324 |
| EventBasedContracts feed (Udp multicast) | 239.255.31.29:14329 |
| EventContractsIi feed (Udp multicast) | 239.255.31.33:14333 |
| CbotCommodityFutures feed (Udp multicast) | 239.255.31.40:14340 |
| CbotCommodityOptions feed (Udp multicast) | 239.255.31.41:14341 |
| CbotInterestRateFutures feed (Udp multicast) | 239.255.31.44:14344 |
| CbotInterestRateOptions feed (Udp multicast) | 239.255.31.45:14345 |
| CbotInterestRateFuturesIi feed (Udp multicast) | 239.255.31.48:14348 |
| Channel352 feed (Udp multicast) | 239.255.31.52:14352 |
| Channel353 feed (Udp multicast) | 239.255.31.53:14353 |
| ComexOptions feed (Udp multicast) | 239.255.31.61:14361 |
| NymexCrudeAndCrudeRefinedFutures feed (Udp multicast) | 239.255.31.82:14382 |
| NymexCrudeAndCrudeRefinedOptions feed (Udp multicast) | 239.255.31.83:14383 |
| NymexNatGasAndOtherNonCrudeEnergyFutures feed (Udp multicast) | 239.255.31.86:14386 |
| BmdFutures feed (Udp multicast) | 239.255.31.130:14430 |

The Sbe order entry's gateways, the port each listens on and whose it is:

| Gateway | Port | Whose |
| --- | --- | --- |
| `gateway64` | 11010 | board64 |
| `gateway54` | 11011 | board54 |
| `gateway50` | 11012 | board50 |
| `gateway82` | 11013 | board82 |
| `gateway52` | 11014 | board52 |
| `gateway56` | 11015 | board56 |
| `gateway58` | 11016 | board58 |
| `gateway60` | 11017 | board60 |
| `gateway61` | 11018 | board61 |
| `gateway62` | 11019 | board62 |
| `gateway68` | 11020 | board68 |
| `gateway70` | 11021 | board70 |
| `gateway71` | 11022 | board71 |
| `gateway72` | 11023 | board72 |
| `gateway74` | 11024 | board74 |
| `gateway76` | 11025 | board76 |
| `gateway78` | 11026 | board78 |
| `gateway80` | 11027 | board80 |
| `gateway84` | 11028 | board84 |
| `gateway88` | 11029 | board88 |
| `gateway90` | 11030 | board90 |
| `gatewayconvenience` | 11031 | every engine |

Recording output (order-entry log, market data captures) lands under `recordings/`.
