#!/bin/sh
# Builds the runner with no screen once, and plays a level:
#
#   tst/play.sh LEVEL TICKS [INPUT]         (see tst/play.atm)
ROOT=$(cd "$(dirname "$0")/.." && pwd)
ATMOS=${ATMOS:-$ROOT/../lang/atmos}
BIN=$ROOT/out/play
cd "$ROOT"
if [ ! -x "$BIN" ] || [ -n "$(find game tst/play.atm "$ATMOS" -newer "$BIN" 2>/dev/null)" ]; then
    mkdir -p out
    "$ATMOS" --emit=exe:"$BIN" tst/play || exit 1       # tst/play.cfg
fi
# the seeds of the random numbers, as tools/bench/official.sh gives them
export TUX_SEED=${TUX_SEED:-1} TUX_GSEED=${TUX_GSEED:-1}
exec "$BIN" "$@"
