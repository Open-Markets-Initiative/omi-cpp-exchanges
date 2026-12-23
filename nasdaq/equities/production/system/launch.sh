#!/usr/bin/env bash
# The Nasdaq Stock Market Production venue as separate processes: one per component, joined by rings in shared memory.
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

# The rings' names begin with a prefix of this run's own, which every component and the rings
# binary read: two venues, or one venue run twice at once, share no ring. One already set - a
# check naming the rings it will count - is kept.
export SIM_RING_PREFIX="${SIM_RING_PREFIX:-nasdaq_$$_}"

# The rings first: a component only ever attaches, so they have to be there already. The links
# are a cycle, so there is no start order that would let each component make its own.
"./nasdaq_rings" create || exit 1

# One moment the venue's day began, for every component: what a simulated day counts its time from,
# so the processes' clocks agree. One already set - a restart carrying the day on - is kept.
export SIM_CLOCK_ANCHOR="${SIM_CLOCK_ANCHOR:-$(date +%s%N)}"

# Where each component says it has begun reading its links: one file each, named for it.
reading="$(mktemp -d)" || exit 1

pids=()
names=()

start() {
    echo "launch: starting $1"
    SIM_READING="$reading/$1" "./nasdaq_system_$1" "${@:2}" &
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

    for index in 29 7 28 6 17 15 27 26 25 24 23 22 16 14 13 12 11 10 9 8 5 4 3 2 1 0 18 21 20 19; do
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
    "./nasdaq_rings" discard

    # What the components said, each file by its own name, then the directory made for them.
    for name in "${names[@]}"; do rm -f -- "$reading/$name"; done
    rmdir -- "$reading" 2>/dev/null

    echo "launch: down"
    exit 0
}

# From before the first is started, so that one asked to stop while it starts them stops those it has.
trap down INT TERM

# Consumers before producers, so nothing writes to a link nobody is reading yet.
start gatewaymakerbasic "$@"
start gatewaytakerbasic "$@"
start gatewayreplay "$@"
start gatewayrequests "$@"
start gatewaymakersecond "$@"
start gatewaytakersecond "$@"
start gatewayfixmaker "$@"
start gatewayfixtaker "$@"
start gatewayfixmakerorders "$@"
start gatewayfixtakerorders "$@"
start boarda "$@"
start boardb "$@"
start outbound "$@"
start sequencera "$@"
start sequencerb "$@"
start store "$@"
start exchangestate "$@"
start operations "$@"
start totalview "$@"
start glimpse "$@"
start totalviewtcp "$@"
start totalviewrerequest "$@"
start makerbasic "$@"
start takerbasic "$@"
start replay "$@"
start requests "$@"
start makersecond "$@"
start takersecond "$@"
start fixmaker "$@"
start fixtaker "$@"

echo "launch: 30 components up — Ctrl-C to stop"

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