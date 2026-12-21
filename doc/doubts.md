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

## 5. The ice block's squish count and its time before a kick

- **What.** `b.squishcount` (ten squishes kill it) and `b.nokick_timer`
  (a squish within 0.1 s of the one that flattened it does not kick it)
  stay as fields, read by `collision_squished`.
- **Options.** (a) Keep them. (b) The time before a kick as a phase of
  the flat stretch (`::fresh::` for 0.1 s).
- **Choice.** (a).
- **Why.** The count is data. The timer outlives the flat phase in the
  original: it is started only by a squish, not when the block is put
  down flat, and a kick takes it (`Timer::check` stops it); a phase
  inside the flat stretch would start again at each flat phase and
  change when a squish kicks it. The runs do not reach the difference,
  so (b) could pass the suite and still differ from the original.

## 6. `can_break` of the ice block

- **What.** `pub.can_break` (kicked or flat) is written at each change
  of phase, and read by the blocks that it hits.
- **Options.** (a) Keep it as a field that the badguy publishes. (b) The
  blocks read `t.ph ?? ::kicked::` of an ice block.
- **Choice.** (a).
- **Why.** It is what the original's `can_break()` gives to any badguy
  (a virtual method); (b) would make the blocks know the phases of one
  class.

## 7. The response to a collision (`pub.resp`)

- **What.** The session asks an object for its response to a hit by an
  event (`emit @t :hit [...]`) and reads the field `t.resp` that the
  task set in its reaction: a request and a reply.
- **Options.** (a) Keep it. (b) The response as an open function over the
  data of each kind of object (`collision(o, other, bits)`), called by
  the session.
- **Choice.** (a).
- **Why.** The response depends on what the task holds in its locals
  (the hits left in a block, the phase of a powerup, the clause of a
  badguy's class), which a function outside the task does not see; the
  collision kernel of the original asks it at once, in the middle of
  its loop, so the reply cannot wait for another reaction. The field is
  written only in the reaction to the request that reads it.

## 8. The first call of the camera (`last.set`)

- **What.** `camera.atm` keeps `last.set`, the `static` of the original's
  `update_scroll_normal`, set at its first call in the program.
- **Options.** (a) Keep it. (b) A camera task that takes the first
  position before its loop.
- **Choice.** (a).
- **Why.** The camera is a function called by the life, at a fixed point
  of each step; a task of its own would change the order of the step.
  The `static` lives across lives, as in the original.

## 9. Times checked at a point of an update (`rhythm-await`)

- **What.** IDIOMS `rhythm-await` (MUST) asks for a rhythm in time as
  `watching`/`await`, not arithmetic over the clock. The phases of the
  badguys check their times with `SP.timer_check(t)` inside the stretch
  that runs at each update of the badguy (the stalactite shakes 0.8 s,
  the ice block lies flat 4 s, the squished badguy 2 s, the fading one,
  the puffs of the flying snowball), as do the player and the blocks.
- **Options.** (a) Keep the checks where the original checks its
  `Timer`. (b) `watching SP.Wait(t)` around the stretch.
- **Choice.** (a).
- **Why.** `SP.Wait` ends at the `:update` of the step, before the
  update of the badguy runs; the original checks in the middle of that
  update, and what follows the check (the effects, the rest of the
  update) must run there. (b) moves those effects out of the update.
  The checks are written once, as `until SP.timer_check(t)` in the
  loop of the stretch, which is the shape of `until-in-loop`.

## 10. The camera's own `clamp` (`library-clamp-random`)

- **What.** `camera.atm` has its own `clamp`; IDIOMS (SHOULD) asks for
  `math.clamp`.
- **Options.** (a) Keep it. (b) `math.clamp`.
- **Choice.** (a).
- **Why.** `math.clamp` raises when its minimum is larger than its
  maximum, which the camera gives in a sector narrower or lower than
  the screen (`w - cam.sw` below 0); the original's `math::clamp`
  returns a bound there. The random numbers of the port (`rand_i`,
  `rand_f`) stay the generators of libstdc++, not `math.random`, for the
  same traces as the original.

## 11. Language: a label after a declaration (sent to `atmos`)

- **What.** A label may not follow a declaration in its block. In
  `BadGuy`, a kill must mark `::dying::` at once and keep its value for
  the next update: `val e = await <:squish || :fall || :gone>` then
  `::dying::` is refused, so two branches await the same event, one for
  the label and one for the value (`game/badguy.atm`, `::alive::`).
- **Options.** (a) The two branches. (b) The value in a field of the
  badguy, set by the kill. (c) A change in the language.
- **Choice.** (a), worked around; (c) reported.
- **Why.** (b) is a field that says what comes next (`field-is-data`).
  A proposal: allow a label after a `val` whose name the stretch after
  the label uses, when no `goto` reaches the label from outside.
- **Done.** lang G17 (3ac27798): a label after a declaration that no
  `goto` reaches is no error. The two branches fold into one, `val e =
  await ...` then `::dying::` (lang pinned at ba98ce3f).

## 12. The names of the actions of the sprites (atmos-deep, 2026-12-21)

- **What.** The categories of the data are born as tags in the
  converter (6dcfaa1). The actions of the sprites have names that
  combine settings (`"small-walk-right"`, `"squished-left"`,
  `"ticking-right"`), which the code builds with `++` from its parts
  (`game/tuxdraw.atm`, the badguys' `set_action`) and looks up by name in
  the sprite file.
- **Options.** (a) Keep the names as texts, built with `++` and looked
  up by name, as the original. (b) The converter writes the actions
  nested by their parts (`acts[:small][:walk][:right]`) and the code
  indexes by the parts. (c) A tag per name (`:small.walk.right`), made
  from the parts at run time.
- **Choice.** (a) with the author's addendum (2026-12-21: made once
  where the parts first meet, kept, never per frame): `SP.action_name`
  takes the parts as tags (`:small`, `:walk`, `:right`), builds the text
  of the original the first time, and keeps it in a table nested by the
  parts; the steps only index it. Every site that built a name with `++`
  (Tux in `game/tuxdraw.atm`, the badguys through `B.face`, `B.facing`,
  `B.faced`) goes through it; the literal names (`"gameover"`,
  `"earth-stone"`, `"left"`) stay literals.
- **Why.** The author (2026-12-21): actions are combinations of
  settings, not tags; nested tables where they fit, and a text built
  with `++` where a flat key is needed (the original's names, a lookup
  in a file), which is the case here: an action is found by its name in
  the sprite file, a mirror or a clone action names another action by
  text, and the names of Tux are not a full product of their parts
  (`"grow-right"`, `"slidegrow-left"` have no prefix, `"earth-stone"` no
  direction, `"gameover"` neither). (b) would rewrite the reader of the
  sprites and every `set_action` for the same lookup; (c) is a name
  built by code (T3).

## 13. The names in the levels and the words of the scripts

- **What.** `data.key` (a `to.tag(s, :name)`) stays for the names of
  sectors and spawnpoints (`"main"`) and for the words that the scripts
  pass (a control, a sequence).
- **Options.** (a) Keep it where the word is compared. (b) The
  converter writes them as tags too.
- **Choice.** (a).
- **Why.** A name of a sector or of a spawnpoint is a name searched in
  the data (atmos-deep S4), not a category; the words of the scripts are
  the arguments of Squirrel calls, written by `tools/squirrel.py`, which
  does not know which argument of which call is a category.
