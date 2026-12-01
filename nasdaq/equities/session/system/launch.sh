#!/usr/bin/env bash
# The Nasdaq Stock Market Session venue as separate processes: one per component, joined by rings in shared memory.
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

rings="$build/nasdaq_rings"

if [ ! -x "$rings" ]; then
    echo "launch: no nasdaq_rings in $build — build the tree first:" >&2
    echo "        cmake -S .. -B $build -DCMAKE_BUILD_TYPE=Release && cmake --build $build --parallel" >&2
    exit 1
fi

cd "$build" || exit 1

# The rings first: a component only ever attaches, so they have to be there already. The links
# are a cycle, so there is no start order that would let each component make its own.
"./nasdaq_rings" create || exit 1

# Where each component says it has begun reading its links: one file each, named for it.
reading="$(mktemp -d)" || exit 1

# One moment the venue's day began, for every component: what a simulated day counts its time from,
# so the processes' clocks agree. One already set - a restart carrying the day on - is kept.
export SIM_CLOCK_ANCHOR="${SIM_CLOCK_ANCHOR:-$(date +%s%N)}"

pids=()
names=()

start() {
    echo "launch: starting $1"
    SIM_READING="$reading/$1" "./nasdaq_system_$1" "${@:2}" &
    pids+=($!)
    names+=("$1")

    # It reads its links before the next one starts.
    for _ in $(seq 1 1200); do
        [ -e "$reading/$1" ] && return 0
        kill -0 "${pids[-1]}" 2>/dev/null || return 0
        sleep 0.1
    done
    echo "launch: $1 is not reading its links after 120 s - starting the rest anyway" >&2
}

# Consumers before producers, so nothing writes to a link nobody is reading yet.
start gatewaymakerbasic "$@"
start gatewaytakerbasic "$@"
start gatewayreplay "$@"
start gatewayrequests "$@"
start gatewaymakersecond "$@"
start gatewaytakersecond "$@"
start gatewayfixmaker "$@"
start gatewayfixtaker "$@"
start engine "$@"
start sequencer "$@"
start store "$@"
start day "$@"
start totalview "$@"
start glimpse "$@"
start totalviewtcp "$@"
start makerbasic "$@"
start takerbasic "$@"
start replay "$@"
start requests "$@"
start makersecond "$@"
start takersecond "$@"
start fixmaker "$@"
start fixtaker "$@"

# Taking it down. Producer order: each one quiet before whoever reads from it goes, so that
# nothing is still being written to a component that has already stopped.
#
# This runs from the signal handler rather than setting a flag for the loop to notice, because a
# flag is only read between sleeps and a venue should come down when it is asked to.
down() {
    trap - INT TERM

    for index in 22 21 20 19 18 17 16 15 14 13 12 11 10 9 8 7 6 5 4 3 2 1 0; do
        pid="${pids[$index]}"
        name="${names[$index]}"
        if kill -0 "$pid" 2>/dev/null; then
            echo "launch: stopping $name"
            kill -INT "$pid" 2>/dev/null
            for _ in $(seq 1 50); do kill -0 "$pid" 2>/dev/null || break; sleep 0.1; done
            kill -9 "$pid" 2>/dev/null
        fi
    done

    wait 2>/dev/null

    # The rings go last, once nothing is holding them.
    "./nasdaq_rings" discard

    # What the components said, each file by its own name, then the directory made for them.
    for name in "${names[@]}"; do rm -f -- "$reading/$name"; done
    rmdir -- "$reading" 2>/dev/null
    echo "launch: down"
    exit 0
}

trap down INT TERM

echo "launch: 23 components up — Ctrl-C to stop"

while :; do
    # A component that dies on its own takes the venue with it: a venue missing one of its parts
    # is not a venue, and carrying on would hide the failure.
    for index in "${!pids[@]}"; do
        if ! kill -0 "${pids[$index]}" 2>/dev/null; then
            echo "launch: ${names[$index]} stopped on its own — bringing the venue down" >&2
            down
        fi
    done
    sleep 1
done