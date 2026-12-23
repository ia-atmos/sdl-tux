# Fidelity

What the port gives the same as the official game (SuperTux v0.7.0),
how it is checked, and each known difference with its cause. Kept
current with the suite (`tst/run.sh`); last checked with the runs `stone1..2`.

## The scripted runs

75 runs (`tst/runs.txt`): a level, a number of steps, and an input
(keys by step, or random with a seed). Each one has its trace in the
official game (`tst/official/NAME.txt`, made by
`tools/official-all.sh` with the test mode added to the official
game): per step, the player (`P`: position, velocity, bonus,
direction, flags), the camera (`C`), every badguy (`B`), and each
change of state of a badguy (`E`). The port prints the same lines;
`tools/compare.sh` compares them byte by byte.

| Group | Runs | What they cover |
|---|---|---|
| The player | `idle`, `walk`, `skid`, `jump`, `long`, `hops`, `left`, `duck`, `rnd1..3`, `clong`, `chops`, `crnd1..3` | walking, running, skidding, jumps, ducking, death by falling and the restart; random input of 3000 steps; the same with the camera |
| Scripts and the end | `stux1`, `stux1k`, `stux2`, `stux2k`, `stux1l`, `stux1r`, `trig1..3`, `end1`, `end1b`, `end2`, `end3`, `end3k` | script triggers (touch, button, oneshot), `stoptux`, the end sequence (Tux walks out, at half speed), the end of the session |
| Blocks and powerups | `bonus1..3`, `brick1..3`, `grow1..4`, `stone1..2` | bonus blocks (coins, count, buttjump), bricks (coins, bounce, break), the egg and the flowers, growing, ducking when big; the stone of the earth flower (rolling both ways, on slopes, jumping) |
| Badguys | `snow1..5`, `spiky1..3`, `jumpy1..3`, `stal1..3`, `fly1..3`, `ice1..12`, `bomb1..4` | every class of the slice: walking, ledges, slopes, squish, fall, activation and deactivation, the ice block (flat, kicked, grabbed, thrown), the bomb (ticking, grabbed, the explosion) |

All 75 are identical in two ways:

- the runner with no screen (`tst/play.sh`), and under ASan;
- the game over `env-sdl`, drawing (`VIA=env`, `tst/env-play.sh`).

In the official game the drawing changes the game: Tux stops growing
when the animation of his sprite ends, which advances only when it is
drawn. The official traces are recorded drawing. The runner with no
screen ends the growing at once; the runs that cover a growth
(`grow1..4`) are identical in both ways.

## The frames

`tst/run.sh` draws frames through `env-sdl` and compares them with
frames of the official game (`tst/shots/official-*.png`), pixel by
pixel (`out/pngdiff`).

| Level | Frames | Result |
|---|---|---|
| the first level of World 1 | 100 | identical |
| `tst/levels/decals.stl` | 50, 200 | 50 identical; 200 differs in at most 238 pixels |
| `tst/levels/bonus.stl` | 165, 370 | identical |
| bricks | 165, 300 | identical |
| `tst/levels/grow.stl` | 70, 160, 420 | identical |
| `tst/levels/snow.stl` | 599, 2738 | differ in at most 79 pixels |

## Known differences

| Difference | Cause | State |
|---|---|---|
| `dec-200`: 238 pixels, a column and a row at the edges of the tiles of the tilemap `secret` (z-pos 110), whose edge falls at x = 20.64 | how the official renderer rounds the destination of a tile at a fraction of a pixel; the port draws the tiles of a tilemap with `sdl.tiles`, in rows | open (TODO #6) |
| `snow-599`, `snow-2738`: 79 pixels at the bottom of a tilemap when the camera is at a fraction of a pixel | the same seam | open (TODO #6) |
| The first frames of a level, and the frames after a death | the fade at the start of a level and at the death of Tux is not done | not done (TODO #5) |
| Snow particles, the HUD, moving paths | not done | not done (TODO #5) |
| No sounds, no music | not done; the timer of the second grow-up sound is not kept (it changes nothing else) | not done |
| Freezing and burning badguys, wind, ice physics on ice tiles, the dead scripts of badguys | not done (fire and ice bullets are out of the slice so far) | not done |
| A badguy that gets dizzy (more than eleven turns in one second) | done as the original, but no run reaches it | not checked |
| Two scripts of the same step that wake at once | the original wakes them by their wake-up times (a heap), the port by the order of their tasks | to check when a level has two (TODO #11) |
| The init script of `between_glaciers.stl` defines a function | kept as `:squirrel`, which does nothing | decided (TODO #2) |

## Numeric fidelity

- Reals are 32 bits (`atm=[float=32]`), as the `float` of the original.
- Where the original computes in `double`
  (`Tile::check_movement_unisolid`, `rectangle_aatriangle`), the port
  keeps a native block of C (`game/coll.atm`), labelled; there is no
  64-bit real in a program of 32-bit reals (TODO #44).
- `graphicsRandom` and `gameRandom`: the mt19937 and the distributions
  of libstdc++, in C (`game/random.h`), with the seeds of the test mode
  (`TUX_GSEED` added to the official game).
