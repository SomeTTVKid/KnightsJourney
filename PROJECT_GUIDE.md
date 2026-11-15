# Knight's Journey: Project Guide

## What this project is

Knight's Journey is a small 3D action/adventure game written in C++20 with raylib. It uses 3D billboard sprites for characters, items, and scenery, with a perspective camera following the player. The game currently has a main menu, three outdoor maps, and a blacksmith interior. The repository also contains the game's image, audio, and font assets.

This guide describes behavior implemented in the source as it currently stands. Features that are only represented by menu buttons, placeholders, comments, or TODOs are identified as such.

## Build and launch

- The [Makefile](Makefile) is based on raylib's desktop Makefile and expects GNU Make/MinGW on Windows, a C++20 compiler, and raylib. Its defaults point to `C:/raylib/raylib` and `C:/raylib/w64devkit/bin`; adjust those variables for another installation.
- The default target recursively gathers `.cpp` files and links the game as `KnightsJourney.exe` on Windows. The default build mode is `RELEASE` (`-O1`); `BUILD_MODE=DEBUG` uses `-O0` with debug symbols.
- Launch from the repository root. Asset paths in the source are relative paths such as `classes/player/artwork/player_idle.png`, so the executable needs to run with the project root as its working directory.
- The repository includes an executable and object files, but the build configuration is the source of truth for rebuilding. No build or test suite is documented in the repository.

## Runtime flow

1. [main.cpp](main.cpp) creates the raylib window and audio device, enables VSync, targets 60 FPS, reads monitor dimensions, and loads assets shared across scenes.
2. It creates one `Player`, registers it with `Scene` and `Projectile`, and asks the singleton `SceneManager` to enter the main menu.
3. Each frame, the main loop obtains delta time, calls `SceneManager::Update`, then calls `SceneManager::Draw`.
4. `SceneManager` owns the current scene through a raw pointer. A scene change unloads and deletes the old scene, constructs the selected scene, and calls its `Load`.
5. During play, the scene updates the shared player and its world objects, then builds a depth-sorted draw list. `SceneManager` draws the scene, screen-space UI, and transition overlay.
6. On exit, `main` closes the audio device and window.

Scene transitions requested by a level loader fade the screen out and in over 0.6 seconds. A requested destination is loaded at full fade. The player spawn point is set from the loader's exit position before the transition request.

## Source layout and responsibilities

| Area | Responsibility |
|---|---|
| [main.cpp](main.cpp) | Window/audio initialization, shared resource loading, player creation, and the frame loop. |
| [classes/scenes/](classes/scenes) | Base scene behavior and implementations for the menu, maps, and interior. |
| [classes/utilities/sceneManager.cpp](classes/utilities/sceneManager.cpp) and [classes/utilities/sceneManager.h](classes/utilities/sceneManager.h) | Singleton scene lifecycle, transitions, pause/death screens, global UI, time-of-day display, and depth ordering. |
| [classes/utilities/globalVariables.h](classes/utilities/globalVariables.h) | Global scene IDs, dimensions, scaling, shared state flags, IDs, sizes, font settings, and volume. The single global instance is defined in `globalVariables.cpp`. |
| [classes/entities/](classes/entities) | Shared billboard entity base class, animation frame selection, collider, and position/state accessors. |
| [classes/player/](classes/player) | Player movement, attacks, spells, health/mana, inventory, equipment, and player audio. |
| [classes/enemies/](classes/enemies) | Enemy pursuit, return-to-spawn behavior, attack cooldown, damage, and hit feedback. |
| [classes/projectiles/](classes/projectiles) | Projectile movement, lifetime, animation, and Fireball/FrostOrb/LightningBolt definitions. |
| [classes/items/](classes/items) | Item base, world pickup behavior, potion types, and the wooden sword. |
| [classes/npcs/](classes/npcs) | NPC collider, dialogue lines and dialogue navigation. |
| [classes/structures/](classes/structures) | Static scenery and resource prefabs: trees, stones, grass, signs, campfires, and buildings. |
| [artwork/](artwork) and [audio/](audio), plus class-local artwork folders | Runtime image and sound assets; the font is in [font/](font). |

### Shared state and object ownership

- The current player pointer, camera, selected inventory item, and object lists are static members on `Scene`. Scene implementations populate these shared lists when loaded.
- Enemies, NPCs, projectiles, and structures in the shared scene lists use `std::unique_ptr`; world items and inventory/equipment references use `std::shared_ptr`. General entities and level loaders are stored as raw pointers and explicitly deleted during scene unload.
- `LevelStates` in [classes/scenes/levelStates.h](classes/scenes/levelStates.h) is a global progression record that survives individual scene changes. It currently tracks whether the blacksmith was spoken to in the forest and town.
- `GlobalVariables` holds runtime flags such as pause, dialogue, inventory, fullscreen, debug mode, and popup visibility. These flags are read across multiple systems rather than owned by one scene.

