# Doubts

The doubts of the general review of 2026-12-19 (from `atmos`, for the
author): each one decided on the conservative side, with no question to
the author, who reads them at the end. What, the options, the choice,
and why.

## 1. The player modes

- **What.** Step 2 asks to rewrite every state variable with labels.
  The player (`game/player.atm`) keeps its modes as fields of `p`
  (`dying`, `sliding`, `swimming`, `backflipping`... about 40).
- **Options.** (a) Keep them, as the author decided on 2026-12-17
  ("1": the modes change in the middle of one update, and the original
  runs the rest of that update in the new mode; the badguys, the camera
  and the drawing ask for the mode at once). (b) Rewrite the player as a
  task with its modes as labels, cutting the update at each point where
  a mode can change.
- **Choice.** (a), keep.
- **Why.** It is a decision the author took, not an open question; (b)
  is a rewrite of about 1800 lines with risk to the trace. Recorded in
  `doc/state.md` and `.claude/plans/TODO.md` (B12).

## 2. The idle animation of Tux (tuxdraw.atm)

- **What.** `reset_action`, `should_fancy_idle`, `fancy_idle_active`,
  `idle_stage` choose the action of the sprite of Tux, as the original's
  `Player::draw` does, from the modes of the player.
- **Options.** (a) Keep them with the player (doubt 1). (b) A task of
  the drawing that plays the stages of the idle animation.
- **Choice.** (a).
- **Why.** They follow the modes of the player, which stay (doubt 1);
  the drawing changes the game in the original (the growing ends with
  the animation), so a change here can move the trace of the runs through
  env-sdl.

## 3. The tests rebuilt with a stale compiler

- **What.** `tst/play.sh` and `tst/env-play.sh` rebuild only when a file
  of the game is newer than the binary, not when the compiler changes.
  After a move of the pin with no change to the game, a run could use a
  binary of the old compiler.
- **Options.** (a) Rebuild also when `../lang/atmos` is newer. (b)
  Remove the binaries by hand after each move of the pin.
- **Choice.** (a).
- **Why.** The suite must check what it says it checks. Every move of
  the pin before this review also changed files of the game, so its
  results stand.

## 4. Jumpy in the step of its activation

- **What.** `Jumpy::hit` jumps when `m_state == STATE_ACTIVE`; the port
  asks `active(b.me)`, which is false in the step where the badguy
  activates (the original's `is_active()` too), while `m_state` is
  already active there.
- **Options.** (a) Keep `active`. (b) A label at the activation itself.
- **Choice.** (a).
- **Why.** No solid hit reaches a jumpy in that step in any run (the
  73 runs are identical); a label for one step would add a phase that
  the original does not have.
