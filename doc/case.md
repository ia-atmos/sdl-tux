# Case study

Six behaviors of SuperTux v0.7.0, each with the original code (C++), the
port (Atmos), and an analysis, as the Pingus study does: one per pattern
of `PORTS.md` (a state machine, a continuation between screens, a
dispatch, a lifespan, a signal), and the hardest behavior of the slice.
The code is cut to what the behavior needs; every port is identical to
the original on the 73 runs (`fidelity.md`).

## 1. A state machine: the explosion

An explosion explodes at its first update, kills what it touches for
0.15 s, and fades for 1.5 s.

Original (`object/explosion.cpp`):

```cpp
void Explosion::update(float) {
  switch (m_state) {
    case E_STATE_WAITING:
      explode();
      m_fading_timer.start(0.15f);
      break;
    case E_STATE_EXPLODING:
      m_color.alpha = std::min(m_fading_timer.get_progress(), 1.f);
      if (m_fading_timer.check()) {
        m_fading_timer.start(short_fuse ? .85f : 1.5f);
        m_state = E_STATE_FADING;
      }
      break;
    case E_STATE_FADING:
      m_color.alpha = std::max(1.f - m_fading_timer.get_progress(), 0.f);
      if (m_fading_timer.check())
        remove_me();
      break;
  }
}
HitResponse Explosion::collision(MovingObject& other, const CollisionHit&) {
  if ((m_state != E_STATE_EXPLODING) || !hurt || m_sprite->get_current_frame() > 8)
    return ABORT_MOVE;
  ...
}
```

Port (`game/badguy.atm`, `Explosion`):

```
await :flush
await :update
explode()
par :any {
    await SP.Wait(0.15)
} with {
    loop e on :hit -> filter \{ a.idx <= 8 } {
        ...                         ;; kill the player, or the badguy
    }
}
await SP.Wait(1.5)
```

The state (`m_state`) and the timer (`m_fading_timer`) are gone: the
phases are the order of the code, and the collision is a branch that
lives only while the explosion explodes, so it does not ask in which
state it is. The end of the task is `remove_me`.

## 2. A continuation between screens: the lives of a level

A level is played until Tux dies, and then restarted in the step of the
death; it ends when the end sequence is done.

Original (`supertux/game_session.cpp`), called at each step:

```cpp
void GameSession::check_end_conditions() {
  ...
  if (m_endsequence_timer.check() || ...) {
    ...
    start_sequence(nullptr, Sequence::SEQ_ENDSEQUENCE);
  } else if (m_end_sequence && m_end_sequence->is_done()) {
    finish(true);
  } else if (!m_end_sequence && all_dead) {
    restart_level(true);
  }
}
```

Port (`game/session.atm`, `Session` and `Life`):

```
task Session (path) {
    ...
    var n = 0           ;; the number of the life
    loop {
        set n += 1
        until (await Life(lvl, ts, n > 1, n)) == :won
    }
}

;; in Life: the steps, until Tux dies, or the end sequence starts
val start = par :any {
    val e = await :player -> filter(seqs(SEQ.END, SEQ.STOPTUX))
    ...                                     ;; Tux wins, walks out
    begin(await :step)
    [w, now || later]
} with {
    loop {
        val dead = update(false)
        begin(await :step)
        until dead
    }
    return :restart
}
;; the end sequence: Tux walks out, until the walk is done
...
```

A life is a task, and its value is how it ended (`:restart`, `:won`);
the session is a loop over lives. The flags of the original
(`m_end_sequence`, `is_done()`, `is_dead()`, and in the port before
`endseq`, `running`, `stopped`, `done`) became phases. The cost: as the
original decides at the start of a step, an event during a step (Tux
dies, the sequence starts) is caught by a branch that waits for the
next step before it ends the phase.

## 3. A dispatch: the classes of the badguys

Each class of badguy overrides methods of `BadGuy` or of
`WalkingBadguy`.

Original (`badguy/snowball.cpp`):

```cpp
bool SnowBall::collision_squished(GameObject& object) {
  if (m_frozen)
    return WalkingBadguy::collision_squished(object);
  set_action("squished", m_dir);
  kill_squished(object);
  return true;
}
```

Port (`game/bad/snowball.atm`):

```
var func B.collision_squished (b :Bad.Walking.Snowball) {
    B.set_action(b, "squished-" ++ B.face(b))
    B.kill_squished(b)
    true
}
```

The class is the tag of the table of the badguy (`:Bad.Walking.Snowball`),
the virtual method an open function with a clause per tag, and the call
to the parent `super()`. A class is one file that adds its clauses and
its entry in `BADGUYS`. The dispatch reads as the original; what Atmos
adds is that the hierarchy of tags is the hierarchy of classes, with no
declaration of the class.

## 4. A lifespan: a badguy and what it owns

A badguy owns an object of the collisions and a look (its sprite); it
is removed when it leaves the sector, after it fades, or when a bomb
explodes.

Original: `remove_me()` marks the object, the sector deletes it at the
end of the step, and each subclass releases what it holds in its
destructor; the base keeps `m_state`, `m_is_active_flag`,
`m_state_timer` and tests them at each update.

