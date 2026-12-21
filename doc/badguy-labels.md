# The state machines of the badguys: tables and skeletons

PORTS.md section 0: for each machine, its transitions (from, event, to),
then the nested skeleton (labels, `watching`, `loop`, `...` for the
bodies).

Status:

- 1 (BadGuy): reviewed by the author on 2026-12-18 ("1"), done in
  abbf577; the labels of the old rule went in 45ce448 (G14).
- 2 (SSpiky): done in e429ded before the rule; its form is the one the
  classes follow (below).
- 3 to 7: written during the general review of 2026-12-19, when rule 3A
  was suspended (the author reads them at the end); each section says
  the commit that does it.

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

## 2. The form of the phases of a class

A class with phases has a task `Phases` (an open task, one clause per
class; none for a class with no phases), which `BadGuy` runs while it
lives and keeps in `b.ph`. Its phases are labels; the per-update work of
a phase is in its stretch, woken by `:active_update`, which the class's
clause of `active_update` emits (the only thing it does). The collision
methods stay the open functions of the original (`virtual`); where they
asked the phase field, they ask the label: `b.ph ?? ::kicked::`. An
order from a collision (`:trigger`, `:landed`, `:flat`...) is an event
at the badguy; the phase that may take it watches it.

## 3. SSpiky (e429ded; b.ph in the general review)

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

## 4. Jumpy

| From | Event | To |
|---|---|---|
| dropped | a hit from below (`:landed`) | jumping (it jumps at each landing) |

```
var task Phases (b :Bad.Jumpy) {
    ::dropped::
    watching :landed {
        loop { await :active_update ; ... }    ;; its action: "editor"
    }
    ::jumping::
    loop { await :active_update ; ... }        ;; its action by its height
}
;; hit(): emit @me :landed
```

## 5. Flying snowball

Not phases: a rhythm, restarted at each activation.

| From | Event | To |
|---|---|---|
| (any) | `:activated` | a puff in 4 to 8 s |
| (active) | the time is up, at an update | a puff, and again |

```
var task Phases (b :Bad.Flying) {
    await :activated
    loop {
        watching :activated {
            loop {
                ...                                  ;; a timer of 4 to 8 s
                loop { await :active_update ; ... ; until SP.timer_check(t) }
                ...                                  ;; the puff
            }
        }
    }
}
```

## 6. Stalactite

| From | Event | To |
|---|---|---|
| hanging | update, the player below and seen | shaking |
| shaking | 0.8 s, at an update | falling |
| falling | a solid from below (`:squished`) | squished |
| not hanging | deactivated | gone (its `deactivate`) |

```
var task Phases (b :Bad.Stalactite) {
    ::hanging::
    loop { await :active_update ; until P.is_alive() && reach(b) }
    ::shaking::
    loop { await :active_update ; ... ; until SP.timer_check(t) }
    ::falling::
    watching :squished {
        loop { await :active_update ; ... }
    }
    ::squished::
}
;; collisions: b.ph ?? ::falling:: (kills a badguy, squishes on the
;; ground), b.ph ?? ::squished:: (harmless); deactivate: !(b.ph ?? ::hanging::)
```

## 7. Mr. Bomb

| From | Event | To |
|---|---|---|
| walking | squished by the player (`:trigger`) | ticking |
| ticking | the animation done, a hit while it moves, `:fall` | exploded (the badguy is gone) |

```
var task Phases (b :Bad.Walking.Bomb) {
    ::walking::
    watching :trigger {
        loop { await :active_update ; ... }    ;; a walking badguy
    }
    ::ticking::
    loop { await :active_update ; ... }        ;; held or not; it explodes at the end
}
;; collisions: b.ph ?? ::ticking::
```

## 8. Mr. Ice Block

| From | Event | To |
|---|---|---|
| walking | squished (count < 10) | flat |
| walking, kicked | squished the tenth time | falling (kill_fall) |
| flat | 4 s, at an update | waking |
| waking | the animation done, at an update | walking |
| flat, waking | the player from a side, or squished after 0.1 s | kicked |
| flat | grabbed | held |
| held | let go up and fast, or sideways | kicked |
| held | let go up and slow, or down | flat |
| kicked | slower than 1.5 × its walk, at a solid | walking |
| kicked | squished | flat |

The ice block changes phase from its collisions, at once (the original's
`MrIceBlock::set_state`, with its effects: the action, the size), and
from its update (flat to waking to walking). A change from a collision
is an order at the badguy, `:ice [to]`, whose value is the label of the
next phase (`::kicked::`); the phase watches `:ice` and jumps there
(`goto`). Its transitions are a graph (flat, held and kicked reach each
other both ways), which `goto` writes with no state field and no `match`
over the next phase.

```
var task Phases (b :Bad.Walking.Iceblock) {
    var ok, e = nil, nil
    ::normal::
    set ok, e = watching :ice { loop { await :active_update ; ... } }
    goto e[0]                                   ;; ::stopped::
    ::stopped::
    set ok, e = watching :ice {                ;; ::kicked::, ::grabbed::
        ::flat::   ...                         ;; 4 s
        ::waking:: ...                         ;; until its animation ends
    }
    if ok { ... ; goto ::normal:: }            ;; awake: it walks in this update
    goto e[0]
    ::grabbed::
    set e = await :ice                         ;; ::stopped::, ::kicked::
    goto e[0]
    ::kicked::
    set ok, e = watching :ice { loop { await :active_update ; ... } }
    goto e[0]                                   ;; ::normal::, ::stopped::
}
;; state(b, ::kicked::): the effects, then emit @me :ice [::kicked::]
```

Done in the general review (see the log of `game/bad/iceblock.atm`).

## What the collision methods become

The open functions with a clause per class (`collision_solid`,
`collision_badguy`, `collision_player`...) stay: they are the dispatch of
the original (`virtual`). Inside, a test of a phase field
(`b.ice == :kicked`) becomes a test of the label
(`b.ph ?? ::kicked::`).