## Scene and game content

Scene IDs are defined in [classes/utilities/globalVariables.h](classes/utilities/globalVariables.h). `SceneManager::ChangeScene` maps them to these implementations:

| ID | Scene | Current contents and behavior |
|---|---|---|
| `MAIN_MENU` | [mainMenu.cpp](classes/scenes/mainMenu.cpp) | Animated title and New Game, Load Game, Settings, and Quit buttons. New Game starts Level 01 and Quit exits. Load Game and Settings currently only print placeholder messages. |
| `LEVEL_01` | [level01.cpp](classes/scenes/level01.cpp) | Forest starter map with 16 oak trees, three goblins, a campfire, a town exit, test health/mana potions and wooden sword, and a blacksmith NPC until the forest conversation is completed. |
| `LEVEL_02` | [level02.cpp](classes/scenes/level02.cpp) | Town map with four buildings, nine birch trees, thirteen grass objects, and exits to the forest, Level 03, and the blacksmith interior. |
| `LEVEL_03` | [level03.cpp](classes/scenes/level03.cpp) | Small map with three large stones, two small stones, one spruce tree, and a return exit to town. |
| `BSINTERIOR` | [blacksmithInterior.cpp](classes/scenes/blacksmithInterior.cpp) | Interior map with a town exit and a blacksmith NPC after the forest conversation flag has been set. |

The base [Scene](classes/scenes/scene.cpp) owns the common gameplay loop. It handles level-loader and NPC interaction, player collision with entities/structures/NPCs, structure opacity when the camera ray passes through them, resource attacks, enemy/projectile collisions, item pickup, inventory clicks, regeneration, and player updates. Scene-specific `Load`, `Update`, `Draw`, and `Unload` methods set up map content and call into this shared behavior.

## Adding content

The Makefile discovers `.cpp` files recursively, so new source files under `classes/` are included automatically. Follow the existing header/source naming and keep resource loading and cleanup consistent with the scene or class that owns each asset.

### Adding a scene

1. Add a scene class under `classes/scenes/`, with a header and `.cpp`, deriving from `Scene`. Implement `Load`, `Update`, `Draw`, and `Unload`.
2. Add the scene to `GlobalVariables::SCENEIDS` in [globalVariables.h](classes/utilities/globalVariables.h). Add its header include and a matching case to `SceneManager::ChangeScene` in [sceneManager.cpp](classes/utilities/sceneManager.cpp); set `m_CurrentSceneID` to the corresponding gameplay ID.
3. In `Load`, load any scene-owned textures/sounds and assign scene audio, then call `Scene::Load()` as the existing scenes do. Set the player's world size and initial position from `GetSpawnPoint()`, then populate the shared `Scene::m_*` lists. If the scene has enemies, call `Enemy::SetTarget(m_Player)`.
4. For exits, create a `LevelLoader` with the destination scene ID and the desired player exit position, and add its pointer to `Scene::m_LevelLoaders`. The shared `Scene::Update` handles `E` interaction and uses the loader's exit position as the next spawn point.
5. In `Update`, add scene-specific rules and call `Scene::Update(dT)`. In `Draw`, begin 3D mode, draw the map floor/background, call `Scene::Draw()`, and end 3D mode. In `Unload`, call `Scene::Unload()` and unload textures/sounds owned by this scene.
6. Play through both directions of every exit and verify spawn points, map boundaries, collisions, and asset cleanup. Shared scene lists are cleared by `Scene::Unload`; don't manually delete objects held by their `unique_ptr` lists or level loaders already handled by the base unload.

### Adding an enemy

1. For a new enemy type, derive a prefab from `Enemy` (which derives from `Entity`) in `classes/enemies/`. Use the existing enemy constructor pattern to provide its texture, size, position, facing, collider setting, ID, health, movement speed, aggro range, and damage. Override `Update` or `Draw` only when its behavior differs from the shared enemy implementation.
2. Load its texture with the scene's other assets, then construct it in that scene and move the `unique_ptr` into `Scene::m_Enemies`.
3. Ensure `Enemy::SetTarget(m_Player)` is called when the scene loads. Level 01 does this explicitly; enemy AI uses this shared target.
4. Test spawn/return behavior, aggro distance, player collision, attack cadence, damage, and death cleanup. The base scene update already updates enemies and checks projectile hits against them.

### Adding an NPC

