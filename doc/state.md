# State variables

The state variables of the port, by unit, after the rule of
`PORTS.md` (ia-atmos/lang, section 2): a `var`, a field of a table or a
C static that is only read by an `if` or a `match` to decide what to do
next is a state variable, and goes. Data (positions, velocities, the
direction, counts of contents) stays. Started on 2026-12-16 (at
`4abc6e7`); each line says what removes it, or that it is gone and by
which commit.

Classes, as in the Pingus study: **control** (a flag or a phase enum),
**period** (a counter or a timer of a period), **sprite** (the frame or
the end of an animation), **action** (a change of action),
**data** (stays).

## Gone

| Unit | Variable | Class | Gone by |
|---|---|---|---|
| `Explosion` (badguy.atm) | `st` (:waiting, :exploding, :fading) and its timer `fading` | control, period | the phases in sequence, `SP.Wait` (699f128) |
| `ScriptTrigger` (session.atm) | `runs` (for `oneshot`) | control | its loop ends at `until o.oneshot` (356ef5e) |
| `Touch` (session.atm) | the callback `f` | continuation | `await Touched()`, `await Left()` (356ef5e) |
| `Life` (session.atm) | `first`, `finishing` | control | the first step before the loop, the last one after it (14d639b) |
| `Session` (session.atm) | `cont` | control | the count of lives (14d639b) |
| `Block` (session.atm) | `b.bouncing`, `b.dir`, `b.original_y`, `b.breaking` | control | a bounce as a task (`Bouncing`), restarted by `:bounce`; the breaking bounces as a second loop (ea9e0d9) |
| `BonusBlock`, `Brick` (session.atm) | `pub.empty`, `empty`, `gone` | control | the full and empty phases in sequence; the break as the end of the task (ea9e0d9) |
| `BadGuy` (badguy.atm) | `b.state` | control | the phases of the code of `BadGuy`, nested as the table of its transitions (`.claude/plans/261218-badguy-machines.md`); a kill is an event (`:squish`, `:fall`, `:gone`) that comes in at the next update; the number only for the trace (c033af9, then the skeleton reviewed by the author) |
| `BadGuy` | `b.removed`, `b.initialized` | control | the end of the loop of states; the first waiting state initializes (c033af9) |
| `BadGuy` | `b.state_timer`, `b.alpha_before` | period | the timer and the alpha given to the squished and fading states (c033af9) |
| `BadGuy` | `b.turn_timer`, `b.turn_counter` | period | `Dizzy`, a task over the turns in one second (b0f016f) |
| `BadGuy` | `pub.active` | control | `active(t)`: the labels `::active::` and `::dying::` (the skeleton reviewed by the author) |
| `BadGuy` | `b.grabbed` | control | `held(b)`, what the player holds (e1abddd) |
| `Life` (session.atm) | `life.endseq`, `life.running`, `life.stopped`, `life.done`, `walk.stopped` | control | the phases of the life (playing, walking, stopped), each from the start of a step; the walk as a task that ends when done (d13e9dd) |
| `SSpiky` (bad/spiky.atm) | `b.sleep` (sleeping, waking, walking) | control | `Phases`, a task of the class with a label per phase; walking, its tag becomes `:Bad.Walking.Spiky` |
| `Jumpy` (bad/jumpy.atm) | `b.ground_set` | control | `Phases`: `::dropped::` until `:landed`, then `::jumping::` (doc/badguy-labels.md) |
| `Flying` (bad/flying.atm) | `b.puff_timer` | period | `Phases`: a loop of puffs, restarted by `:activated` (doc/badguy-labels.md) |
| `Stalactite` (bad/stalactite.atm) | `b.st`, `b.shake_timer` | control, period | `Phases`: `::hanging::`, `::shaking::`, `::falling::`, `::squished::`; the collisions read the labels (doc/badguy-labels.md) |
| `Bomb` (bad/bomb.atm) | `b.bomb` | control | `Phases`: `::walking::` until `:trigger`, then `::ticking::`; the collisions read the labels (doc/badguy-labels.md) |
| `Iceblock` (bad/iceblock.atm) | `b.ice`, `b.flat_timer` | control, period | `Phases`: `::normal::`, `::stopped::` (`::flat::`, `::waking::`), `::grabbed::`, `::kicked::`, the next phase of an order as the label it carries (`goto`); `b.squishcount` and `b.nokick_timer` stay (doc/doubts.md, 5) |
| `Player` (player.atm) | `dead` | control | the value of the update (9214998) |
| `Player` | `second_growup_sound_timer` | period | no sounds (ab18395) |
| C (tux.h, tux_vars.c) | the time of the steps, the frame pacing | period | in Atmos (`SP.time`, main.atm) (24a770b) |

