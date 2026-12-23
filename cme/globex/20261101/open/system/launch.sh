#!/usr/bin/env bash
# The Cme Globex Open venue as separate processes: one per component, joined by rings in shared memory.
#
# Generated — the components it starts, and the order it stops them in, come from the venue itself.
#
# Usage: bash launch.sh [build-directory] [component arguments...]
#
# Runs until interrupted. Ctrl-C stops the components in producer order, so that nothing is left
# on a link whose reader has already gone, and then removes the rings.
set -u

here="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
build="${1:-../build}"
[ $# -gt 0 ] && shift

rings="$build/cme_rings"

if [ ! -x "$rings" ]; then
    echo "launch: no cme_rings in $build — build the tree first:" >&2
    echo "        cmake -S .. -B $build -DCMAKE_BUILD_TYPE=Release && cmake --build $build --parallel" >&2
    exit 1
fi

cd "$build" || exit 1

# The rings' names begin with a prefix of this run's own, which every component and the rings
# binary read: two venues, or one venue run twice at once, share no ring. One already set - a
# check naming the rings it will count - is kept.
export SIM_RING_PREFIX="${SIM_RING_PREFIX:-cme_$$_}"

# The rings first: a component only ever attaches, so they have to be there already. The links
# are a cycle, so there is no start order that would let each component make its own.
"./cme_rings" create || exit 1

# One moment the venue's day began, for every component: what a simulated day counts its time from,
# so the processes' clocks agree. One already set - a restart carrying the day on - is kept.
export SIM_CLOCK_ANCHOR="${SIM_CLOCK_ANCHOR:-$(date +%s%N)}"

# Where each component says it has begun reading its links: one file each, named for it.
reading="$(mktemp -d)" || exit 1

pids=()
names=()

start() {
    echo "launch: starting $1"
    SIM_READING="$reading/$1" "./cme_system_$1" "${@:2}" &
    pids+=($!)
    names+=("$1")
    # Said, so a check asks after this component by its own process rather than by its name, which
    # anything else running - a build of the same venue - may carry too.
    echo "launch: $1 is pid $!"

    # It reads its links before the next one starts.
    for _ in $(seq 1 1200); do
        [ -e "$reading/$1" ] && return 0
        kill -0 "${pids[-1]}" 2>/dev/null || return 0
        sleep 0.1
    done
    echo "launch: $1 is not reading its links after 120 s - starting the rest anyway" >&2
}

# Taking it down. Writers before readers, by the venue's links: each one gone before whoever reads
# from it is asked to stop, so that nothing is still being written to a component that has stopped.
# Each is waited on until it has exited - a loaded machine can take seconds - and only after a
# minute killed, which is said: a component killed did not stop cleanly, whatever it managed to say.
#
# This runs from the signal handler rather than setting a flag for the loop to notice, because a
# flag is only read between sleeps and a venue should come down when it is asked to.
down() {
    # Asked again while it stops them - a second Ctrl-C, a service manager that will not wait - it goes on: a
    # launcher ended here would leave running every component it had not come to yet.
    trap '' INT TERM

    for index in 129 128 127 126 125 124 123 122 121 120 119 118 117 116 115 114 113 112 111 110 109 108 107 106 105 104 103 102 101 100 99 98 97 96 95 94 93 92 91 90 89 88 63 62 61 60 59 58 57 56 55 54 53 52 51 50 49 48 47 46 45 44 43 42 41 40 39 38 37 36 35 34 33 32 31 30 29 28 27 26 25 24 23 22 21 20 19 18 17 16 15 14 13 12 11 10 9 8 7 6 5 4 3 2 1 0 87 86 85 84 83 82 81 80 79 78 77 76 75 74 73 72 71 70 69 68 67 66 65 64; do
        [ "$index" -lt "${#pids[@]}" ] || continue   # asked to stop before it was started
        pid="${pids[$index]}"
        name="${names[$index]}"
        if kill -0 "$pid" 2>/dev/null; then
            echo "launch: stopping $name"
            kill -INT "$pid" 2>/dev/null
            for _ in $(seq 1 600); do kill -0 "$pid" 2>/dev/null || break; sleep 0.1; done
            if kill -0 "$pid" 2>/dev/null; then
                echo "launch: killed $name, still running 60 s after it was asked to stop" >&2
                kill -9 "$pid" 2>/dev/null
            fi
        fi
    done

    wait 2>/dev/null

    # The rings go last, once nothing is holding them.
    "./cme_rings" discard

    # What the components said, each file by its own name, then the directory made for them.
    for name in "${names[@]}"; do rm -f -- "$reading/$name"; done
    rmdir -- "$reading" 2>/dev/null

    echo "launch: down"
    exit 0
}

# From before the first is started, so that one asked to stop while it starts them stops those it has.
trap down INT TERM

# Consumers before producers, so nothing writes to a link nobody is reading yet.
start gateway64 "$@"
start gateway54 "$@"
start gateway50 "$@"
start gateway82 "$@"
start gateway52 "$@"
start gateway56 "$@"
start gateway58 "$@"
start gateway60 "$@"
start gateway61 "$@"
start gateway62 "$@"
start gateway68 "$@"
start gateway70 "$@"
start gateway71 "$@"
start gateway72 "$@"
start gateway74 "$@"
start gateway76 "$@"
start gateway78 "$@"
start gateway80 "$@"
start gateway84 "$@"
start gateway88 "$@"
start gateway90 "$@"
start gatewayconvenience "$@"
start board64 "$@"
start board54 "$@"
start board50 "$@"
start board82 "$@"
start board52 "$@"
start board56 "$@"
start board58 "$@"
start board60 "$@"
start board61 "$@"
start board62 "$@"
start board68 "$@"
start board70 "$@"
start board71 "$@"
start board72 "$@"
start board74 "$@"
start board76 "$@"
start board78 "$@"
start board80 "$@"
start board84 "$@"
start board88 "$@"
start board90 "$@"
start sequencer64 "$@"
start sequencer54 "$@"
start sequencer50 "$@"
start sequencer82 "$@"
start sequencer52 "$@"
start sequencer56 "$@"
start sequencer58 "$@"
start sequencer60 "$@"
start sequencer61 "$@"
start sequencer62 "$@"
start sequencer68 "$@"
start sequencer70 "$@"
start sequencer71 "$@"
start sequencer72 "$@"
start sequencer74 "$@"
start sequencer76 "$@"
start sequencer78 "$@"
start sequencer80 "$@"
start sequencer84 "$@"
start sequencer88 "$@"
start sequencer90 "$@"
start equity "$@"
start equityoptions "$@"
start rates "$@"
start rateoptions "$@"
start fxfutures "$@"
start commodityfutures "$@"
start equityfutures318 "$@"
start equityoptions319 "$@"
start fxoptions "$@"
start channel324 "$@"
start eventbasedcontracts "$@"
start eventcontractsii "$@"
start cbotcommodityfutures "$@"
start cbotcommodityoptions "$@"
start cbotinterestratefutures "$@"
start cbotinterestrateoptions "$@"
start cbotinterestratefuturesii "$@"
start channel352 "$@"
start channel353 "$@"
start comexoptions "$@"
start nymexcrudeandcruderefinedfutures "$@"
start nymexcrudeandcruderefinedoptions "$@"
start nymexnatgasandothernoncrudeenergyfutures "$@"
start bmdfutures "$@"
start makerbasic64 "$@"
start takerbasic64 "$@"
start makerbasic54 "$@"
start takerbasic54 "$@"
start makerbasic50 "$@"
start takerbasic50 "$@"
start makerbasic82 "$@"
start takerbasic82 "$@"
start makerbasic52 "$@"
start takerbasic52 "$@"
start makerbasic56 "$@"
start takerbasic56 "$@"
start makerbasic58 "$@"
start takerbasic58 "$@"
start makerbasic60 "$@"
start takerbasic60 "$@"
start makerbasic61 "$@"
start takerbasic61 "$@"
start makerbasic62 "$@"
start takerbasic62 "$@"
start makerbasic68 "$@"
start takerbasic68 "$@"
start makerbasic70 "$@"
start takerbasic70 "$@"
start makerbasic71 "$@"
start takerbasic71 "$@"
start makerbasic72 "$@"
start takerbasic72 "$@"
start makerbasic74 "$@"
start takerbasic74 "$@"
start makerbasic76 "$@"
start takerbasic76 "$@"
start makerbasic78 "$@"
start takerbasic78 "$@"
start makerbasic80 "$@"
start takerbasic80 "$@"
start makerbasic84 "$@"
start takerbasic84 "$@"
start makerbasic88 "$@"
start takerbasic88 "$@"
start makerbasic90 "$@"
start takerbasic90 "$@"

echo "launch: 130 components up — Ctrl-C to stop"

while :; do
    # A component that dies on its own takes the venue with it: a venue missing one of its parts
    # is not a venue, and carrying on would hide the failure.
    for index in "${!pids[@]}"; do
        if ! kill -0 "${pids[$index]}" 2>/dev/null; then
            wait "${pids[$index]}" 2>/dev/null
            echo "launch: ${names[$index]} stopped on its own (exit $?) — bringing the venue down" >&2
            down
        fi
    done
    sleep 1
done