# Nasdaq Stock Market Production — the single binary

One process. Every component runs on its own thread, and every link between them is a lock-free
queue of framed Ipc messages, each link those of its own route's Ipc, held in this process's own memory: a component hands
bytes to a queue rather than calling the next component.

```
participants --(SoupBin Tcp)--> [gateway] --(ipc)--> [engine] --(ipc)--> [gateway] --> participants
                                                             \--(ipc)--> [feeds] --> Udp + recordings
```

Everything it runs lives in `../common/`: its gateways and sessions, the book, the components themselves
and the queues - and in its venue's protocols directory, where each protocol version it speaks is written
once for every simulator of the venue. This directory holds only the program that wires them together — the same components
the per-process version under `../system/` wires to shared-memory rings instead:
`main.cpp` reads its options (`program/Args.hpp`, into `program/Settings.hpp`'s `program::Options`) and runs
`program/Runner.hpp`, which is the wiring.

## The two modes

Run with no arguments and it takes a **startup run**: a turn is given to one trader, the venue is
allowed to settle, then the next trader acts. Twenty rounds of that, and then it reports what each
trader entered and was told. Because every trader acts alone and the venue settles between turns,
the same orders meet in the same order on every run, whatever the threads' timing — so the counts
it prints are a fixed number that a change either reproduces or does not. **This is the version to
check a change against.**

Run with `--serve` and it is a live venue instead: order entry listens on Tcp, market data goes
out as Udp multicast, the traders run free, and it keeps going until interrupted. Nothing is
deterministic in that mode and nothing is meant to be.

Served, it also keeps its day as it goes - `sequencer.journal`, `day.started`, `gateway.inputs`, `trader.numbers`, `outbound.journal`, `outbound.told`, named in
simulator.ini's `[restart]` - so that stopped part way through it, killed even, it carries the day
on when it is started again in the same directory: the engine is handed the journal first and
makes the same day again, feed and sequence numbers with it. Remove those files to start a new
day. The startup run keeps none of them, so it is still the same every time.

## Build and run

```bash
cmake -S .. -B ../build -DCMAKE_BUILD_TYPE=Release
cmake --build ../build --parallel

../build/nasdaq_simulator                   # the startup run, then a report
../build/nasdaq_simulator --serve           # a live venue, until Ctrl-C
../build/nasdaq_simulator --config my.ini   # endpoints from somewhere else
../build/simulator_tests                 # the Boost.Test suite
```

Endpoints are read from `../simulator.ini` at process start; editing it and restarting is enough,
and no regeneration is needed. Recordings land under `recordings/`.