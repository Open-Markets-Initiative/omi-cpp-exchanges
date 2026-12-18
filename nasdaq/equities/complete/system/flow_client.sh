#!/usr/bin/env bash
# Generated flow client run of the Nasdaq Stock Market Complete venue as separate processes (system).
#
# Usage: bash flow_client.sh [build-directory]
#
# Brings the venue up through its own launcher on a copy of its simulator.ini whose every port is moved to 24500 and
# on, one after another, waits for its schedule's Open (30 s; INTERIM: the change is found by its name, Open, as
# nothing the venue declares says which change opens it), runs the flow client against it from outside, and
# brings it down. Exits as the client does: non-zero where any path failed.
set -u

here="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
build="${1:-../build}"
out="$(mktemp)"
scratch="$(mktemp -d)"

awk -v first=24500 '/^port = [0-9]+$/ { print "port = " first + moved++; next } { print }' "$here/../simulator.ini" | sed -e '/^\[restart\]/,/^\[/ s|^\([a-z]*\) = .*|\1 = '"$scratch"'/\1|' > "$scratch/simulator.ini"
export SIM_RING_PREFIX="nasdaq_flow_$$_"

bash "$here/launch.sh" "$build" --config "$scratch/simulator.ini" > "$out" 2>&1 &
launcher=$!

for _ in $(seq 1 480); do grep -q 'components up' "$out" 2>/dev/null && break; kill -0 $launcher 2>/dev/null || break; sleep 0.25; done
if ! grep -q 'components up' "$out" 2>/dev/null; then
    echo "flow client: the venue did not come up within 120 s" >&2
    cat "$out" >&2
    kill -TERM $launcher 2>/dev/null
    exit 2
fi

sleep 32
"$build/flow_client" --config "$scratch/simulator.ini"
result=$?

kill -TERM $launcher 2>/dev/null
for _ in $(seq 1 3240); do kill -0 $launcher 2>/dev/null || break; sleep 0.5; done
rm -f "$out"
rm -rf "$scratch"
exit $result
