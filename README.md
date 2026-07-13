# RISC-V Space Invaders

A from-scratch recreation of the arcade classic *Space Invaders*, written in C and running **bare-metal on a RISC-V single-board computer** using a course-provided hardware/graphics library. The game renders to an 800×600 double-buffered framebuffer and is controlled entirely through physical sensors: you **tilt an accelerometer** to move the ship and **clap into a microphone** to fire, with **haptic (vibration) feedback** on hits and **music that speeds up** as the alien armada descends.

This repository collects the **game-logic source I engineered** for the project — the game loop, collision engine, entity and state model, rendering data, and supporting data structures. The underlying hardware-abstraction library (framebuffer, I²C, I²S, PWM, `malloc`, timers, etc.), the build system, and the program entry point live outside this repo, so the code here is meant to be read as design work rather than compiled standalone. See [What's not included](#whats-not-included) and [Collaborators](#collaborators).

---

## Gameplay

The game recreates the core mechanics of the original arcade cabinet:

- A **5 × 11 armada of aliens** (one top row worth 30 points, two middle rows worth 20, two bottom rows worth 10) marches side to side and steps downward, speeding up as it advances.
- Only the **bottom-most alien in each column** can fire, dropping lasers toward the player.
- The player defends behind **four destructible shields** that degrade through several damage states before being destroyed.
- A **bonus "mystery ship"** periodically sweeps across the top of the screen, worth 100 or 107 points depending on its variant.
- The player has **three lives**, and the game supports **two-player alternating scoring** with a tracked high score.
- **Win:** clear the armada to advance to the next, faster round. **Lose:** run out of lives, or let the aliens descend to the ship's row.

## Controls & hardware

Rather than a keyboard, the game reads real sensors through the course library:

| Input / output | Device | Role in the game |
| --- | --- | --- |
| Move ship | GY-521 (MPU-6050) accelerometer over **I²C** | Tilt is read each frame; a change in one axis past a threshold steers the ship left/right. |
| Fire | Microphone + ADS1115 ADC | A detected clap fires the ship's laser (rate-limited by a cooldown). |
| Feedback | PWM **haptic** motor | Non-blocking vibration pulses on collisions. |
| Music | **I²S** / PWM audio | A looping melody whose tempo increases as the armada advances. |
| Display | Framebuffer, `gl_init(800, 600, GL_DOUBLEBUFFER)` | Double-buffered rendering; the active playfield is clipped to roughly x ∈ [250, 550], y ∈ [122, 478]. |

---

## Repository layout

Author attribution below follows the headers in each file. Files without an explicit author header are listed by role.

| File(s) | Role | Author (per file headers) |
| --- | --- | --- |
| `game_loop.c` / `.h` | Per-frame orchestration loop, global game state, round reset | Z. Broveak |
| `collisions.c` / `.h` | Axis-aligned hit-box detection and resolution for all entities | Z. Broveak |
| `draw.c` / `draw.h` | Sprite bitmaps + constants (`.h`); framebuffer blit routine (`.c`) | Bitmaps & header: Z. Broveak · `draw()`: D. Maeshiro |
| `alien.c` / `.h` | Single alien object: type, status, position, point value, movement | — |
| `alien_armada.c` / `.h` | The 5×11 grid: allocation, per-row drawing, alien firing, laser drawing | — |
| `spaceship.c` / `.h` | Player ship: lives, gun state, bounded movement, firing | — |
| `mystery_spaceship.c` / `.h` | Bonus ship: position, variant/value, movement | — |
| `shield.c` / `.h` | Shield object with a degradable damage state | Z. Broveak |
| `laser.c` / `.h` | Projectile object: direction/velocity, movement, bounds checking | — |
| `laser_rb_queue.c` / `.h` | Fixed-capacity **ring-buffer queue** of lasers | Z. Broveak (adapted) |
| `persistants.c` / `.h` | Transient multi-frame visual effect object (explosions, score pop-ups) | Z. Broveak |
| `persistants_rb_queue.c` / `.h` | Ring-buffer queue for persistent effects | Z. Broveak (adapted) |
| `accel_gyro.c` / `.h` | GY-521 driver + `give_direction()` tilt-to-movement helper | based on course I²C sample |

---

## System architecture

`game_loop` is the single driver: it owns the global game state, initializes every subsystem, and on each frame reads input, updates and draws all entities, resolves collisions, and swaps the framebuffer. Entities are plain heap-allocated structs; two ring-buffer queues bound the number of live projectiles and effects. Highlighted blocks are the modules in this repository; dashed blocks are provided by the course hardware library.

```mermaid
flowchart TB
    subgraph Input["Input / sensors"]
        AG[accel_gyro<br/>tilt to move]
        MIC[microphone<br/>clap to shoot]
    end
    subgraph Core["Orchestration"]
        GL[game_loop<br/>per-frame loop + state]
    end
    subgraph Entities["Game entities"]
        SS[spaceship]
        AA[alien_armada 5x11]
        AL[alien]
        MS[mystery_spaceship]
        SH[shield]
    end
    subgraph Effects["Projectiles and effects"]
        LZ[laser]
        PR[persistants]
    end
    subgraph Data["Ring-buffer queues"]
        LQ[laser_rb_queue]
        PQ[persistants_rb_queue]
    end
    subgraph Systems["Systems"]
        CO[collisions]
        DR[draw + bitmaps]
    end
    subgraph Out["Output"]
        FB[framebuffer 800x600]
        HAP[haptic vibration]
        AUD[music / audio]
    end

    AG --> GL
    MIC --> GL
    GL --> SS
    GL --> AA
    GL --> MS
    GL --> SH
    GL --> CO
    AA --> AL
    AA --> LQ
    SS --> LZ
    LQ --> LZ
    CO --> PQ
    PQ --> PR
    GL --> DR
    CO --> DR
    DR --> FB
    CO --> HAP
    GL --> AUD

    classDef mine fill:#dbeafe,stroke:#2563eb,stroke-width:2px,color:#1e3a5f;
    classDef ext fill:#f3f4f6,stroke:#9ca3af,stroke-dasharray:4 3,color:#374151;
    class GL,CO,AA,AL,SS,MS,SH,LZ,PR,LQ,PQ,DR mine;
    class MIC,FB,HAP,AUD ext;
```

---

## The game loop

The heart of the project is a single `while (spaceship is ALIVE)` loop in `game_loop.c`. Each iteration is one animation frame: it advances the music, moves and draws the armada, reads the sensors, spawns and moves projectiles, resolves collisions, then presents the frame via double buffering. A frame counter drives the timing of periodic events (alien fire, the mystery ship, music notes).

```mermaid
flowchart TD
    A[Start frame] --> B{aliens left == 0?}
    B -- yes --> R[reset_game_loop<br/>advance to next round]
    B -- no --> C[Update music tempo<br/>play / stop current note]
    C --> D[Draw and move one alien<br/>serpentine sweep]
    D --> E[Draw spaceship]
    E --> F[Draw all live aliens<br/>two-frame animation]
    F --> G[Find lowest alien per column<br/>update shoot eligibility]
    G --> H{lowest alien<br/>reached ship row?}
    H -- yes --> Z[draw_end_screen]
    H -- no --> I[Draw shields]
    I --> J[Maybe draw and move mystery ship]
    J --> K[Aliens fire every 200 frames<br/>ship fires on clap plus cooldown]
    K --> L[Draw and move all lasers]
    L --> M[Steer ship from accelerometer tilt]
    M --> N[Draw persistants<br/>expire after N frames]
    N --> O[check_collision]
    O --> P[Swap buffer, then clear]
    P --> A
```

---

## Alien movement & animation

The armada reproduces the signature *Space Invaders* sweep. A counter, `alien_armada_drawn`, advances once per complete pass over the grid, and its value modulo 18 selects the current movement phase — eight steps right, one step down, eight steps left, one step down, then repeat. Horizontal steps are 2 px; vertical steps are 20 px. Each completed sweep also shortens the music's note duration (down to a floor), so the armada visibly and audibly accelerates as the game goes on.

```mermaid
stateDiagram-v2
    [*] --> MoveRight
    MoveRight --> MoveRight: cycles 0-7, x += 2
    MoveRight --> StepDownA: cycle 8, y += 20
    StepDownA --> MoveLeft
    MoveLeft --> MoveLeft: cycles 9-16, x -= 2
    MoveLeft --> StepDownB: cycle 17, y += 20
    StepDownB --> MoveRight: repeat, faster
```

Separately, each alien alternates between two bitmaps (`type` and `type + 1`) on a short cycle, giving the classic "waddling" animation. Which alien is allowed to shoot is tracked per column in `eligible_aliens[]`, which each frame records the lowest living row in every column; `alien_shoot()` then picks a random column and fires from that column's front-line alien.

---

## Collision handling

`check_collision()` (`collisions.c`) is the largest piece of game logic. It walks the alien-laser queue and then the single spaceship laser, testing axis-aligned bounding-box overlaps against every relevant entity and mutating game state through pointers so the next frame reflects the outcome. Transient effects (explosions, laser-cancel sparks, score pop-ups) are pushed onto the persistants queue, and hits trigger haptic feedback.

```mermaid
flowchart TD
    subgraph AlienLasers["For each alien laser"]
        A1{off bottom edge?} -- yes --> A2[spawn explosion, free laser]
        A1 -- no --> A3{hit spaceship?}
        A3 -- yes --> A4[explosion + revive ship + haptic<br/>end screen if 0 lives]
        A3 -- no --> A5{hit a shield?}
        A5 -- yes --> A6[degrade shield, haptic, free]
        A5 -- no --> A7{hit ship laser?}
        A7 -- yes --> A8[cancel both, spark, haptic]
        A7 -- no --> A9[re-enqueue laser]
    end
    subgraph ShipLaser["Spaceship laser, if fired"]
        B1{off top edge?} -- yes --> B2[reset laser to ship]
        B1 -- no --> B3{hit an alien?}
        B3 -- yes --> B4[kill alien, add score, explosion,<br/>haptic, reset laser]
        B3 -- no --> B5{hit a shield?}
        B5 -- yes --> B6[degrade shield, reset laser]
        B5 -- no --> B7{hit mystery ship?}
        B7 -- yes --> B8[add 100 or 107, reset laser]
    end
```

---

## Core data structures & rendering

**Ring-buffer queues.** Both `laser_rb_queue` (capacity 10) and `persistants_rb_queue` (capacity 20) are fixed-size circular buffers of object pointers, with `front`/`rear`/`length` indices and the usual `enqueue`/`dequeue`/`peek`/`is_full`/`is_empty` operations. They cap the number of simultaneous projectiles and effects to a fixed memory budget and let the loop cycle through live objects each frame (dequeue, act, and re-enqueue survivors).

**Persistent effects.** A `persistants_obj` carries a sprite type, color, screen position, and a remaining-frames counter. The game loop draws each one and decrements its counter, freeing it when it expires — this is what lets a single collision produce an explosion or a floating score that lingers for several frames instead of a single flash.

**Rendering.** Sprites are stored as 1-bit-per-pixel bitmaps in `draw.h` / `draw.c`. The `draw()` routine looks up the bitmap for a given sprite type and blits it into the back buffer pixel by pixel, coloring set bits and clearing the rest, and clips anything outside the playfield. Rendering is double-buffered: the loop draws the whole frame off-screen, calls `gl_swap_buffer()`, and clears the buffer for the next frame.

---

## What's not included

This repository is the game-logic source I authored. The following are referenced by the code but provided by the course hardware library or the project's build setup, so the sources here **will not compile on their own**:

- **Graphics / framebuffer:** `gl`, `fb`
- **Peripherals & drivers:** `i2c`, `i2s`, `music`, `haptic`, microphone / clap detection (`mic_clap_shoot`, `claps`), `screens`
- **System / runtime:** `malloc`, `timer`, `uart`, `gpio`, `rand`, `assert`, `printf`
- **Build system and program entry point** (`main`, Makefile / toolchain configuration)

---

## Collaborators

The modules in this repository are the parts of the game I engineered, but the full project was a team effort. Credit for the contributions noted in the source belongs to my teammates:

- **[Derek Maeshiro]** ([@derekmaeshiro](https://github.com/derekmaeshiro)) -- Haptics, Hall Sensor, and Microphone
- **[Kuzey Kantarcioglu]** ([@kuzeykantarcioglu](https://github.com/kuzeykantarcioglu)) -- Synchronized Game Audio

---

**Author:** Zachary Broveak
