#!/usr/bin/env bash
# Generated check of the Investors Exchange Equities Production venue as 19 separate processes, joined by rings in shared memory.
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

echo "verify: Investors Exchange Equities Production — system, 19 components, ${seconds}s"

# The venue runs on a copy of its simulator.ini made for the check.
# Its trading day is the startup run's, a second a turn, so a check of seconds sees it open: the
# seconds simulator.ini gives each change are a real day's minutes.
# Its exchange state ([exchange-state]) is kept in that scratch directory too: the check is a first day, and
# an exchange state kept where it runs is neither taken back nor added to.
scratch="$(mktemp -d)"
sed -e '/^\[schedule\]/,/^\[/ s|^preopen = .*|preopen = 0|' \
    -e '/^\[schedule\]/,/^\[/ s|^iexlisted.openinglockin = .*|iexlisted.openinglockin = 3|' \
    -e '/^\[schedule\]/,/^\[/ s|^iexlisted.openinglockout = .*|iexlisted.openinglockout = 4|' \
    -e '/^\[schedule\]/,/^\[/ s|^iexlisted.open = .*|iexlisted.open = 4|' \
    -e '/^\[schedule\]/,/^\[/ s|^noniexlisted.open = .*|noniexlisted.open = 4|' \
    -e '/^\[schedule\]/,/^\[/ s|^iexlisted.halt = .*|iexlisted.halt = 8|' \
    -e '/^\[schedule\]/,/^\[/ s|^iexlisted.accept = .*|iexlisted.accept = 9|' \
    -e '/^\[schedule\]/,/^\[/ s|^iexlisted.resume = .*|iexlisted.resume = 10|' \
    -e '/^\[schedule\]/,/^\[/ s|^iexlisted.preclose = .*|iexlisted.preclose = 14|' \
    -e '/^\[schedule\]/,/^\[/ s|^iexlisted.closinglockout = .*|iexlisted.closinglockout = 18|' \
    -e '/^\[schedule\]/,/^\[/ s|^iexlisted.close = .*|iexlisted.close = 18|' \
    -e '/^\[schedule\]/,/^\[/ s|^noniexlisted.close = .*|noniexlisted.close = 18|' \
    -e '/^\[schedule\]/,/^\[/ s|^end = .*|end = 20|' \
    -e '/^\[exchange-state\]/,/^\[/ s|^directory = .*|directory = '"$scratch"'/exchange-state|' \
    "$here/../simulator.ini" > "$scratch/simulator.ini"

# The rings this check makes are named for it alone, so it counts only its own as left behind.
export SIM_RING_PREFIX="iex_verify_$$_"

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
    for _ in $(seq 1 2400); do kill -0 $launcher 2>/dev/null || break; sleep 0.5; done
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
for _ in $(seq 1 2400); do kill -0 $launcher 2>/dev/null || break; sleep 0.5; done
sleep 1

trades=$(number "iex-engine: stopped" 1)
events=$(number "iex-engine: stopped" 2)
deep_read=$(number "iex-deep: stopped" 1)
tops_read=$(number "iex-tops: stopped" 1)
deepplus_read=$(number "iex-deepplus: stopped" 1)
deep_published=$(number "iex-deep: stopped" 2)
tops_published=$(number "iex-tops: stopped" 2)
deepplus_published=$(number "iex-deepplus: stopped" 2)
deepsnap_held=$(number "iex-deepsnap: stopped" 1)
topssnap_held=$(number "iex-topssnap: stopped" 1)
deepplussnap_held=$(number "iex-deepplussnap: stopped" 1)
deepgapfill_held=$(number "iex-deepgapfill: stopped" 1)
topsgapfill_held=$(number "iex-topsgapfill: stopped" 1)
deepplusgapfill_held=$(number "iex-deepplusgapfill: stopped" 1)
makerbasic_entered=$(number "iex-makerbasic: stopped" 1)
takerbasic_entered=$(number "iex-takerbasic: stopped" 1)
echo "verify: what the venue did"
same "the venue stayed up until it was asked to stop" "$ran" yes
quiet "stopped on its own" "no component stopped on its own"
quiet "launch: killed" "every component stopped when asked, without being killed"
said "launch: down" "the launcher brought it down in order"
said "iex-gatewaymakerbasic: stopped" "gatewaymakerbasic ran and stopped cleanly"
said "iex-gatewaytakerbasic: stopped" "gatewaytakerbasic ran and stopped cleanly"
said "iex-engine: stopped" "engine ran and stopped cleanly"
said "iex-sequencer: stopped" "sequencer ran and stopped cleanly"
said "iex-store: stopped" "store ran and stopped cleanly"
said "iex-exchangestate: stopped" "exchangestate ran and stopped cleanly"
said "iex-operations: stopped" "operations ran and stopped cleanly"
said "iex-listing: stopped" "listing ran and stopped cleanly"
said "iex-tops: stopped" "tops ran and stopped cleanly"
said "iex-deep: stopped" "deep ran and stopped cleanly"
said "iex-deepplus: stopped" "deepplus ran and stopped cleanly"
said "iex-topssnap: stopped" "topssnap ran and stopped cleanly"
said "iex-deepsnap: stopped" "deepsnap ran and stopped cleanly"
said "iex-deepplussnap: stopped" "deepplussnap ran and stopped cleanly"
said "iex-deepgapfill: stopped" "deepgapfill ran and stopped cleanly"
said "iex-topsgapfill: stopped" "topsgapfill ran and stopped cleanly"
said "iex-deepplusgapfill: stopped" "deepplusgapfill ran and stopped cleanly"
said "iex-makerbasic: stopped" "makerbasic ran and stopped cleanly"
said "iex-takerbasic: stopped" "takerbasic ran and stopped cleanly"
echo "verify: what it carried"
atleast "the engine matched trades" "$trades" 1
atleast "the engine emitted events" "$events" 1
same "deep read what the engine emitted" "$deep_read" "$events"
same "deepsnap holds what deep published" "$deepsnap_held" "$deep_published"
same "deepgapfill holds what deep published" "$deepgapfill_held" "$deep_published"
same "tops read what the engine emitted" "$tops_read" "$events"
same "topssnap holds what tops published" "$topssnap_held" "$tops_published"
same "topsgapfill holds what tops published" "$topsgapfill_held" "$tops_published"
same "deepplus read what the engine emitted" "$deepplus_read" "$events"
same "deepplussnap holds what deepplus published" "$deepplussnap_held" "$deepplus_published"
same "deepplusgapfill holds what deepplus published" "$deepplusgapfill_held" "$deepplus_published"
atleast "makerbasic entered orders" "$makerbasic_entered" 1
atleast "takerbasic entered orders" "$takerbasic_entered" 1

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