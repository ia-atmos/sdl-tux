# Sizes

Non-blank lines, original (SuperTux v0.7.0, `src/`, `.cpp` and `.hpp`)
against the port (`game/`), at `d13e9dd`. Counted with
`grep -cv '^\s*$'`.

The original files hold more than the slice: the editor, the
serialization of the objects, the network of the scripting (Squirrel
bindings), the frozen and burning badguys, the sounds. The port has
only what the slice runs. So the ratio of a row is an upper bound of
what the port saves, not a measure of the language alone.

| Unit | Original | Lines | Port | Lines |
|---|---|---|---|---|
| The player | `object/player.*` | 3379 | `player.atm`, `tuxdraw.atm`, `controller.atm` | 2134 |
| Collisions and physic | `collision/*`, `supertux/physic.*`, `math/aatriangle.hpp` | 1885 | `coll.atm`, `rect.atm` | 1197 |
| The base of the badguys, the explosion | `badguy/badguy.*`, `badguy/walking_badguy.*`, `object/explosion.*` | 2115 | `badguy.atm` | 864 |
| The classes of badguys | `snowball`, `smartball`, `mrbomb`, `mriceblock`, `stalactite`, `jumpy`, `spiky`, `sspiky`, `flyingsnowball`, `bouncing_snowball` | 2103 | `bad/*.atm` | 711 |
| The camera | `object/camera.*` | 1007 | `camera.atm` | 185 |
| Blocks, coins, powerups, triggers, the end sequence, the session | `object/block.*`, `bonus_block.*`, `coin.*`, `specialriser.*`, `growup.*`, `flower.*`, `powerup.*`, `trigger/*` (base, script, sequence), `object/endsequence*`, `supertux/game_session.*` | 4039 | `session.atm`, `object.atm` | 1351 |
| The scripts | Squirrel (a library) | | `script.atm`, `tools/squirrel.py` (the converter) | 360 |
| Sprites and the drawing | `sprite/sprite.*`, `sprite/sprite_data.*`, `object/tilemap.*`, `gradient.*`, `background.*`, `decal.*` | 3363 | `sprite.atm`, `sprites.atm`, `draw.atm`, `view.atm` | 1051 |
| The levels and tilesets | the readers of S-expressions (`util/reader*`) | | `data.atm` | 104 |
| The program | `supertux/main.*` | | `main.atm` | 77 |

C left in the port: 114 lines (`random.h`, `tux.h`, `tux_vars.c`: the
random numbers of libstdc++), plus the native blocks of `coll.atm` that
compute in `double` (see `fidelity.md`).

The camera is the largest gap: the original has modes the slice does
not use (manual, autoscroll, the paths, the editor), and the port has
only the normal mode of the original with its peeking and its shake.
