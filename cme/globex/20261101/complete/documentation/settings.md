# Cme Globex Complete Settings

## Runtime Endpoints

Runtime endpoints are read from simulator.ini at process start:

| Connection | Default |
| --- | --- |
| Order entry (Tcp) | 127.0.0.1:a port for each of its 22 gateways, below |
| Equity feed (Udp multicast) | 239.255.32.10:24310 |
| EquityOptions feed (Udp multicast) | 239.255.32.11:24311 |
| Rates feed (Udp multicast) | 239.255.32.12:24312 |
| RateOptions feed (Udp multicast) | 239.255.32.13:24313 |
| FxFutures feed (Udp multicast) | 239.255.32.14:24314 |
| CommodityFutures feed (Udp multicast) | 239.255.32.16:24316 |
| EquityFutures318 feed (Udp multicast) | 239.255.32.18:24318 |
| EquityOptions319 feed (Udp multicast) | 239.255.32.19:24319 |
| FxOptions feed (Udp multicast) | 239.255.32.21:24321 |
| Channel324 feed (Udp multicast) | 239.255.32.24:24324 |
| EventBasedContracts feed (Udp multicast) | 239.255.32.29:24329 |
| EventContractsIi feed (Udp multicast) | 239.255.32.33:24333 |
| CbotCommodityFutures feed (Udp multicast) | 239.255.32.40:24340 |
| CbotCommodityOptions feed (Udp multicast) | 239.255.32.41:24341 |
| CbotInterestRateFutures feed (Udp multicast) | 239.255.32.44:24344 |
| CbotInterestRateOptions feed (Udp multicast) | 239.255.32.45:24345 |
| CbotInterestRateFuturesIi feed (Udp multicast) | 239.255.32.48:24348 |
| Channel352 feed (Udp multicast) | 239.255.32.52:24352 |
| Channel353 feed (Udp multicast) | 239.255.32.53:24353 |
| ComexOptions feed (Udp multicast) | 239.255.32.61:24361 |
| NymexCrudeAndCrudeRefinedFutures feed (Udp multicast) | 239.255.32.82:24382 |
| NymexCrudeAndCrudeRefinedOptions feed (Udp multicast) | 239.255.32.83:24383 |
| NymexNatGasAndOtherNonCrudeEnergyFutures feed (Udp multicast) | 239.255.32.86:24386 |
| BmdFutures feed (Udp multicast) | 239.255.32.130:24430 |
| EquityOptions323 feed (Udp multicast) | 239.255.32.23:24323 |
| CbotEquityIndexFutures feed (Udp multicast) | 239.255.32.42:24342 |

The Sbe order entry's gateways, the port each listens on and whose it is:

| Gateway | Port | Whose |
| --- | --- | --- |
| `gateway64` | 12010 | board64 |
| `gateway54` | 12011 | board54 |
| `gateway50` | 12012 | board50 |
| `gateway82` | 12013 | board82 |
| `gateway52` | 12014 | board52 |
| `gateway56` | 12015 | board56 |
| `gateway58` | 12016 | board58 |
| `gateway60` | 12017 | board60 |
| `gateway61` | 12018 | board61 |
| `gateway62` | 12019 | board62 |
| `gateway68` | 12020 | board68 |
| `gateway70` | 12021 | board70 |
| `gateway71` | 12022 | board71 |
| `gateway72` | 12023 | board72 |
| `gateway74` | 12024 | board74 |
| `gateway76` | 12025 | board76 |
| `gateway78` | 12026 | board78 |
| `gateway80` | 12027 | board80 |
| `gateway84` | 12028 | board84 |
| `gateway88` | 12029 | board88 |
| `gateway90` | 12030 | board90 |
| `gatewayconvenience` | 12031 | every engine |

Recording output (order-entry log, market data captures) lands under `recordings/`.