1. For the existing dialogue behavior, add the NPC's lines to the dialogue array in [npc.h](classes/npcs/npc.h). Create a vector of indices selecting the lines for this NPC.
2. Load the world sprite and dialogue/headshot texture, construct an `Npc` with those textures, size, position, facing, collider setting, ID, and dialogue indices, then move it into `Scene::m_Npcs`.
3. The base scene handles `E` when the player overlaps the NPC's interaction collider. Dialogue navigation is already handled by the UI: Space advances and Z steps back. Add scene-specific progression or quest changes in that scene's `Update`.
4. Test the interaction collider and dialogue list, including the last line: advancing past it closes the dialogue and resets its index.

### Adding a structure

1. Add a prefab deriving from `Structure` in the relevant header under `classes/structures/` (for example `trees.h`, `houses.h`, or `foliage.h`). Configure its texture, size, ID, and any needed collider bounds in its constructor.
2. For solid scenery, set up a valid world collider. For interactable/resource scenery, also configure the interaction collider; trees additionally initialize health, max health, tier, and leaf colliders. The tree-harvesting path in `Scene::Update` currently recognizes the tree structure ID.
3. Add a static texture member to the prefab, load it when the scene enters, construct the structure, and move it into `Scene::m_Structures`. Unload the texture when its owning scene unloads.
4. Verify collider bounds in debug mode, since `Structure::Draw` displays its solid, leaf, and interaction colliders there. Test player blocking, camera opacity, and any depletion/replenishment behavior.

### Adding a spell

1. Add a `Projectile` subclass in [projectile.h](classes/projectiles/projectile.h), following Fireball/FrostOrb/LightningBolt. Set its size, animated texture, lifetime, speed, damage, mana cost, cooldown, and casting/hit sounds in its constructor. The base projectile already handles direction, movement, animation, drawing, and lifetime.
2. Add static texture and sound members for the spell and load them in `LoadGlobalTexturesAndAudio()` in [main.cpp](main.cpp), using asset paths that exist in the repository. Add a separate icon image for the HUD if needed; the spell-selection code uses icon textures independently from projectile animation textures.
3. Wire the spell into all three spell-selection/casting switches in `Player::Update` in [player.cpp](classes/player/player.cpp): selected icon and displayed damage, mana cost, and projectile construction. Update the selection cycle's maximum/index handling too. These switches must stay in sync or the spell can display one icon but cast a different or uninitialized projectile.
4. If the spell has a special effect, add that effect where projectile collisions are processed in [scene.cpp](classes/scenes/scene.cpp); generic projectile damage and enemy collision are already handled there. Check whether it should also collide with structures or NPCs, since those collision paths are not generally enabled for structures.
5. Test selection, aim direction, mana availability/consumption, cooldown, hit/miss behavior, expiry, and scene transitions. Note that `Projectile`'s current base destructor plays `m_HitSound` whenever a projectile is destroyed, including expiry or scene cleanup; account for this if hit audio should play only on collision.

## Main gameplay systems

### Rendering and camera

Characters, projectiles, items, level loaders, and structures are rendered as billboards in 3D. `Scene::BuildFrame` gathers active objects into a variant draw list and `SceneManager::DepthBuffer` sorts it by world Z before `Scene::Draw` dispatches each object's `Draw`. The player camera follows the player in outdoor/interior scenes; the menu uses a fixed camera. Scroll-wheel input switches between perspective and orthographic camera projection during gameplay.

### Player

The player moves on the X/Z plane with WASD, faces left/right based on horizontal movement, and sprints while holding Shift. Scene code constrains movement to map bounds and blocks movement against colliders by restoring the previous position. Health and mana regenerate over time.

- Left mouse button performs a melee hit against enemies overlapping the player collider, subject to the shared tool-swing cooldown.
- Right mouse button casts the selected spell toward the mouse ray's intersection with the player's horizontal plane. Casting consumes mana, starts a cooldown, and adds a projectile to the scene list.
- Spell 1 cycles Fireball, FrostOrb, and LightningBolt. Their costs, damage, speed, lifetime, and cooldown are defined in [projectile.h](classes/projectiles/projectile.h).
- The inventory can hold up to three distinct entries; stackable items increase an existing entry's count. The current consumables restore health or mana. The wooden sword can be equipped to increase melee damage, but broader equipment interaction is incomplete.
- The axe state and tier currently have keyboard test controls. They allow damage to trees; the mining section is not implemented.

### Enemies and projectiles

Enemies target the shared player. Outside debug mode, an enemy enters combat when within its aggro radius, moves toward the player, attacks when its attack timer allows and colliders overlap, then returns toward its spawn location when combat ends. Player melee and projectiles apply damage; projectiles also apply a small directional knockback. Projectiles expire after their configured lifetime and are removed from the scene list during updates.

### Items, structures, and NPCs

World items expose a collider and can be picked up with `E` while nearby. Inventory UI supports selection, using consumables/equipment, and discarding an item. Structures provide map colliders; tree prefabs also provide interaction areas, tier/health, and depleted/replenished states. The axe can harvest trees whose tier requirement it meets. NPCs use a separate interaction collider and a list of selected dialogue entries; Space advances and Z steps back.

