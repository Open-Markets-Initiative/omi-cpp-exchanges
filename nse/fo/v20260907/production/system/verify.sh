#!/usr/bin/env bash
# Generated check of the Nse Futures and Options Production venue as 12 separate processes, joined by rings in shared memory.
#
# Usage: bash verify.sh [build-directory] [seconds]
#
# Brings the venue up through its own launcher, lets it trade, brings it down, and reads what each
# component said on the way out. Exits non-zero if anything did not add up, so it can be a step in
# a build rather than something someone looks at.
set -u

here="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
build="${1:-../build}"
seconds="${2:-8}"
out="$(mktemp)"
pass=0
fail=0

ok()   { pass=$((pass + 1)); echo "  ok    $1"; }
bad()  { fail=$((fail + 1)); echo "  FAIL  $1"; }

# Did anything say this? Each component names itself, so this is how one asks whether a particular
# component got as far as stopping cleanly.
said()  { if grep -q -- "$1" "$out"; then ok "$2"; else bad "$2 — nothing said '$1'"; fi; }

# And its opposite, for the things that should never be said at all.
quiet() { if grep -q -- "$1" "$out"; then bad "$2 — $(grep -c -- "$1" "$out") line(s)"; else ok "$2"; fi; }

same()    { if [ -n "$2" ] && [ "$2" = "$3" ]; then ok "$1 ($2)"; else bad "$1 — $2 is not $3"; fi; }
atleast() { if [ -n "$2" ] && [ "$2" -ge "$3" ] 2>/dev/null; then ok "$1 ($2)"; else bad "$1 — $2 is not $3 or more"; fi; }

# The nth number on the line that said something, with the saying itself cut off first so that a
# component whose own name has a digit in it does not count as one.
number() { grep -m1 -- "$1" "$out" | sed "s/.*$1//" | grep -oE '[0-9]+' | sed -n "$2p"; }

# How many of this run's components are still running: by the processes the launcher said it
# started, not by their names, which another run or a build of the same venue may share.
running() {
    local left=0
    for pid in $(sed -n 's/^launch: .* is pid \([0-9][0-9]*\)$/\1/p' "$out"); do
        kill -0 "$pid" 2>/dev/null && left=$((left + 1))
    done
    echo "$left"
}

echo "verify: Nse Futures and Options Production — system, 12 components, ${seconds}s"

# The venue runs on a copy of its simulator.ini made for the check.
# Its trading day is the startup run's, a second a turn, so a check of seconds sees it open: the
# seconds simulator.ini gives each change are a real day's minutes.
# None is made at random past its second, as a real day's auctions end: the check would stop first.
# It carries on a day it kept, and this is a check of a new one: its [restart] files are in a
# scratch directory of the check's own, so a day kept where it runs is left as it is.
scratch="$(mktemp -d)"
sed -e '/^\[day\]/,/^\[/ s|^preopen = .*|preopen = 0|' \
    -e '/^\[day\]/,/^\[/ s|^limitonly = .*|limitonly = 3|' \
    -e '/^\[day\]/,/^\[/ s|^entryclose = .*|entryclose = 5\nentryclose-within = 0|' \
    -e '/^\[day\]/,/^\[/ s|^ordermatching = .*|ordermatching = 6|' \
    -e '/^\[day\]/,/^\[/ s|^open = .*|open = 7|' \
    -e '/^\[day\]/,/^\[/ s|^closingrangehalfhour = .*|closingrangehalfhour = 15|' \
    -e '/^\[day\]/,/^\[/ s|^closingrangewindow = .*|closingrangewindow = 16|' \
    -e '/^\[day\]/,/^\[/ s|^lasthalfhour = .*|lasthalfhour = 17|' \
    -e '/^\[day\]/,/^\[/ s|^closingrange = .*|closingrange = 17|' \
    -e '/^\[day\]/,/^\[/ s|^close = .*|close = 18|' \
    -e '/^\[restart\]/,/^\[/ s|^\([a-z]*\) = .*|\1 = '"$scratch"'/\1|' \
    "$here/../simulator.ini" > "$scratch/simulator.ini"

# The rings this check makes are named for it alone, so it counts only its own as left behind.
export SIM_RING_PREFIX="nse_verify_$$_"

bash "$here/launch.sh" "$build" --config "$scratch/simulator.ini" > "$out" 2>&1 &
launcher=$!

# Up: the launcher says so once it has started every component. A loaded machine can take a while,
# so it is given two minutes; one that never says so is a failure of its own, named, not a run of
# seconds that sees nothing.
for _ in $(seq 1 480); do grep -q 'components up' "$out" 2>/dev/null && break; kill -0 $launcher 2>/dev/null || break; sleep 0.25; done

if ! grep -q 'components up' "$out" 2>/dev/null || ! kill -0 $launcher 2>/dev/null; then
    echo "verify: the venue did not come up within 120 s" >&2
    cat "$out" >&2
    kill -TERM $launcher 2>/dev/null
    for _ in $(seq 1 1560); do kill -0 $launcher 2>/dev/null || break; sleep 0.5; done
    exit 1
fi

sleep "$seconds"

# Whether the venue was still up when it was asked to stop: a component that died on its own takes
# the venue down with it, which the launcher says by name (checked below).
kill -0 $launcher 2>/dev/null && ran=yes || ran=no

# SIGTERM, not SIGINT: a script started as a background job inherits SIGINT ignored, and bash
# cannot trap a signal that was ignored when it started. The launcher waits for each component to
# exit, a minute at most each, so it is waited on for as long as that could take.
kill -TERM $launcher 2>/dev/null