## Left

### The session (session.atm)

| Variable | Class | What removes it |
|---|---|---|
| `BonusBlock`: `hits`; `Brick`: `coins` | data | stay (the count of contents) |
| `Riser`: `offset` | data | stays (the height of the riser) |
| `EndSequenceWalk`: `walk.last_x` | data | stays (where Tux was the step before) |

### The badguys (badguy.atm, bad/)

| Variable | Class | What removes it |
|---|---|---|

| `b.on_ground`, `b.in_water`, `b.nx`, `b.ny`, `b.slope`, `b.glinting` | data | stay (what the collisions of this step say; the slope found by `might_fall`) |
| (all the classes below) | | | wait for the events of labels in lang (`await t::lbl`); then the phases as labels of a task of the class (the author, 2026-12-17) |

### The player (player.atm, tuxdraw.atm)

`player.atm` is the translation of `Player`, operation by operation:
its state is the table `p`, as the fields of the original. It stays so
(the author, 2026-12-17, "1"): its modes change in the middle of an
update, and the original runs the rest of that update in the new mode
(`check_bounds` kills Tux at the start of the update; the rest skips the
input, the slope and the backflip, and lets go of what he holds); and
the badguys, the camera and the drawing ask for the mode at once
(`is_alive`, `p.dying`). Modes as tasks would either change the trace
at each change of mode or cut the update at each point where the mode
can change. What goes is what can go without that: `p.dead` (the value
of the update, 9214998), `second_growup_sound_timer` (no sounds,
ab18395).

| Variables | Class | Stay because |
|---|---|---|
| `duck`, `crawl`, `jumping`, `can_jump`, `fall_mode`, `on_ground_flag`, `backflipping`, `backflip_direction`, `sliding`, `slidejumping`, `is_slidejump_falling`, `was_crawling_before_slide`, `swimming`, `swimboosting`, `water_jump`, `stone`, `growing`, `dying`, `winning`, `deactivated`, `ghost_mode`, `climbing`, `wants_buttjump`, `does_buttjump`, `buttjump_stomp`, `jump_early_apex`, `released_object`, `velocity_override`, `on_left_wall`, `on_right_wall`, `in_walljump_tile`, `can_walljump`, `on_ice`, `ice_this_frame`, `no_water`, `is_intentionally_safe`, `peeking_x`, `peeking_y` | control | the modes of the original, changed and read inside one update, and read by the others |
| `jump_button_timer`, `coyote_timer`, `invincible_timer`, `skidding_timer`, `post_damage_safety_timer`, `temp_safety_timer`, `kick_timer`, `buttjump_timer`, `dying_timer`, `backflip_timer`, `bubble_timer`, `unduck_hurt_timer`, `idle_timer`, `sliding_rotation_timer` | period | asked at a point of the update (`timer_started`, `timer_check`), not at the update of the step, where `SP.Wait` ends |
| `reset_action`, `should_fancy_idle`, `fancy_idle_active`, `idle_stage` (tuxdraw.atm) | action, sprite | the choice of the action of the original, by the modes above |
| `dir`, `old_dir`, `bonus`, `boost`, `speedlimit`, `last_ground_y`, `floor_x`, `floor_y`, `swimming_angle`, `swimming_accel_modifier`, `current_sliding_angle`, `target_sliding_angle`, `last_sliding_angle`, `ending_direction`, `grabbed`, `controller`, `visible` | data | stay |

### Others

| Unit | Variable | Class | What removes it |
|---|---|---|---|
| `camera.atm` | `last.set` | control | stays: the `static` of `update_scroll_normal`, set at its first call in the program; the camera is a function called from the life, with no task of its own to start before a loop |
| `object.atm` | `o.entered`, `o.valid` | control | an object that enters at the flush and leaves at its end as a task; with the collision kernel as it is (a list of tables), they stay for now |
| `object.atm` | `trace.on`, `trace.objs`, `trace.camera` | configuration | stay (options of the run) |
| `controller.atm` | `hold`, `old` | data | stay (the keys) |
| `coll.atm` | the constraints, the hits | data | stay (the collision system computes over data) |