Port (`game/badguy.atm`, `BadGuy`):

```
set life.byid[id] = task
defer {
    set life.byid[id] = nil
    O.obj_del(ob)
    O.look_del(l)
}
...
par :any {
    await Dizzy(b)
} with {
    var n = await State(b, waiting(true), false)
    loop {
        val s, t, now = (n[0], n[1], n[2])
        until s == :gone
        set n = match s { ... }
    }
} with {
    loop e on :hit { ... }
} ...
```

The life of the badguy is its task: what it owns is released by the
`defer`, whatever the way it ends; the badguy is gone when its loop of
states ends (`:gone`). The pool of the life (`objs`) holds every badguy;
when the life ends, all of them end, with their defers.

## 5. A signal: the script trigger

A script trigger runs its script when Tux touches it (or presses up in
it, a button), once if `oneshot`.

Original (`trigger/scripttrigger.cpp`, and the touch in
`trigger/trigger_base.cpp`, which keeps the objects that touched it in
the last step to send one event per touch):

```cpp
void ScriptTrigger::event(Player&, EventType type) {
  if (type != triggerevent || (oneshot && runcount >= 1))
    return;
  Sector::get().run_script(script, "ScriptTrigger");
  runcount++;
}
```

Port (`game/session.atm`, `ScriptTrigger`):

```
loop {
    if o.button {
        await :activate
    } else {
        await Touched()
    }
    spawn @scripts script.Script(env, o.script, "ScriptTrigger")
    until o.oneshot
    if !o.button {
        await Left()
    }
}
```

The callback and the counter (`runcount`) are gone: the trigger awaits
the touch, runs the script, and ends if `oneshot`; the touch is
`Touched()`, a task that ends when Tux touches it, and `Left()`, when he
leaves it. The scripts are tasks too: `wait` in a script is an `await`.

## 6. The hardest: the states of a badguy

`BadGuy::update` switches on `m_state`; `set_state` changes it at once,
from anywhere (a collision, a kill, the update itself), and the next
update runs the part of the new state. The code after `set_state`, in
the same function, still runs: a walking badguy that gets dizzy in
`turn_around` falls, and then sets its action.

Original (`badguy/badguy.cpp`):

```cpp
void BadGuy::update(float dt_sec) {
  ...                                       // out of the sector: removed
  if (m_is_active_flag && is_offscreen() && ...) {
    deactivate();
    set_state(STATE_INACTIVE);
  }
  ...
  switch (m_state) {
    case STATE_ACTIVE:
      m_is_active_flag = true;
      ...
      active_update(dt_sec);
      break;
    case STATE_INIT:
    case STATE_INACTIVE:
      m_is_active_flag = false;
      ...
      try_activate();
      break;
    case STATE_SQUISHED:
      m_is_active_flag = false;
      if (m_state_timer.check()) {
        if (m_sprite->get_alpha() > 0.0f) {
          m_alpha_before_fadeout = m_sprite->get_alpha();
          set_state(STATE_SQUISHED_FADING_OUT);
        } else
          remove_me();
        break;
      }
      m_col.set_movement(m_physic.get_movement(dt_sec));
      break;
    ...
  }
}
```

Port (`game/badguy.atm`, `State`):

```
task State (b, body, now) {
    par :any {
        var e = await :state            ;; asked by set_state
        watching :update {
            loop x on :state {
                set e = x               ;; the last one in the step
            }
        }
        ...
        return [e[0], e[1], true]         ;; at the next update
    } with {
        ...
        loop {
            val n, t = body(b)          ;; the part of the state
            set b.on_ground = false
            if n {
                return [n, t, false]
            }
            await :update
            ...
        }
    }
}

func squished (timer) {
    \(b) {
        set b.me.active = false
        if SP.timer_check(timer) {
            if b.alpha > 0 {
                return (BG.FADING, enter(b, BG.FADING))
            }
            :gone
        } else {
            O.physic_move(b.o)
            nil
        }
    }
}
```

Each state is a task (`State` over the part of the state) that returns
the next one; the loop of states is in `BadGuy`. Two things made it
hard:

- A state asked from outside cannot end the state task at once: an
  `emit` that ends a `par :any` aborts the emitter, and `set_state` is
  often called from inside the update of the state it ends (the dizzy
  badguy, the bomb whose fuse ends). The state is asked by an event,
  caught by a branch that does not end the task, and that ends it at
  the next update, which is when the original runs the new state.
- The order inside a step: the new state runs its part at once when it
  comes from the start of the update (deactivated, or asked in the step
  before), and at the next update when its own part decided it
  (activated, or faded). The third value of the result says which.

The number of the state (`BG.*`) stays, only for the trace.

The same problem is why the player stays a translation of `Player`
(the author, 2026-12-17): its modes change in the middle of one update
(`check_bounds` kills Tux at its start, and the rest of the update runs
for a dying Tux), and the badguys, the camera and the drawing ask for
its mode at once. Tasks per mode would have to cut the update at each
point where the mode can change. The phases of the classes of badguys
wait for the events of labels in the language (`await t::lbl`).
