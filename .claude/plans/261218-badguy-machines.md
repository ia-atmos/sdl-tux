# The state machines of the badguys: tables and skeletons

For the author's review (PORTS.md section 0, "3A", 2026-12-18): for
each machine, its transitions (from, event, to), then the nested skeleton
(labels, `watching`, `loop`, `...` for the bodies). No code changes until
he reviews them.

Two facts of the original shape every skeleton:

- **A change asked during a step comes in at the next update.** The
  original sets `m_state` at once and runs the part of the new state at
  the next `update`. And the code after `set_state`, in the same
  function, still runs (a dizzy badguy falls, then sets its action). So
  an event that interrupts a phase is caught by the `watching` at the
  next `:update`, not in the middle of the step.
- **The collisions ask the phase at once** (to give `pub.resp` in the
  same reaction): they read it with `b.me ?? ::phase::` (PORTS.md 0.1),
  not with a field.

Events: `:update` (each step), `:solid`/`:hit` (collisions), and the
orders to a badguy, emitted at it: `:squish`, `:fall` (kill_fall),
`:explode`, `:grab`/`:ungrab`.

## 1. BadGuy (all classes)

| From | Event | To |
|---|---|---|
| init | update, near the player and alive | active (initialize, once) |
| inactive | update, near the player and alive | active |
| active | update, off screen and not falling down | inactive (its part runs in the same update) |
| active | `:squish` (the player from above) | squished |
| active | `:fall` (kill_fall: invincible player, stone, a kicked block, an explosion, dizzy, a hurting tile) | falling |
| squished | 2 s | fading, or gone if transparent |
| fading | 0.2 s × alpha | gone |
| any | update, out of the sector, not held | gone |
| (bomb) | `:explode` | gone at the next update |

```
task BadGuy (...) {
    ::life:: watching <out of the sector, not held> {
        val how = ::alive:: watching <:squish || :fall> {
            ::init:: loop { await :update ; ... ; until near(b) }
            initialize(b)
            loop {
                ::active:: loop { await :update ; ... ; until offscreen(b) && (vy(b) <= 0) }
                ::inactive:: loop { ... ; until near(b) ; await :update }
            }
        }
        if how == :squish {
            ::squished:: watching SP.Wait(2) { loop { await :update ; ... } }
            ::fading::   watching SP.Wait(0.2 * alpha) { loop { await :update ; ... } }
        } else {
            ::falling:: loop { await :update ; ... }
        }
    }
}
;; outside: emit @t :fall ; t ?? ::active::   (no guard: a squished one ignores :fall)
```

Today (c033af9) it is a loop over state tasks that return the next one,
`set_state` emits `:state`, and `pub.active` is the read. The skeleton
replaces both: the nesting accepts only the valid changes, and
`::active::` is the read.

## 2. SSpiky (done in e429ded, for review)

| From | Event | To |
|---|---|---|
| sleeping | update, the player in reach | waking (the same update goes on) |
| waking | update, the animation done | walking (a spiky: its tag changes) |

```
var task Phases (b :Bad.Walking.Spiky.Sleeping) {
    ::sleeping:: loop { await :active_update ; until in_reach(b) ; ... }
    ...
    ::waking::   loop { until SP.anim_done(b.anim) ; ... ; await :active_update }
    tag(b, :Bad.Walking.Spiky) ; ...
    ::walking::
}
```

## 3. Jumpy

| From | Event | To |
|---|---|---|
| dropped | `:solid` from below | jumping (it jumps at each landing) |

```
::dropped:: await :solid -> filter bottom        ;; its action: "editor"
::jumping:: loop { await :update ; ... }          ;; its action by its height
```

## 4. Flying snowball

Not phases: a rhythm while active.

| From | Event | To |
|---|---|---|
| (active) | 4 to 8 s | a puff of smoke, again |

```
;; inside ::active::, started at each activation
loop { await SP.Wait(random 4..8) ; puff }
```

## 5. Stalactite

| From | Event | To |
|---|---|---|
| hanging | update, the player below and seen | shaking |
| shaking | 0.8 s | falling |
| falling | `:solid` from below | squished |
| any but hanging | deactivated | gone |

```
::hanging:: loop { await :update ; until reach(b) }
::shaking:: watching SP.Wait(0.8) { loop { await :update ; ... } }
::falling:: watching <:solid -> filter bottom> { loop { await :update ; ... } }
::squished:: ...
;; collisions: b.me ?? ::falling:: (kills a badguy), ::squished:: (harmless)
```

## 6. Mr. Bomb

| From | Event | To |
|---|---|---|
| walking | `:squish` (the player from above) | ticking |
| ticking | the animation done | exploded |
| ticking | a hit while it moves, `:fall` | exploded |
| ticking | `:grab` / `:ungrab` | held / thrown, ticking on |

```
::walking:: await :squish                         ;; a walking badguy until then
::ticking:: watching <animation done || :fall || moving hit> {
    loop {
        ::free:: await :grab
        ::held:: await :ungrab
    }
}
::exploded:: ...                                  ;; the explosion, gone at the next update
```

## 7. Mr. Ice Block

| From | Event | To |
|---|---|---|
| walking | `:squish` (count < 10) | flat (4 s) |
| walking, kicked | `:squish` the tenth time | falling |
| flat | 4 s | waking |
| waking | the animation done | walking |
| flat, waking | the player from a side, or `:squish` after 0.1 s | kicked |
| flat | `:grab` | held |
| held | `:ungrab` up, fast | kicked |
| held | `:ungrab` up slow, or down | flat |
| held | `:ungrab` sideways | kicked |
| kicked | slower than 1.5 × its walk | walking |
| kicked | `:squish` | flat |

```
::block:: loop {
    ::walking:: watching :squish { loop { await :update ; ... } }
    ::stopped:: loop {                                 ;; flat or held
        val how = watching <:kick || :grab> {
            ::flat::   watching SP.Wait(4) { ... }
            ::waking:: await <animation done>
            break                                      ;; walks again
        }
        if how == :grab {
            ::held:: val d = await :ungrab
            if (d is flat) { continue }
        }
        ::kicked:: watching <:squish || slow> { loop { await :update ; ... } }
        ...                                            ;; squished: flat; slow: walks
    }
}
```

The ice block is the only machine whose skeleton has a choice inside a
loop (the way it is let go decides flat or kicked); the others are
sequences.

## What the collision methods become

The open functions with a clause per class (`collision_solid`,
`collision_badguy`, `collision_player`...) stay: they are the dispatch of
the original (`virtual`). Inside, a test of a phase field
(`b.ice == :kicked`) becomes a test of the label
(`b.me ?? ::kicked::`).
