# Xenon gameplay code

How the game logic is put together, and the engine quirks it works around.

## Files

| File | What it does |
|---|---|
| `include/XenonCommon.h` | Tuning numbers (`Xenon::Tuning`), texture names, `px()`, sprite/body/animation helpers |
| `include/ShooterLevel.h`, `src/ShooterLevel.cpp` | The game: score, lives, wave director, HUD, **all spawn functions** |
| `include/ShooterCharacter.*` | Player ship: WASD/arrows, hold Space/J/Ctrl to shoot, 4 weapon levels, banking frames |
| `include/Enemy.*` | `EnemyKind::Drone / Rusher / Loner` movement + shooting |
| `include/Health.h`, `src/Health.cpp` | HP, invulnerability, hit flash, `onDeath` callback |
| `include/Projectile.h`, `src/Projectile.cpp` | Bullet data, off-screen cleanup |
| `include/Pickup.h`, `src/Pickup.cpp` | Weapon / Shield / Speed / Life / Score / Invulnerability |
| `include/Combat.h`, `src/Combat.cpp` | **All collision rules in one place** (`Combat::dispatch`) |
| `include/Effects.h`, `src/Effects.cpp` | `Lifetime` (explosions), `ScrollingBackground` |
| `include/BitmapText.h`, `src/BitmapText.cpp` | HUD text from `Font8x8.bmp` |

## Adding things

* **New enemy**: add a value to `EnemyKind`, a `case` in `Enemy::fixedUpdate` (movement) and in
  `ShooterLevel::spawnEnemy` (sprite, HP), a score/explosion case in `onEnemyKilled`, then use it in `runNextPattern`.
* **New wave**: add a `case` to `ShooterLevel::runNextPattern` (use `schedule(delay, ...)` to stagger spawns).
* **New pickup**: add to `PickupType`, `spawnPickup` (texture) and `collectPickup` (effect).
* **Balance**: everything is in `Xenon::Tuning` at the top of `XenonCommon.h`.

## Rules the code follows (because of how the engine works)

1. **Never create entities from a component's `update`/`fixedUpdate`/collision callback.** `Level` loops over its entity
   list while those run, so a `push_back` there is undefined behaviour. Use `ShooterLevel::Get()->queue([...](ShooterLevel& l){ ... })`;
   queued actions run at the end of `ShooterLevel::fixedUpdate`. Destroying is safe anywhere: `ShooterLevel::kill(entity)`.
2. **Set the Transform position before adding a `RigidBody2D`** (the Box2D body is created from it).
3. **Collision shapes need `enableContactEvents = true`** (off by default in `CollisionShape2D::Settings`), `addBody()` does it.
4. **Box2D never makes contacts between two kinematic bodies.** The player is kinematic, everything else is dynamic.
5. **Magenta is transparent** (hard-coded in `textured_quad.frag`). Hit-flash/blink use blend alpha 0 or 0.5 only, because
   the shader tests for exactly `1.0` after mixing and powers of two are exact.
6. **All textures are loaded in `createGame()` before `e.run()`**, the atlas is built once at the start of `run()`.
7. **Sprite sheet frame 0 is the bottom-left cell** (images are flipped on load). `readingOrder(cols, rows)` gives frames in
   normal top-left to bottom-right order.
8. **World units**: the quad is 2x2, so `Transform` scale is the *half* size, and 1 world unit is 8 pixels at 512x512.
   `px(N)` = scale for an N pixel sprite at 1:1, and the half extent of a matching collider.

## Engine fixes included (small, all in `AGP_Engine`)

* `Engine::run` called `level.update()` so `Level::onUpdate()` was never called. It now calls `onUpdate()`
  (whose default implementation calls `update()`, so existing levels behave the same).
* `PhysicsWorld2D::processContactEvents`: the second shape's callback received its **own** body as `other` (it looked up
  `shapeB` instead of `shapeA`). Fixed in the begin, end and hit loops.
* `Entity`: `if (!comp->m_enabled) return;` stopped iterating the remaining components when one was disabled.
  Now `continue`.

## Known limitations / ideas

* **Draw order**: the renderer ignores `zLayer` for atlas sprites and draws in entity-creation order. The HUD is created
  first so enemies and bullets are drawn over it. Sorting by `zLayer` in `Renderer::render` would fix it.
* The background texture (`galaxy2.bmp`, 640x480) is not seamless, so you may see a faint seam while scrolling.
* Missing from the original: boss, side-scrolling level layout (tile blocks in `Blocks.bmp`), missiles/laser/clone pods,
  sound. The `Pickup`/`Enemy`/`Combat` structure is meant to make those easy to add.
* `ShooterCharacter` ship banking: if the ship leans the wrong way, flip `LowFramesAreLeft` at the top of `ShooterCharacter.cpp`.