# And asked again once it has begun, as a second Ctrl-C asks it: it still stops every component (checked below).
for _ in $(seq 1 200); do grep -q 'launch: stopping' "$out" 2>/dev/null && break; kill -0 $launcher 2>/dev/null || break; sleep 0.05; done
kill -TERM $launcher 2>/dev/null
for _ in $(seq 1 1560); do kill -0 $launcher 2>/dev/null || break; sleep 0.5; done
sleep 1

trades=$(number "nse-engine: stopped" 1)
events=$(number "nse-engine: stopped" 2)
mtbt_told=$(number "nse-engine: wrote to mtbt" 1)
mtbt_read=$(number "nse-mtbt: stopped" 1)
mtbt_published=$(number "nse-mtbt: stopped" 2)
recovery_held=$(number "nse-recovery: stopped" 1)
snapshot_held=$(number "nse-snapshot: stopped" 1)
makerbasic_entered=$(number "nse-makerbasic: stopped" 1)
takerbasic_entered=$(number "nse-takerbasic: stopped" 1)
directmaker_entered=$(number "nse-directmaker: stopped" 1)
makerbasic_answered=$(number "nse-makerbasic: cancels answered" 1)
makerbasic_canceled=$(number "nse-makerbasic: cancels answered" 2)
makerbasic_confirmed=$(number "nse-makerbasic: cancels answered" 3)
takerbasic_answered=$(number "nse-takerbasic: cancels answered" 1)
takerbasic_canceled=$(number "nse-takerbasic: cancels answered" 2)
takerbasic_confirmed=$(number "nse-takerbasic: cancels answered" 3)
directmaker_answered=$(number "nse-directmaker: cancels answered" 1)
directmaker_canceled=$(number "nse-directmaker: cancels answered" 2)
directmaker_confirmed=$(number "nse-directmaker: cancels answered" 3)
echo "verify: what the venue did"
same "the venue stayed up until it was asked to stop" "$ran" yes
quiet "stopped on its own" "no component stopped on its own"
quiet "launch: killed" "every component stopped when asked, without being killed"
said "launch: down" "the launcher brought it down in order"
said "nse-gateway: stopped" "gateway ran and stopped cleanly"
said "nse-gatewaynnfdirect: stopped" "gatewaynnfdirect ran and stopped cleanly"
said "nse-engine: stopped" "engine ran and stopped cleanly"
said "nse-sequencer: stopped" "sequencer ran and stopped cleanly"
said "nse-operations: stopped" "operations ran and stopped cleanly"
said "nse-scheduler: stopped" "scheduler ran and stopped cleanly"
said "nse-mtbt: stopped" "mtbt ran and stopped cleanly"
said "nse-recovery: stopped" "recovery ran and stopped cleanly"
said "nse-snapshot: stopped" "snapshot ran and stopped cleanly"
said "nse-makerbasic: stopped" "makerbasic ran and stopped cleanly"
said "nse-takerbasic: stopped" "takerbasic ran and stopped cleanly"
said "nse-directmaker: stopped" "directmaker ran and stopped cleanly"
echo "verify: what it carried"
atleast "the engine matched trades" "$trades" 1
atleast "the engine emitted events" "$events" 1
same "mtbt read what the engine wrote to it" "$mtbt_read" "$mtbt_told"
same "recovery holds what mtbt published" "$recovery_held" "$mtbt_published"
same "snapshot holds what mtbt published" "$snapshot_held" "$mtbt_published"
atleast "makerbasic entered orders" "$makerbasic_entered" 1
atleast "takerbasic entered orders" "$takerbasic_entered" 1
atleast "directmaker entered orders" "$directmaker_entered" 1
same "makerbasic had every cancel answered under the number its order was confirmed with" "$makerbasic_answered" "$makerbasic_canceled"
if [ "${makerbasic_canceled:-0}" -gt 0 ]; then atleast "makerbasic had cancels confirmed" "$makerbasic_confirmed" 1; fi
same "takerbasic had every cancel answered under the number its order was confirmed with" "$takerbasic_answered" "$takerbasic_canceled"
if [ "${takerbasic_canceled:-0}" -gt 0 ]; then atleast "takerbasic had cancels confirmed" "$takerbasic_confirmed" 1; fi
same "directmaker had every cancel answered under the number its order was confirmed with" "$directmaker_answered" "$directmaker_canceled"
if [ "${directmaker_canceled:-0}" -gt 0 ]; then atleast "directmaker had cancels confirmed" "$directmaker_confirmed" 1; fi

echo "verify: what it did not lose"
quiet "gap(s) on" "no link reported a gap"
quiet "still on its links" "every component read what was on its way to it before it stopped"
same "components left running" "$(running)" 0
same "rings left in /dev/shm" "$(ls /dev/shm 2>/dev/null | grep -c "^${SIM_RING_PREFIX}" || true)" 0

echo "verify: $pass ok, $fail failed"

# What the venue said is kept where something failed, beside the build, so the failure can be read
# after the run rather than only reasoned about: which component stopped, how, and what it said.
if [ "$fail" -ne 0 ]; then
    kept="$build/verify-system.log"
    cp -- "$out" "$kept" && echo "verify: what the venue said is kept in $kept"
    grep -E 'launch: (killed|.* stopped on its own)|still on its links|: [a-z]+ error|cannot|refus' "$out" | head -20
fi

rm -f "$out"
rm -rf "$scratch"
[ "$fail" -eq 0 ]