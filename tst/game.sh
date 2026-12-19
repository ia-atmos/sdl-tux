#!/bin/sh
# The game for the tests: built once per change (out/tux), then run.
#
#   tst/game.sh LEVEL [ARGS]
#
# To play, `atmos game/main LEVEL` (game/main.cfg says what it needs).
ROOT=$(cd "$(dirname "$0")/.." && pwd)
ATMOS=${ATMOS:-$ROOT/../lang/atmos}
BIN=$ROOT/out/tux
cd "$ROOT"
if [ ! -x "$BIN" ] || [ -n "$(find game ../env-sdl/env.atm ../env-sdl/env.cfg "$ATMOS" -newer "$BIN" 2>/dev/null)" ]; then
    mkdir -p out
    "$ATMOS" --emit=exe:"$BIN" game/main || exit 1
fi
exec "$BIN" "$@"
