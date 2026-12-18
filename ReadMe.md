# Omi C++ Exchanges

[![Build](https://github.com/Open-Markets-Initiative/omi-cpp-exchanges/actions/workflows/build.yml/badge.svg)](https://github.com/Open-Markets-Initiative/omi-cpp-exchanges/actions/workflows/build.yml)

[![Omi](https://github.com/Open-Markets-Initiative/Directory/blob/main/About/Images/Logo.png)](https://github.com/Open-Markets-Initiative/Directory)

**Beta**: this repository is an early release - interfaces, generated layouts, and
protocols are still evolving and may change without notice.

Omi C++ exchanges provide generated exchange simulators for common market data and order entry protocols.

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

Each simulator's own ReadMe lists every protocol it speaks with its participants and the role it speaks it in.

## Protocols

Each protocol the simulators of a directory speak is written once, every version in a directory of its own,
in the protocols directory beside them, which each of them builds against: [iex/equities/protocols](iex/equities/protocols), [nasdaq/equities/protocols](nasdaq/equities/protocols), [nse/fo/v20260907/protocols](nse/fo/v20260907/protocols), [odx/equities/protocols](odx/equities/protocols), [odx/securitytoken/protocols](odx/securitytoken/protocols).
Each one's ReadMe lists every protocol and version, what each holds and which simulators build against it.

## Build

Requirements: C++20, CMake 3.28+, Boost 1.82+

Everything at once - the root CMakeLists.txt builds each exchange and replay in the build of its
own that the lines after it use:

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
```

Or one at a time:

```bash
cmake -S iex/equities/basic -B build/iex/equities/basic -DCMAKE_BUILD_TYPE=Release
cmake --build build/iex/equities/basic --parallel
cmake -S iex/equities/complete -B build/iex/equities/complete -DCMAKE_BUILD_TYPE=Release
cmake --build build/iex/equities/complete --parallel
cmake -S iex/equities/open -B build/iex/equities/open -DCMAKE_BUILD_TYPE=Release
cmake --build build/iex/equities/open --parallel
cmake -S iex/equities/production -B build/iex/equities/production -DCMAKE_BUILD_TYPE=Release
cmake --build build/iex/equities/production --parallel
cmake -S nasdaq/equities/basic -B build/nasdaq/equities/basic -DCMAKE_BUILD_TYPE=Release
cmake --build build/nasdaq/equities/basic --parallel
cmake -S nasdaq/equities/complete -B build/nasdaq/equities/complete -DCMAKE_BUILD_TYPE=Release
cmake --build build/nasdaq/equities/complete --parallel
cmake -S nasdaq/equities/open -B build/nasdaq/equities/open -DCMAKE_BUILD_TYPE=Release
cmake --build build/nasdaq/equities/open --parallel
cmake -S nasdaq/equities/production -B build/nasdaq/equities/production -DCMAKE_BUILD_TYPE=Release
cmake --build build/nasdaq/equities/production --parallel
cmake -S nse/fo/v20260907/basic -B build/nse/fo/v20260907/basic -DCMAKE_BUILD_TYPE=Release
cmake --build build/nse/fo/v20260907/basic --parallel
cmake -S nse/fo/v20260907/complete -B build/nse/fo/v20260907/complete -DCMAKE_BUILD_TYPE=Release
cmake --build build/nse/fo/v20260907/complete --parallel
cmake -S nse/fo/v20260907/open -B build/nse/fo/v20260907/open -DCMAKE_BUILD_TYPE=Release
cmake --build build/nse/fo/v20260907/open --parallel
cmake -S odx/equities/complete -B build/odx/equities/complete -DCMAKE_BUILD_TYPE=Release
cmake --build build/odx/equities/complete --parallel
cmake -S odx/equities/open -B build/odx/equities/open -DCMAKE_BUILD_TYPE=Release
cmake --build build/odx/equities/open --parallel
cmake -S odx/securitytoken/complete -B build/odx/securitytoken/complete -DCMAKE_BUILD_TYPE=Release
cmake --build build/odx/securitytoken/complete --parallel
cmake -S odx/securitytoken/open -B build/odx/securitytoken/open -DCMAKE_BUILD_TYPE=Release
cmake --build build/odx/securitytoken/open --parallel
```

## Run

```bash
./build/iex/equities/basic/iex_simulator    # endpoints from iex/equities/basic/simulator.ini (--config <file> to override)
./build/iex/equities/basic/simulator_tests    # Boost.Test suite
./build/iex/equities/complete/iex_simulator    # endpoints from iex/equities/complete/simulator.ini (--config <file> to override)
./build/iex/equities/complete/simulator_tests    # Boost.Test suite
./build/iex/equities/open/iex_simulator    # endpoints from iex/equities/open/simulator.ini (--config <file> to override)
./build/iex/equities/open/simulator_tests    # Boost.Test suite
./build/iex/equities/production/iex_simulator    # endpoints from iex/equities/production/simulator.ini (--config <file> to override)
./build/iex/equities/production/simulator_tests    # Boost.Test suite
./build/nasdaq/equities/basic/nasdaq_simulator    # endpoints from nasdaq/equities/basic/simulator.ini (--config <file> to override)
./build/nasdaq/equities/basic/simulator_tests    # Boost.Test suite
./build/nasdaq/equities/complete/nasdaq_simulator    # endpoints from nasdaq/equities/complete/simulator.ini (--config <file> to override)
./build/nasdaq/equities/complete/simulator_tests    # Boost.Test suite
./build/nasdaq/equities/open/nasdaq_simulator    # endpoints from nasdaq/equities/open/simulator.ini (--config <file> to override)
./build/nasdaq/equities/open/simulator_tests    # Boost.Test suite
./build/nasdaq/equities/production/nasdaq_simulator    # endpoints from nasdaq/equities/production/simulator.ini (--config <file> to override)
./build/nasdaq/equities/production/simulator_tests    # Boost.Test suite
./build/nse/fo/v20260907/basic/nse_simulator    # endpoints from nse/fo/v20260907/basic/simulator.ini (--config <file> to override)
./build/nse/fo/v20260907/basic/simulator_tests    # Boost.Test suite
./build/nse/fo/v20260907/complete/nse_simulator    # endpoints from nse/fo/v20260907/complete/simulator.ini (--config <file> to override)
./build/nse/fo/v20260907/complete/simulator_tests    # Boost.Test suite
./build/nse/fo/v20260907/open/nse_simulator    # endpoints from nse/fo/v20260907/open/simulator.ini (--config <file> to override)
./build/nse/fo/v20260907/open/simulator_tests    # Boost.Test suite
./build/odx/equities/complete/odx_simulator    # endpoints from odx/equities/complete/simulator.ini (--config <file> to override)
./build/odx/equities/complete/simulator_tests    # Boost.Test suite
./build/odx/equities/open/odx_simulator    # endpoints from odx/equities/open/simulator.ini (--config <file> to override)
./build/odx/equities/open/simulator_tests    # Boost.Test suite
./build/odx/securitytoken/complete/odx_simulator    # endpoints from odx/securitytoken/complete/simulator.ini (--config <file> to override)
./build/odx/securitytoken/complete/simulator_tests    # Boost.Test suite
./build/odx/securitytoken/open/odx_simulator    # endpoints from odx/securitytoken/open/simulator.ini (--config <file> to override)
./build/odx/securitytoken/open/simulator_tests    # Boost.Test suite
```

Runtime endpoints (IPs/ports for the order-entry gateway, feed multicast groups, and
snapshot servers) are read from each exchange's simulator.ini at process start; edit and
restart to repoint connections, no regeneration required.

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

Any questions, comments or requests: Open-Markets-Initiative@outlook.com