### HUD and game state

`SceneManager` draws the action bars, health/mana icons, inventory, selected item card, character panel, active quest text, minimap placeholder, and an in-game clock. The day/night tint is calculated from a 10-minute cycle. The quest text is currently a single string updated by the forest blacksmith conversation, not a general quest system. Pause and death screens show keybinds or a death label; Enter exits from either screen.

## Controls

These are the controls present in the implementation. The short [README.md](README.md) control list does not include every current key and should be kept in sync when controls change.

| Input | Behavior |
|---|---|
| WASD | Move |
| Left Shift | Sprint |
| E | Interact with an NPC/level loader or pick up a nearby item |
| Left mouse button | Melee attack; also click inventory/character-panel UI |
| Right mouse button | Cast the selected spell |
| 1 | Cycle spells |
| Mouse wheel | Switch camera projection |
| Tab | Toggle inventory |
| C | Toggle character panel |
| Escape | Close dialogue; otherwise clear/close UI and pause or unpause |
| Space / Z | Advance / step back in dialogue |
| F | Toggle fullscreen |
| Grave/backtick | Toggle debug mode |
| M | Print player and world coordinates |
| Enter | Exit from pause or death screen |

Temporary/test controls include `U` (print scene object counts), `2` (toggle axe), `3` (increase axe tier), `4` (toggle dyslexic font spacing), Up/Down (adjust test stats), and Left (increase game tick speed). Up also increases music volume in `SceneManager`.

## Performance opportunities

No profiler results are included with the project, and the current maps have modest object counts. The items below are the code paths most likely to matter if maps, enemies, or projectile counts grow; measure frame time first and optimize only after identifying a bottleneck.

### Highest potential frame-time impact when content scales

1. **World-wide collision and camera-ray checks — [scene.cpp](classes/scenes/scene.cpp).** `Scene::Update` scans entities, structures, NPCs, items, and enemies. For every collidable structure it performs player collision checks and up to two camera-ray/box tests (structure and leaves) to decide opacity. This is currently linear in world-object count each frame and can become a large CPU cost in dense maps. A spatial grid or other broad phase can restrict exact collision/ray tests to nearby or ray-relevant objects; static scenery can also avoid per-frame update work.
2. **Projectile-to-enemy checks — [scene.cpp](classes/scenes/scene.cpp).** Each projectile checks against each enemy, giving approximately `projectiles × enemies` box tests per update, plus projectile-to-NPC tests. A spatial partition or a projectile query against only nearby candidates becomes valuable with many simultaneous shots/enemies. For current small counts, the direct loops are simpler and likely adequate.
3. **Per-frame draw-list construction and sort — [scene.cpp](classes/scenes/scene.cpp), [sceneManager.cpp](classes/utilities/sceneManager.cpp).** Each draw rebuilds a list of active pointers, allocates a temporary sort vector and a replacement list, then sorts by Z (`O(N log N)`). As drawable counts rise, reuse reserved scratch storage, sort a compact index/pointer buffer in place, and cull off-camera objects before drawing. Billboard batching or instancing is a later rendering-level option if CPU draw submission becomes the measured bottleneck.

### Asset and rendering hitches

- **Repeated scene asset loads/unloads — scene `Load`/`Unload` methods.** Scenes load their textures and sounds on entry and unload them on exit. This can cause visible transition hitches and repeated disk/driver work when revisiting maps. A resource cache/manager with explicit shared ownership and a clear lifetime policy can avoid redundant reloads. Spell selection also unloads and reloads a spell icon texture in `Player::Update`; preloading the three icons once would remove that input-triggered load hitch.
- **Repeated formatted UI strings — [sceneManager.cpp](classes/utilities/sceneManager.cpp).** The character panel formats several stat strings every draw, and the spell cooldown string is formatted while active. This is a lower-priority CPU/allocation cost than world scans and sorting; cache formatted values or update them only when their source values change if profiling shows UI work matters.
- **Debug output — player/enemy/item destructors and temporary controls.** Console output is useful during development, but frequent logging in hot paths or large deletion bursts can stall the game. Keep diagnostics behind debug-only paths or remove them from performance builds if this becomes measurable.

For any optimization, compare representative scenes with debug rendering disabled, use the existing frame-time/FPS display or an external profiler, and verify that collision, depth order, and scene transitions remain behaviorally identical.

## Known gaps and direction

The source comments and current implementations indicate that save/load, settings, a complete quest system, richer equipment/unequip behavior, mining, additional spell effects, and more complete content are unfinished. Several control bindings are explicitly temporary. Treat TODOs in source and [TODO.txt](TODO.txt) / [PLANS.txt](PLANS.txt) as work notes, not as descriptions of shipped functionality.
