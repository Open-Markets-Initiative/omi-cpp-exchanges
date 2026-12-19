# Omi C++ Exchanges

[![Build](https://github.com/Open-Markets-Initiative/omi-cpp-exchanges/actions/workflows/build.yml/badge.svg)](https://github.com/Open-Markets-Initiative/omi-cpp-exchanges/actions/workflows/build.yml)

Omi C++ exchanges provide generated exchange simulators for common market data and order entry protocols.

Useful? A star on [this repository](https://github.com/Open-Markets-Initiative/omi-cpp-exchanges "Omi C++ Exchanges") helps others find these simulators.

Each simulator is a standalone C++ project: an order-entry gateway, a price-time matching engine -
trading continuously, or running the venue's trading day - market data feed publishers, the replay
services a client logs into, and traders that exercise the exchange end to end. The components are
generated once and deployed in up to three ways - one process with a thread per component, a
process per component on one host joined by rings in shared memory, and a process per component
across machines joined by Tcp - with the same framed internal messages on every link, whatever
carries it.

## Exchanges

| Simulator | Directory | Matching | Deployments |
| --- | --- | --- | --- |
| Investors Exchange Equities Basic | [iex/equities/basic](iex/equities/basic) | Always open | process |
| Investors Exchange Equities Complete | [iex/equities/complete](iex/equities/complete) | Trading day | process, system, distributed |
| Investors Exchange Equities Open | [iex/equities/open](iex/equities/open) | Always open | process, system, distributed |
| Investors Exchange Equities Production | [iex/equities/production](iex/equities/production) | Trading day | process, system, distributed |
| Nasdaq Stock Market Basic | [nasdaq/equities/basic](nasdaq/equities/basic) | Always open | process |
| Nasdaq Stock Market Complete | [nasdaq/equities/complete](nasdaq/equities/complete) | Trading day | process, system, distributed |
| Nasdaq Stock Market Open | [nasdaq/equities/open](nasdaq/equities/open) | Always open | process, system, distributed |
| Nasdaq Stock Market Production | [nasdaq/equities/production](nasdaq/equities/production) | Trading day | process, system, distributed |
| Nse Futures and Options Basic | [nse/fo/v20260907/basic](nse/fo/v20260907/basic) | Always open | process |
| Nse Futures and Options Complete | [nse/fo/v20260907/complete](nse/fo/v20260907/complete) | Trading day | process, system, distributed |
| Nse Futures and Options | [nse/fo/v20260907/open](nse/fo/v20260907/open) | Always open | process, system, distributed |
| Odx Equities Complete | [odx/equities/complete](odx/equities/complete) | Trading day | process, system, distributed |
| Odx Equities Open | [odx/equities/open](odx/equities/open) | Trading day | process, system, distributed |
| Odx Security Token Complete | [odx/securitytoken/complete](odx/securitytoken/complete) | Trading day | process, system, distributed |
| Odx Security Token Open | [odx/securitytoken/open](odx/securitytoken/open) | Trading day | process, system, distributed |

Each simulator's own ReadMe says how to build and run it, lists every protocol it speaks with its participants and
the role it speaks it in, and links its documentation.

## Protocols

Each protocol the simulators of a directory speak is written once, every version in a directory of its own,
in the protocols directory beside them, which each of them builds against: [iex/equities/protocols](iex/equities/protocols), [nasdaq/equities/protocols](nasdaq/equities/protocols), [nse/fo/v20260907/protocols](nse/fo/v20260907/protocols), [odx/equities/protocols](odx/equities/protocols), [odx/securitytoken/protocols](odx/securitytoken/protocols).
Each one's ReadMe lists every protocol and version, what each holds and which simulators build against it.

## Build

Requirements: C++20, CMake 3.28+, Boost 1.82+

Everything at once - the root CMakeLists.txt builds each exchange and replay in the build of its
own:

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
```

Or one simulator on its own, from its directory, as its ReadMe says.

## Three ways to run a venue

| Version | Where | What it is |
| --- | --- | --- |
| Single process | `<simulator>/process` | one binary, a thread per component, every link a queue in its own memory. It takes turns and settles between them, so its counts are the same every run. |
| One host | `<simulator>/system` | a process per component, every link a ring in shared memory. `launch.sh` makes the rings and brings the components up; `verify.sh` runs it and checks what they carried. |
| Across machines | `<simulator>/distributed` | a process per component, every link Tcp, the matching engine and recovery each a tier of their own. `compose.yaml` runs it as one container per component. |

Every simulator has the single process; the Deployments column above says which have the others.

## Latency

The latency lab is a repository of its own, `omi-latency-lab`, generated from the same
declarations: it reads a capture of a venue running in containers through the venue's own
address table and framing, and reports the matching engine, the fan out, the feed and each
trader's own turn as percentiles, as plots and on a page. The exchanges carry nothing of it.

## Development

Updates are greatly appreciated; however, this entire repository is source generated...including the words you
are reading right now. If you wish to suggest updates, the recommended process is to create an issue with the
changes and an explanation. Time permitting, we will update the declarations and regenerate.

## Testing

Every simulator carries its own tests, which the repository's build runs on every push to main. Please report any
simulator error as an [issue](https://github.com/Open-Markets-Initiative/omi-cpp-exchanges/issues "Omi C++ Exchanges Issues"). Include the simulator, what it was sent,
what it answered, and what the venue's specification says it should have; a link to that specification, or its pdf,
helps.

## Open Markets Initiative

[![Omi](https://github.com/Open-Markets-Initiative/Open-Markets-Initiative/blob/main/About/Images/Logo.png)](https://github.com/Open-Markets-Initiative/Open-Markets-Initiative)

The Open Markets Initiative (Omi) is a group of technologists dedicated to enhancing the stability of electronic
financial markets using modern development methods.

Other generated code can be found at [Omi Projects](https://github.com/Open-Markets-Initiative/Open-Markets-Initiative/tree/main/Projects "Open Markets Initiative Projects"); for Omi rules and regulations, see [Omi Directory](https://github.com/Open-Markets-Initiative/Open-Markets-Initiative "Open Markets Initiative Directory").

Any questions, comments or requests: Open-Markets-Initiative@outlook.com