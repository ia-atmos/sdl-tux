# The compiler and the environment

What the port found in Atmos (`ia-atmos/lang`) and in `env-sdl`, each
with a small program where one helps, and what became of it. The older
items are numbered as in `.claude/plans/TODO.md` (`sdl-tux#N`).

## Asked and done in the compiler

| What | Became |
|---|---|
| 32-bit reals: the original computes in `float`, and a trace of 64-bit reals drifts after a few steps (#1, #7 of the plan) | a build option, `atm=[float=32]` (lang `4565af1`, then `d19d40f`); on in every build of the game |
| `pin`: values given away by their block, cycles (#19) | two migrations of the rules of `pin`; the suite identical after each, no leak under ASan |
| The badguys by class (#22, #24) | clauses of open functions with `super(...)` (lang `9c6458f`, `35d930e`); `game/badguy.atm` and `game/bad/` use them |
| Preludes of C in order, once (`tux.h`) | lang `87cabde`, `4c10f91` |
| A name declared once in a block and its inner blocks | lang `56abc1b`; the port renamed what it shadowed |
| The command line: `--emit`, options in `.cfg` files | lang `a4c48e5`; `game/main.cfg`, `tst/play.cfg` |
| Bitwise operators moved to the module `bit`, `string.format` to `to.stringf`, keywords `move`, `share`, `lock` | migrations of the port (`8051975`, `06b95a8`, `2d447ec`), the suite identical after each |

## Asked and answered no

| What | Answer |
|---|---|
| A way to compute in 64 bits in a program of 32-bit reals, for the two places where the original computes in `double` (#44) | no (the author, 2026-12-11): the port keeps a native block of C in `game/coll.atm`, labelled |

## Found in this review (2026-12-17), not reported as defects

They are how the language is; each cost a build or a run to find.

1. **An `emit` that ends a `par :any` of the emitter aborts the emitter
   at once.** The code after the `emit`, in the same trail, does not
   run. So a state that changes from inside its own update cannot end
   its task by an event: the port catches the event in another branch
   and changes state at the next update (`game/badguy.atm`, `State`).

   ```
   task S () {
       par :any {
           await :state            ;; asked
           await :update           ;; comes in at the next update
           :next
       } with {
           loop {
               await :update
               emit @:global :state [:B]     ;; does not abort this trail
               print("after")                ;; runs
           }
       }
   }
   ```

2. **A task gives one value.** `val a, b = await T()`, where `T` does
   `return (1, 2)`, gave `1` and the task itself, not `2`; since lang
   a18129be (the new events) it gives `1` and nil. The port returns a
   table (`return [n, t, now]`).

   ```
   task T () { return (1, 2, 3) }
   do {
       val x, y, z = await T()
       print(x, y, z)          ;; 1   nil   nil
   }
   ```

3. **`set a, b = match ...` takes one value of the `match`.** The other
   targets get nil, with no error. The port writes the `set` in each
   branch.

4. **`await` of a task that already ended returns at once, with its
   value**, but `t ?? :xtask.dead` stays false for a task of a pool
   that ended. The port awaits the walk of the end sequence
   (`game/session.atm`), even when it ended in the same step.

5. **The target of an `emit` is a name**: `emit @b.me :state` does not
   parse; `val me = b.me ; emit @me :state`.

6. **A pipe takes a call in parentheses**: `-> filter seq(SEQ.END)`
   does not parse; `-> filter(seq(SEQ.END))` does.

Items 2 and 3 fail silently; they would be worth an error from the
compiler (a task that returns several values, a `match` with one value
for several targets). Item 1 the manual says only for an emit from C
(Native literals, "the abortion of the running task itself"); it
deserves a line in IDIOMS.md: a transition decided inside the state
that it ends is a return, not an event.

## The environment (`env-sdl`)

| What | Became |
|---|---|
| Flips, rotation and tint of an image; music that loops between two points (#7) | `sdl.draw_ex`, `sdl.music(path, -1, from, to)` (env-sdl `1202dff`); the music is not done in the port yet |
| Keys by tag or by char | env-sdl `e56628f`, `dc435b3`, `f667cb0` |
| Fractional destinations, `sdl.tiles`, the texture filter of the original | env-sdl `e2fb8b6`; the drawing moved to Atmos (#45) |
| `sdl.tiles` only with no tint, no alpha, and one image per tile (#47) | open: a tilemap with any of these draws tile by tile |
| `sdl.window &[...]`, a table of constants | the port uses it (`4abc6e7`) |
