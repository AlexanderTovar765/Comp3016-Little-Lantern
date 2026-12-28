# Little Lantern

[![Build and test](https://github.com/AlexanderTovar765/Comp3016-Little-Lantern/actions/workflows/build.yml/badge.svg)](https://github.com/AlexanderTovar765/Comp3016-Little-Lantern/actions/workflows/build.yml)

A cosy, procedurally generated 3D platformer in C++17 and **OpenGL 4.5 (core profile)** (4.1 on macOS), built for COMP3016 Immersive Game Technologies. *(Developed as **Skyward Ruins**; renamed **Little Lantern** once the game found its identity. See [Changes from the proposal](#changes-from-the-proposal).)*

**Status: finished (December 2026). This is the final, submitted version of Little Lantern; no further changes are planned.** All 5 milestones are complete, and both playtest rounds were run and acted on. On top of the proposal it gained the Lightkeeper story, the character, the cosy pass, plank platforms, the character's detailed clothes, truly random levels, macOS support, and (from playtest round 2) original music, new sound effects and trampoline bounce pads. My signature ("ALEXANDER TOVAR") is shown on the title screen and HUD.

**Proposal:** submitted and approved on time in Week 7; deviations are listed in [Changes from the proposal](#changes-from-the-proposal).
**Video walkthrough:** [Watch the video walkthrough](https://youtu.be/6kEzYPA5Ln0)

> *Long ago, the sky folk moved up above the clouds. The nights up here are long and very dark, so lighthouses guide everyone safely home. But every night their fires burn a little lower, and little sparks of light drift away on the wind. You are Little Lantern: gather the stray light, carry it home, and keep the lighthouses glowing.*

Each level is a winding path of little floating islands, generated from a seed, high above a moonlit sea of clouds: wooden boardwalks with moss and tiny flowers round their edges, lamp posts, and bunting strung along the start and the end. You play **Little Lantern**, a small, friendly hooded wanderer with a lantern on a staff, hopping along the path to gather every **spark of light**. The light you gather burns inside the lantern: it glows brighter, and lights more of the dark around you, with each one. At the end of the path stands a **lighthouse**, its fire slowly dying: a meter at the top of the screen shows how long it has left, and each particle you collect feeds it a little. Bring it all the light and it **ignites**: two beams sweep out across the sky and the night turns to a warm, golden glow. If its candle burns down before you get there, your lantern flickers out.

Blue platforms swing from side to side and carry you with them; **bounce pads**, little candy-cane trampolines on coil springs, launch you up to higher platforms. You have **3 lanterns** (lives): each tumble costs one, and a puff of cloud carries you back to the last platform you stood on. When the last one goes out, the lights rest for the night (game over). Your **score is the number of lighthouses you relight**. Each level is a little longer than the last, and every level from 2 to 5 brings in a **new kind of platform**: wobbly crates, lifts, fluffy clouds that drift away for a moment, and frosty planks. Now and then a **side path** leads to a **spare lantern**. If your score makes the **high-score table**, you type three initials and your score is saved for next time. The HUD shows the light you've gathered, the lighthouse's candle, your lanterns, time, level and score. The platforms cast real-time shadows, and an original holiday waltz, sound effects and wind ambience play through irrKlang (through Apple's AVFoundation on a Mac).

The game opens on a **title screen**, then the **story**, then an **instructions screen** (goal, controls and a colour key), then the game. Esc goes back a screen, and quits from the title.

| Title | Story | Instructions | Light gathered | Ignition | Lighthouse relit |
|---|---|---|---|---|---|
| ![title](docs/title.png) | ![story](docs/story.png) | ![instructions](docs/instructions.png) | ![all the light gathered](docs/portal.png) | ![the lighthouse igniting](docs/lighthouse-ignition.png) | ![level complete](docs/level-complete.png) |

| A tumble | New high score | High scores |
|---|---|---|
| ![a cloud catches Little Lantern](docs/tumble.png) | ![entering initials](docs/high-score-entry.png) | ![high-score table](docs/game-over.png) |

![screenshot](docs/screenshot.png)

*The four platform types added after playtest round 1, each from the level it first appears on: wobbly crates (level 2), lifts (3), fluffy clouds (4) and frosty planks (5).*

![new platform types](docs/new-platforms.png)

## Controls

| Action | Key |
|---|---|
| Move | WASD / arrow keys (or left stick) |
| Jump (hold for higher) | Space (or A) |
| Orbit camera | Mouse, Q / E (or right stick) |
| Zoom | Scroll wheel | 
| Free / capture the mouse | Tab |
| Back to the title screen | Esc (Esc again on the title quits) |
| Continue on a menu | Enter or Space (or Start / A) |
| Restart the level (lives are kept) | R |
| Next level, after completing one | Enter |
| New high score: type your initials | A–Z / 0–9, Backspace to fix, Enter to save |
| Play again, after game over | Enter (or R) |
| Change seed without changing level (practice) | N / B |
| Free-fly debug camera | F2 (then WASD to fly, E / Q up / down, Shift faster) |
| Wireframe | F1 |
| Shadows on / off | F3 |
| Landing marker on / off | F4 |
| Frustum culling on / off | F5 |
| Mute | M |
| Screenshot (.bmp) | F12 |
| Quit | Esc on the title screen |

## What's in the project so far

| Feature | Where | Notes |
|---|---|---|
| Window and OpenGL 4.5 core context | `core/Window` | GLFW window, GLAD loads the GL functions, KHR_debug error output in Debug builds |
| Input | `core/Input` | Keyboard state, "pressed this frame" and mouse movement |
| Shader loading | `gfx/Shader` | Compiles and links external `.vert`/`.frag` files, reports errors, caches uniform locations |
| Meshes | `gfx/Mesh`, `game/Primitives` | VAO + VBO + EBO. The cube's geometry is built on the CPU (`MeshData`) and uploaded |
| Procedural sky | `shaders/sky.*` | Full-screen triangle; gradient, sun, value-noise clouds and haze below the horizon |
| Lighting | `shaders/lit.*` | Blinn-Phong sun, hemisphere ambient, face-edge darkening, fog, ACES tone mapping |
| **Procedural level generation** | `game/LevelGenerator` | Seeded random walk of platforms. Gaps and height steps come from the jump's projectile formula (`JumpPhysics`), and every jump is checked for reachability before a platform is accepted |
| Fly camera | `game/FlyCamera` | Mouse-look and WASD flying; now a debug view (F2) for inspecting levels |
| **Player controller** *(milestone 2)* | `game/Player` | Camera-relative movement with acceleration, variable jump height (release early for a short hop), coyote time (0.1 s) and jump buffering (0.12 s). Uses the same `JumpPhysics` numbers as the generator |
| **Collision** *(milestone 2)* | `game/Physics` | AABB collision resolved one axis at a time (X, Z, then Y), with sub-steps so fast falls can't pass through thin platforms, and push-out for overlaps |
| **Fixed-timestep physics** *(milestone 2)* | `app/App` | Physics runs at a steady 120 Hz whatever the frame rate. The player is drawn blended between the last two steps, so movement stays smooth |
| **Third-person camera** *(milestone 2)* | `game/OrbitCamera` | Orbits the player with smoothed, frame-rate-independent following; pitch and zoom are clamped |
| Checkpoints and respawn *(milestone 2)* | `app/App` | Falling below the level returns you to the last start or normal platform you stood on |
| **Moving platforms** *(milestone 2.5)* | `game/Level` | Blue platforms swing sideways across the path (`centre + axis × amplitude × sin(speed × t + phase)`). Each step, `Level` reports how far every platform moved, and the player is carried by the platform they stand on. Platforms are drawn blended between physics steps, like the player |
| **Bounce pads** *(milestone 2.5)* | `app/App` | Landing on an orange pad launches the player at `bounceSpeed` (19 vs 11 for a jump, roughly 3× the height). The generator plans the platform after a pad for this bigger arc |
| **Crystals** *(milestone 3)* | `game/Level`, `app/App` | The generator places crystals on platforms and floating over gaps, at heights a jump passes through (at least 6 per level). `Level` tracks which are collected; touching one (within 1.1 units of the player's centre) collects it. They bob, spin and glow, and pop when collected |
| **Exit portal and winning** *(milestone 3)* | `game/Level`, `app/App` | A ring above the goal platform, turned to face the path. It stays grey and locked until every crystal is collected, then glows purple and spins faster. Entering it completes the level, stops the timer and offers the next seed *(now the lighthouse, and the next level is a random one)* |
| **Title and instructions screens** *(milestone 3)* | `app/Menus`, `gfx/UiRenderer` | Drawn over the level, which slowly turns in the background. Layouts scale with the window size |
| **Pixel font** *(milestone 3)* | `util/PixelFont` | A hand-drawn 5×7 font (A–Z, 0–9, punctuation) stored as readable `'#'` rows, so text needs no font library |
| **Batched 2D drawing** *(milestone 3)* | `gfx/UiRenderer` | Every rectangle and font pixel in a frame goes into one vertex buffer and is drawn with **one draw call** (the instructions screen has thousands of quads) |
| Glow (emissive light) *(milestone 3)* | `shaders/lit.frag` | `uEmissive` adds light an object gives off itself, so crystals and the open portal stand out even in shade |
| **Shadow mapping** *(milestone 4)* | `gfx/ShadowMap`, `Renderer::shadowPass` | The scene's depth is drawn from the sun into a 2048×2048 map covering 64×64 units around the player. The map follows the player and is snapped to whole texels so edges don't shimmer. Soft edges come from 3×3 PCF on a hardware comparison sampler; slope-scaled bias and front-face culling in the depth pass prevent "shadow acne" |
| **Landing marker** *(milestone 4)* | `shaders/lit.frag` | The surface directly below the player darkens, whatever the sun angle, so you can always see where you'll land |
| **Procedural terrain** *(milestone 4)* | `util/Noise`, `game/Primitives` | Perlin noise written in the project (fBm hills plus ridged mountains) builds a 220×220 grid 45 units below the path, seeded by the level. It's coloured by height and slope (sand, grass, rock, snow) above animated water |
| **Procedural textures** *(milestone 4)* | `util/ProceduralTextures`, `gfx/Texture` | The stone-block and detail textures are generated in code and tile seamlessly; no image files. Platforms use **triplanar mapping**, so scaled boxes never show stretched textures, with moss on top faces *(platforms are now built from real planks, with the wood grain drawn along each plank)* |
| **Assimp models** *(milestone 4)* | `gfx/Model`, `assets/models` | The robot, crystal and portal *(now the scavenger, light particles, lighthouse and decorations)* load from OBJ/MTL files with Assimp. Each material becomes a part with its own diffuse (`Kd`) and glow (`Ke`) colour. The models are generated by `tools/gen_assets.py` |
| **Point lights** *(milestone 4)* | `shaders/lit.frag` | Up to 8 lights: the portal and the crystals nearest the player, with a smooth fall-off to zero at each light's radius |
| **Instanced rendering** *(milestone 5)* | `gfx/Mesh`, `Renderer::cullAndUpload` | Every platform is drawn in **one** `glDrawElementsInstancedBaseInstance` call. Per-instance matrices and colours sit in one buffer laid out as `[all platforms][visible platforms]`: the shadow pass reads the first block and the main pass the second, chosen with `baseInstance`. *(Now two groups, crates and planks, each laid out this way; see [Planks: real geometry](#planks-real-geometry).)* The buffer is orphaned each frame so the CPU never waits for the GPU |
| **Frustum culling** *(milestone 5)* | `game/Frustum.h`, `Renderer::cullAndUpload` | The six view planes are taken from the view-projection matrix (Gribb–Hartmann), and each platform's and model's bounding box is tested against them (model boxes are transformed with Arvo's method). The window title shows platforms and models drawn out of the total; F5 turns culling off to compare |
| **HUD** *(milestone 5)* | `app/Hud`, `gfx/UiRenderer` | Crystal counter (a diamond per crystal), timer, falls, "portal open" banner, a warning when you reach the portal too early, and a level-complete screen with your time *(now light gathered, the lighthouse's candle, lantern lives, level and score, on rounded panels)*. All drawn with the pixel font in one draw call |
| **Sound (irrKlang)** *(milestone 5)* | `audio/Audio` | Jump, land, bounce, collect, portal-open, fall and win effects, plus looping wind. Behind an `IAudio` interface: without the irrKlang SDK the game builds with a silent version, so it always runs. The sounds are synthesised by `tools/gen_assets.py` |
| **Squash & stretch** *(milestone 5)* | `app/App` | The player stretches on take-off and squashes on landing (more for harder landings), then springs back |
| **Locked / open portal** *(milestone 5)* | `shaders/lit.frag` | A locked portal is drawn nearly grey (`uSaturation`) with its glow off, so its state reads at a glance |

### Cosy pass: Little Lantern

Once the character was redesigned to be friendly, the darker "last scavenger in a wasteland" tone no longer fitted, and the game was renamed **Little Lantern**. The cosy pass changes how everything *feels* while keeping how everything *works*: the levels, platform rules, physics, lives, the lighthouse's fuel and all the tests are unchanged.

| Area | What changed | Where |
|---|---|---|
| **Story and wording** | A warm intro (the sky folk, lighthouses guiding everyone home, little sparks drifting away), gentle relit lines ("a kettle is whistling somewhere nearby"), and softer words everywhere: "your lantern flickered out", "WHOOPS! 2 lanterns left", "Goodnight – the lights rest for tonight" | `game/Story.cpp`, `app/Hud.cpp`, `app/Menus.cpp`, `App.cpp` |
| **Homely platforms** | Platforms are **built from real geometry**: each is a raft of thick, separate wooden planks (bevelled edges, gaps between the boards, slightly uneven lengths, nail heads, moss and tiny flowers creeping in at some plank ends). Plain platforms are natural wood; special ones are painted in their type's colour. See [Planks: real geometry](#planks-real-geometry) below | `game/PlatformKit` (layout, tested), `primitives::chamferedBox`, `App::addPlatformPieces`, plank surfaces in `shaders/lit.frag` |
| | Crumbling platforms are **wobbly crates** (light wood with a dark frame and a diagonal brace) | `SURFACE_CRATE` in `lit.frag` |
| | Cloud platforms are **fluffy clouds** made of overlapping puffs, drawn as a model filling the same box as the collider | `cloud_puff.obj`, `App::buildScene` |
| | Ice is **frosty planks** that glitter | `SURFACE_FROSTY` in `lit.frag` |
| | **Lamp posts** on about a third of the bigger platforms, and **bunting** along the start and goal platforms (built from short garland pieces, so long edges get more flags rather than stretched ones) | `game/Decor` (placement, tested), `lamp_post.obj`, `bunting*.obj` |
| **Kinder falls** | A tumble brings a **puff of little clouds** at the checkpoint and a bouncy pop back into shape. Lives are **little lantern icons** (a new `%` pixel-font glyph), and the extra-life pick-up is a **spare lantern** | `App::loseLife`, `util/PixelFont.cpp` |
| **Softer UI** | **Rounded, warm panels** and cream text throughout. Rounded corners are done in the UI fragment shader with a **signed distance function** (each vertex knows its position inside its rectangle), so the whole UI is still **one draw call**. The lighthouse's fuel is a **candle** that burns down, with a flickering flame | `gfx/UiRenderer` (`roundRect`), `shaders/ui.vert`, `shaders/ui.frag`, `app/Hud.cpp` |

The models are generated like the others, in `make_cozy_decor` in `tools/gen_assets.py`. Making them also fixed a small bug in the smooth-surface helper: at the very top of a rounded shape the normal had no direction and came out as zero, which showed as a dark spot. It now points straight out from the shape there (this also fixed tiny spots on the character's hood and eyes).

#### Planks: real geometry

![thick plank platforms](docs/planks.png)

The first version of the cosy platforms *painted* planks onto plain boxes in the fragment shader. They looked flat up close: no real gaps, and the boards never caught the light differently. Now every platform is **built from pieces**:

- **Planks.** One plank mesh (`primitives::chamferedBox`: 6 faces, 12 bevelled edges and 8 corner triangles, so edges catch the light) is reused for every board. `PlatformKit` lays thick boards side by side across the platform, each slightly longer or shorter than the next, with the occasional one sitting a hair low.
- **One plank thick.** `makeDecksThin` runs at the end of level generation and makes every plank platform exactly one plank thick, so what you see is what you stand on and bump into. It keeps each platform's top where it was, and the generator works out every jump from the tops, so all the jumps are unchanged (the existing reachability tests still pass).
- **Earlier version, playtested and dropped.** A first version also built brick walls under each deck (about 3,500 bricks a level, staggered courses turning the corners). After seeing it in the demo video I decided the brick base wasn't needed: lighter rafts of thicker planks fit the floating-in-the-clouds look better, and the platforms got simpler.

A level has about **250 to 320 planks**. They are all one instance of a shared mesh, so they are drawn with **one instanced draw call per pass** (see [Performance](#performance)). Each plank is placed relative to its platform's centre every frame, so planks move, lift and shrink with their platform. The shader gets the plank's own mesh coordinates, so the wood grain runs along each plank and the nails and moss sit at its ends. Crates and clouds are still drawn as before.

### Lightkeeper update (identity and narrative)

The game felt more like a tech demo than a game with its own identity. This update gives it a story and a mood, and turns the existing systems into parts of that story:

| Before | Now | Where |
|---|---|---|
| Cyan crystals | **Light particles**: small golden orbs with a soft halo and a light of their own | `App::addPickupsAndLighthouse` |
| Exit portal | **The lighthouse**, standing on the goal platform. Reaching it with all the light **ignites** it (3 seconds), then the level is complete. Without all the light, the tower is solid and the player is told what's missing | `game/Lighthouse`, `assets/models/lighthouse*.obj` |
| A plain timer | **The lighthouse's fuel**, shown as a meter at the top of the screen that flashes red under a quarter. Each particle collected adds 4 seconds. If it runs out, **the dark takes a life**, and the fire is rekindled to half | `Lighthouse::update`, `app/Hud` |
| A bright daytime sky | **Night above the clouds**: a moonlit cloud sea, stars, and very little ambient light, so the world is lit mostly by point lights. When a lighthouse ignites, everything blends to a **warm, golden relit palette** | `Renderer` (`Palette`, `RenderScene::worldLight`), `shaders/sky.frag`, `shaders/lit.frag` |
| — | **The light you carry**: an orb above the scavenger that grows, and lights a wider circle, with each particle | `App::addPickupsAndLighthouse` |
| — | **Additive glow pass**: soft halos and the two sweeping **lighthouse beams**, drawn with additive blending after everything else (no depth writes, so glows never hide each other) | `Renderer::glowPass`, `MAT_GLOW` in `lit.frag` |
| — | **Story**: an intro card between the title and the instructions, a line of story each time a lighthouse is relit, and "lighthouses relit" as the score. The title read *The Last Lightkeeper* at this stage *(now Little Lantern)* | `game/Story`, `menus::drawStory`, `app/Hud` |

**Milestone 1.5: the scavenger.** The robot didn't fit a lone figure carrying light through the dark, so the player is now a small, friendly **hooded wanderer**:
- a long teal cloak with **cloth folds** and a worn gold hem, a cream shoulder cape over it, and a belt with a buckle
- a big round hood with a cream rim and a drooping point with a pom-pom
- a round face with big shiny eyes that **blink** every few seconds, rosy cheeks and a small smile (a first version had a face lost in shadow with glowing eyes, but it looked like a villain, so it was redesigned to feel light-hearted)
- a red scarf with a knot, and two tapered tails with a gold stripe and a fringe
- a wooden staff with a hook, from which hangs a **lantern** (roof, handle, six-post frame)

The light you gather burns inside the lantern, flickering like a flame. Movement brings it to life:
- **The lantern swings** on its hook like a pendulum when you start, stop and turn (`game/Pendulum`, a damped spring driven by the player's acceleration in its own frame).
- **The scarf tails** stream back as you run and lift as you fall.
- **The body** leans into a run and bobs slightly with each stride, on top of the squash and stretch.

Everything is built from smooth surfaces with per-vertex normals: surfaces of revolution for the cloak, cape and lantern, plus tubes, ellipsoids and rings (`surface`, `lathe`, `tube`, `ellipsoid` and `torus` in `tools/gen_assets.py`). The lantern, eyes and scarf tails are separate models so they can move: each is drawn with its own matrix, built on top of the body's.

![the scavenger](docs/scavenger.png)

**Character detail pass.** I wanted the character to look less round, so three angular redesigns were built and tried in the game first: a pointed hood, a lantern-shaped body with a red roof, and a poncho with a traveller's hat. Each kept the same attachment points (eyes, lantern hook, scarf), so they could be previewed without changing any game code. Side by side, **the original was still the strongest**, so I kept its shapes and added more detail to its clothes instead:

![the three angular concepts next to the original](docs/character-concepts.png)

- an **embroidered band** of little gold diamonds above the hem, between two lines of stitching
- a **stitched seam** down the front with two wooden **toggle buttons**
- a **star brooch** on the cape, and stitching round the cape's edge
- a **mended patch** on the back, cross-stitched round its edge, and a seam stitched down the back of the hood (the camera mostly sees the character from behind, so the back gets detail too)
- a leather **pouch** on the belt, and a little glass **jar of collected light** tied to the right hip, which glows (it ties in with the scavenger story)

![before and after, front, back and side](docs/character-detail.png)

Every detail **follows the folds of the cloth**: `on_lathe` in `tools/gen_assets.py` works out the exact point on the cloak or cape at any angle and height, using the same shapes (`CLOAK_SHAPE`, `CAPE_SHAPE`) that `make_player` builds them from, so a stitch or a diamond can never float off or sink into the fabric. The details are added by `add_attire_details`. The model goes from about 8,400 to 20,900 triangles, which is still small for one character; nothing in the game code changed.

The 8 point lights are now chosen by importance (the player's light, the lighthouse, hearts, then the nearest particles), because in the dark every light matters.

### Added after playtest round 1

| Feature | Where | Notes |
|---|---|---|
| **Camera faces forward after a restart or fall** | `App::faceForward`, `OrbitCamera::yawLookingAlong` | The player and camera both turn towards the next platform (or back to the main path from the end of a side path). Also done when entering the game from the menus |
| **Lives, score and game over** | `game/RunState`, `app/Hud` | 3 lives (at most 9). A fall costs a life; the last one ends the run. The score is the number of levels cleared. The HUD shows hearts (up to 5, then a heart and a count, e.g. "♥ X7"), the level and the score, in a panel that sizes itself to fit its text, with "2 LIVES LEFT" / "+1 LIFE" messages *(now lantern icons and "2 LANTERNS LEFT", from the cosy pass)* |
| **New platform types, one per level** | `game/LevelGenerator`, `game/Level` | Level 2 crumbling platforms (shake for 0.6 s once stood on, fall, come back 2.4 s later); level 3 lifts (move up and down); level 4 cloud platforms (solid for 3.2 s of every 5, flicker for a second before vanishing); level 5 ice (12% grip, so you slide). A new type is guaranteed to appear on its first level, with a banner explaining it. Later levels are 2 platforms longer each, up to +8 |
| **Bonus side paths with extra lives** | `addBranch` in `game/LevelGenerator` | About half of levels get a 2–3 platform dead end branching off sideways, with a heart at the end. Every jump on it is checked in **both** directions, because the player must come back |
| **Sea of clouds instead of the ground** | `Renderer::setCloudSea`, `shaders/lit.frag` | The same Perlin-noise height field, squeezed sideways into billows and shaded as cloud tops, sits below the height where a fall costs a life |
| **Texture fixed to moving platforms** | `gfx/Mesh` (`InstanceData::extra`), `shaders/lit.vert` | Each platform instance also carries its resting centre. The vertex shader textures with `world position − current centre + resting centre`, so the stone no longer slides across moving platforms and lifts |
| Cloud and ice looks | `shaders/lit.frag` | Per-instance surface type: soft lavender cloud with wrap-around lighting, or glossy ice with a Fresnel sheen |
| **High-score table with initials** | `game/HighScores`, `App::handleNameEntry`, `app/Hud` | The top 10 runs. A score that makes the table asks for 3 initials on the game-over screen; while typing, every key goes to the initials (M doesn't mute, R doesn't restart). Saved to `highscores.txt` beside the game's resources (or `--highscores FILE`), so it stays after the game closes. The game-over screen shows the top 5 (plus your new entry if lower down, highlighted), and the title screen shows the top score |
| Heart model and new sounds | `tools/gen_assets.py` | An extruded heart model, plus extra-life, crumble and game-over sounds, all generated |
| **Truly random levels** *(added later, from my own playing)* | `nextLevelSeed` in `game/RunState`, `main.cpp`, `App::nextSeed` | Every game used to start on seed 1 and count up, so the levels always came in the same order. Now each game starts on a **random seed**, and every new level and every new run after a game over gets a fresh random one (never the same level twice in a row). Starting with `--seed N` keeps the old behaviour (N, N+1, ...), and so do smoke tests, so tests, screenshots and seeds mentioned in this README can still be repeated exactly. R still restarts the same level, and N / B still step through seeds for practice |

### Added after playtest round 2

Players wanted **music that fits the cosy tone**, with **sound effects**, and said **bounce pads looked the same as ordinary platforms**. The round was played without sound by accident, because irrKlang hadn't been set up on that PC, so that is fixed too. See [the round 2 results](docs/playtesting/round-2-results.md).

| Feature | Where | Notes |
|---|---|---|
| **Music: "Lantern Waltz"** | `tools/gen_audio.py`, `IrrKlangAudio::startAmbience` | An original cosy holiday waltz in G major (3/4 at 132 bpm): music box tune, sleigh bells on every beat, a plucked bass and harp "oom-pah-pah", soft strings and a small reverb. The second time round a glockenspiel doubles the tune an octave up. 87 seconds, looping seamlessly (the reverb tail is wrapped round to the start). Generated from scratch in Python and compressed to OGG (1.3 MB; plus an M4A copy for macOS), so there are no samples and no copyright questions. It plays quietly under the effects from the moment the game opens |
| **New sound effects** | `tools/gen_audio.py` | All 11 rebuilt in the same bell-and-wood palette and key as the music (they were chiptune beeps): bell arpeggio for light, a wooden knock on planks, a springy "boing" for bounce pads, a slide and cloud "poof" for a tumble, a bell fanfare with sleigh bells when a lighthouse is relit, a lullaby phrase for "goodnight", softer wind |
| **Sound that's hard to miss** | `CMakeLists.txt`, `menus::drawTitle`, `IAudio::hasSound` | CMake now finds the irrKlang SDK by itself (see [Sound](#sound-irrklang)). A build without sound shows **"NO SOUND IN THIS BUILD - SEE README"** on the title screen, so it is noticed before a playtest starts |
| **Trampoline bounce pads** | `make_bounce_pad` in `tools/gen_assets.py`, `App::buildScene`, `kBouncePadHalfExtents` | A holiday trampoline: candy-cane striped mat in a wooden frame, on a ring of coil springs, with gold corner knobs and a gold star. It **squashes down on its springs and wobbles back** when you bounce. Bounce pads keep their full-height box (they aren't thinned like plank decks), with the top where it always was, so jumps are unchanged |

![a bounce pad](docs/bounce-pad.png)

Platform colours show their type: meadow green = start, natural wood = normal, painted blue = moving, candy-cane trampoline = bounce pad, lilac = the lighthouse's platform; from later levels, wobbly crates = crumbling, mint = lift, fluffy clouds = cloud, frosty planks = ice. *(Originally sand, orange, purple, terracotta, teal and lavender blocks; softened in the cosy pass.)*

## Building (Visual Studio 2022)

1. **File → Open → Folder…** and choose this folder.
2. Visual Studio configures CMake automatically. The first time, **GLFW and Assimp are downloaded** as zips from their official GitHub releases; Git does not need to be installed. Assimp is built with only the OBJ importer, but **the first build takes a few minutes**. Its source goes in `.deps/assimp` (a short path, to stay under Windows' path-length limit). GLM is bundled in `external/glm`.
3. Choose **SkywardRuins.exe** as the startup item and press **F5**. The shaders and assets are copied next to the executable on every build.

#### Sound (irrKlang)

The game's sound uses the 64-bit **irrKlang 1.6** SDK. Without it the game still builds and runs, just silently, and the title screen says **"NO SOUND IN THIS BUILD - SEE README"**.

1. Unzip the SDK into the project's **`external/`** folder (e.g. `external/irrKlang-64bit-1.6.0`), or into `C:/libs/`. CMake **finds it automatically** there, and also in your Downloads or Desktop, or wherever an `IRRKLANG_ROOT` environment variable points. You can still set the CMake variable `IRRKLANG_ROOT` yourself (Project → CMake Settings).
2. Delete the CMake cache (Project → Delete Cache and Reconfigure) so it looks again. The CMake output says "irrKlang SDK found automatically in …".
3. Build. The irrKlang DLLs are copied next to the exe automatically, and the console says "Audio: irrKlang".

*Note:* Ambiera now only offers irrKlang downloads to existing licensees, so keep a copy of the SDK the module provided. On macOS the game uses Apple's built-in audio instead (see [Building on macOS](#building-on-macos-vs-code)).

Command line:

```bash
cmake -S . -B build
cmake --build build --config Release
./build/SkywardRuins --seed 7
```

Without `--seed` every game starts on a random level; with `--seed N` it starts on seed N and counts up from there, which is handy for testing or for showing someone a particular level.

Options: `--seed N`, `--width W --height H`, `--no-vsync`, `--gl41`, `--screen title|story|instructions|game|gameover`, `--level N`, `--smoke-test FRAMES`, `--screenshot FILE.bmp`, `--highscores FILE`.

## Building on macOS (VS Code)

Macs only support OpenGL up to **4.1**, so the game has a small **OpenGL 4.1 path** for them. It looks and plays the same: only three things differ, and only on a 4.1 context.

| On OpenGL 4.5 (Windows, Linux) | On OpenGL 4.1 (macOS) |
|---|---|
| Instanced platforms drawn with `glDrawElementsInstancedBaseInstance` (4.2), which picks where in the instance buffer to start | `glDrawElementsInstanced`, with the instance attributes pointed that far into the buffer first (`Mesh::drawInstanced`); still one draw call per group |
| Shaders compiled as `#version 450 core` | The same shaders compiled as `#version 410 core`; they use nothing newer than GLSL 4.10 (`Shader.cpp`) |
| OpenGL debug messages in Debug builds (4.3 / `KHR_debug`) | Skipped; Macs don't offer them |

The window asks for 4.5 first and falls back to 4.1 (on a Mac it asks for 4.1 straight away), so the same code runs everywhere. The title screen's corner shows which version is in use, and **`--gl41`** forces the 4.1 path on Windows, to check it there. It was tested with Mesa capped at OpenGL 4.1 and GLSL 4.10 (same pictures as 4.5, no OpenGL errors), and the project builds with Clang (the Mac's compiler) with no warnings.

**One-time setup** (in the Terminal app):

```bash
xcode-select --install          # Apple's compiler tools (skip if already installed)
/bin/bash -c "$(curl -fsSL https://raw.githubusercontent.com/Homebrew/install/HEAD/install.sh)"   # Homebrew, if you don't have it
brew install cmake glfw assimp
```

**In VS Code:** install the **C/C++** and **CMake Tools** extensions (by Microsoft), then **File → Open Folder…** and choose this folder. When asked for a kit, choose **Clang**. Click **Build** in the status bar, set the launch target to **SkywardRuins**, and click the ▶ (Run) button.

**Or from the Terminal**, in this folder:

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
./build/SkywardRuins
```

The console should say `Using the OpenGL 4.1 path (macOS)` and `Audio: macOS (AVFoundation)`.

**Sound on a Mac:** irrKlang's Mac library predates Apple-chip Macs, so on macOS the game plays its music and sound effects through Apple's own **AVFoundation** (part of macOS, not a third-party library) in `src/audio/MacAudio.mm`, an Objective-C++ file that CMake only builds on Apple. It plays `music.m4a`, because macOS can't play OGG. **Windows is unaffected**: it always uses irrKlang, and the Mac file isn't compiled there, so the same code works for testing on a Mac and for the Windows submission.

## Testing

`sr_tests` (run with `ctest --output-on-failure`) has 55 tests and about 91,600 checks. They cover:
- AABB maths, the jump-reach formula, generator determinism, **every jump in 500 seeds being reachable**, no overlapping platforms, level structure, cube winding, the fly camera
- *(milestone 2)* landing exactly on a platform, walls stopping movement, push-out from overlaps, the player settling on the ground, **jump height matching the formula**, short hops when jump is released early, coyote time, riding a moving platform, and the orbit camera's limits
- *(milestone 2.5)* moving-platform movement matching the reported deltas, static platforms never moving, **the player staying on a generated moving platform for 5 seconds**, and a bounce reaching the predicted height
- *(milestone 3)* crystals collected only once, **the portal opening only after the last crystal**, the portal standing on the goal platform, and **every crystal in 300 seeds being reachable**; every pixel-font glyph being well formed
- *(milestone 4)* noise being deterministic, within −1..1 and smooth; terrain mesh size and unit-length normals; the water plane facing up; textures tiling seamlessly; the stone texture's block pattern
- *(milestone 5)* frustum culling keeping boxes in view, culling boxes behind, beside and beyond the camera, and keeping boxes that only partly reach into view; the crystal icon glyph
- *(playtest round 1)* the camera facing along the path; lives, score and game over; **new platform types appearing only from their level, and always on it**; longer levels; **side-path jumps reachable both ways** with the heart at the end; crumbling platforms falling and returning; **clouds only vanishing after flickering, and never solid while invisible**; lifts counting as reachable at their best height; ice making the player slide; **the high-score table staying in order, capped at 10, ignoring scores of 0, and surviving a save and load** (including a damaged file). The reachability, overlap and crystal tests now run over levels 1–6
- *(cosy pass)* decorations standing on their own platform's top, **lamp posts only in the corners of big ordinary platforms** (about a third of them), bunting only on the start and goal platforms, and the same level always getting the same decorations; the new lantern glyph
- *(cosy pass, planks)* the **chamfered box** mesh being closed, with every triangle facing outwards and matching its normal; on 40 generated levels, every plank platform being **exactly one plank thick**, **every plank fitting inside its platform**, the deck covering the whole top and sitting **exactly at the height the player stands on**, the layout being repeatable, and crates and clouds getting no planks; thinning a platform **keeping its top** (and leaving crates alone)
- *(after playtest round 2)* every bounce pad being exactly the trampoline model's size, never a plank deck and never thinned
- *(random levels)* the next seed counting up when `--seed` was given, and otherwise always being in range, never the level just played, and actually varying
- *(milestone 1.5)* the lantern's pendulum hanging still at rest, swinging back when speeding up forwards (and holding the expected angle), overshooting and then settling within 2 seconds, swinging the other way when moving sideways, and never passing its limit
- *(Lightkeeper update)* **the lighthouse burning down, going out exactly once and being rekindled**, never holding more than full fuel, longer levels getting more fuel; **an ignited lighthouse never going out or burning fuel**, and being fully lit after the ignition time; **every character in the story text existing in the pixel font**, and the relit lines repeating after the last one
The game logic (`sr_core`) contains no OpenGL, which is why it can be tested without a window.

**Smoke test:** `SkywardRuins --smoke-test 300 --screenshot out.bmp` (add `--level 5` to start on a later level, or `--screen gameover`) plays scripted input, saves the last frame and prints the draw calls and culling counts, so the whole pipeline (window, shaders, Assimp, rendering) is checked end to end. Debug builds also report OpenGL errors through `KHR_debug`.

**Continuous integration:** every push is built and tested automatically by GitHub Actions ([`.github/workflows/build.yml`](.github/workflows/build.yml)): on Windows with Visual Studio, and on Linux with GCC, where the smoke test also runs under a virtual display and the screenshot is kept with the run. The badge at the top shows the latest result.

## Exception handling

Failures that would otherwise crash or silently produce a broken scene are reported with `std::runtime_error` and caught once in `main.cpp`, which prints the message and exits with a non-zero code. Errors thrown this way include:

| Where | What fails |
|---|---|
| `core/Window.cpp` | GLFW initialisation, creating an OpenGL 4.5 or 4.1 context, loading OpenGL functions with GLAD |
| `gfx/Shader.cpp` | Missing shader file, GLSL compile error (with the driver's log), shader link error |
| `gfx/ShadowMap.cpp` | Incomplete shadow-map framebuffer |
| `gfx/Model.cpp` | Assimp failing to load an OBJ/MTL model (with Assimp's error string) |
| `util/Paths.cpp` | `shaders/` not found next to the executable |

Where a missing component shouldn't stop the game, it degrades gracefully instead of throwing: no irrKlang SDK falls back to a silent `IAudio` implementation with a "NO SOUND IN THIS BUILD" notice on the title screen; a GPU without OpenGL 4.5 falls back to 4.1; and `HighScoreTable` ignores damaged or empty `highscores.txt` files (covered by unit tests). Debug builds also print OpenGL errors through `KHR_debug` rather than failing silently.

## Performance

Two optimisations from the proposal are built in, and both can be checked live: **F5** toggles frustum culling, and the window title shows the FPS, draw calls and how many platforms and models were drawn.

**Instanced rendering.** All the platforms share one cube mesh. Instead of one draw call each, their transforms and colours go into one buffer and are drawn with a single `glDrawElementsInstancedBaseInstance` call. That is **1 call instead of 22 in each pass** (shadow pass and main pass), so 2 calls instead of 44 per frame. Levels now have 25 to 33 platforms plus side paths, and it is still 1 call per pass.

*Cosy pass (planks):* the instance buffer now holds two groups (box platforms such as crates, and planks). Each group is listed twice, once with every instance for the shadow pass and once with only the visible ones for the main pass. A level's **250 to 320 planks** take **1 draw call per pass**. Drawn one at a time they would take over 500 calls a frame. Culling works on every plank too: on seed 3, level 2, at frame 120, it drew 185 of 261 planks. The window title shows this as "planks drawn/total".

**Frustum culling.** Each frame the six planes of the camera's view volume are extracted from the view-projection matrix (Gribb–Hartmann), and every platform's and model's box is tested against them. Only visible platforms go into the instance buffer for the main pass. The shadow pass still draws every platform, because one outside the view can still cast a shadow into it.

Measured with the built-in smoke test (`--seed 1 --smoke-test N`, last frame), culling on and off:

| Camera position | Culling | Draw calls | Platforms drawn | Models drawn |
|---|---|---|---|---|
| Start, level in front | On | 30 | 22 / 22 | 8 / 9 |
| | Off | 33 | 22 / 22 | 9 / 9 |
| Frame 300, level partly in view | On | **24** | **4 / 22** | **2 / 9** |
| | Off | 33 | 22 / 22 | 9 / 9 |
| Frame 120, facing away from the level | On | **18** | **0 / 22** | **0 / 9** |
| | Off | 33 | 22 / 22 | 9 / 9 |

When the level is in view nothing can be skipped. Facing away, the main pass draws no platforms or models at all, and the GPU does no vertex or fragment work for them.

*These were measured before playtest round 1 (commit `628c97d`). Since then the scripted run starts facing along the path, and level 1 has 25 platforms. At frame 300 on seed 1, culling now draws 14 of 25 platforms and 5 of 9 models (28 draw calls, against 32 with culling off).*

*Cosy pass: the decorations (lamp posts, bunting, cloud puffs) and the character's separate parts add draw calls, because each model part is drawn on its own: at frame 120 on seed 1 the scene now takes about 160 draw calls (it was about 80). The planks added later only cost 2 more (they are instanced). *Measured again after the character detail pass (17 Dec): 171 draw calls at frame 120 (225 of 245 planks and 26 of 33 models drawn) and 164 at frame 300 (127 of 245 planks, 20 of 33 models). The detailed clothes are part of the same model, so they add triangles but no draw calls.* That is still far below what a GPU handles easily, but the bunting pieces are an obvious next candidate for instanced rendering, like the platforms.*

Other choices made for speed:
- The game logic runs at a **fixed 120 Hz**, independent of the frame rate, so a slow frame never changes the physics.
- The **shadow map is 2048 × 2048 and covers only the area around the player**, so its resolution isn't spread over the whole level. The shadow camera is snapped to whole texels so shadow edges don't shimmer as you move.
- Each **shader uniform location is looked up once** and cached, not every frame.
- **All menu and HUD text is drawn in one draw call**: `UiRenderer` collects every letter and panel into one buffer and draws them together.
- **Textures are generated once** at start-up, with mipmaps.

## Playtesting

Playtesting ran in two rounds. Each round tested one build, recorded the results, and led to fixes committed as `Playtest N fixes: …`. The problems found, and what was done about each, are listed in that round's results.

| Document | Purpose |
|---|---|
| [Playtest plan](docs/playtesting/playtest-plan.md) | Goals, session steps (about 15 minutes per tester) and what to record |
| [Feedback form](docs/playtesting/feedback-form.md) | 13 rating questions (1–5), difficulty, and 5 open questions |
| [Round 1 results](docs/playtesting/round-1-results.md) | Ratings, times and falls, findings and the changes made |
| [Round 2 results](docs/playtesting/round-2-results.md) | Findings (music and sound, bounce pads) and the changes made |

| Round | When | Build | Testers | Status |
|---|---|---|---|---|
| 1 | 7 Dec 2026 | `628c97d` | 3 | Done: 6 findings, all acted on ([results](docs/playtesting/round-1-results.md)) |
| 2 | 22–23 Dec 2026 | `8a7e320` | 2 (1 returning, 1 new) | Done: players wanted music and sound effects that fit the cosy tone (the build was accidentally silent) and couldn't tell bounce pads apart; both acted on ([results](docs/playtesting/round-2-results.md)) |

**Round 1 → round 2 (average ratings out of 5):** enjoyed playing **2.7 → 4.5**, HUD easy to read **3.0 → 5.0**, level layouts fair **3.0 → 4.5**, understood the goal **3.7 → 5.0**. Light was slightly harder to spot (5.0 → 4.0), and controls and camera dipped a little (4.7 → 4.0). The project ended after round 2, so its own fixes weren't playtested again.

## Playtesting reflection

**Who participated:** round 1 had three anonymised peers (T1–T3); round 2 had two — one returning from round 1 and one new. No personal data was recorded beyond those labels.

**What was tested:** each session took about 15 minutes on seed 1, starting from the title screen, with the same 13 rating statements (1–5), a difficulty rating, timings, fall counts and five open questions ([feedback form](docs/playtesting/feedback-form.md)). We looked at goal clarity, controls, jumping, camera, level fairness, HUD readability, platform and light visibility, sound, and enjoyment.

**Feedback received:** round 1's six findings were the camera not facing forward on restart, no lives or score, no new platform types after level 1, sliding textures on moving platforms, no bonus side paths, and ground that clashed with the sky setting. Round 2, played accidentally without sound, asked for cheerful holiday music and sound effects, and bounce pads that look distinct from ordinary platforms. Full ratings and observations are in [round 1 results](docs/playtesting/round-1-results.md) and [round 2 results](docs/playtesting/round-2-results.md).

**Changes implemented:** all six round 1 findings became the *Playtest 1 fixes* commit (`c78d865`), and both round 2 findings were acted on in `b278367` — "Lantern Waltz", 11 rebuilt sound effects, automatic irrKlang discovery with a no-sound warning, and candy-cane trampoline bounce pads. Enjoyment rose from 2.7 to 4.5 out of 5, HUD readability from 3.0 to 5.0, level fairness from 3.0 to 4.5 and goal clarity from 3.7 to 5.0; the returning tester said "This is much better".

**Remaining limitations:** the sample was small (3 then 2 testers), the round 2 build was silent by accident, the round 2 fixes were not playtested a third time, light was slightly harder to spot after the cosy colour pass (5.0 → 4.0), and controls and camera dipped a little (4.7 → 4.0). A third round would check that the music isn't tiring over a long session and that players spot bounce pads before landing on them.

## Project layout

```
src/
  app/    App (main loop, screens), Menus (title + instructions), Hud and main()
  core/   Window (GLFW + GLAD), Input, GL debug output
  gfx/    Shader, Mesh, Model (Assimp), Texture, ShadowMap, Renderer, UiRenderer
  audio/  IAudio + irrKlang (Windows, Linux), AVFoundation (MacAudio.mm, macOS only) and silent versions
  game/   (no OpenGL) LevelGenerator (platform types by level, side paths), Level (moving, crumbling and cloud platforms,
          crystals, hearts, portal), RunState (lives and score), HighScores (top 10, saved to a file), Lighthouse (fuel and ignition), Pendulum (the lantern's swing), Decor (where lamp posts and bunting go), PlatformKit (the planks each platform is built from),
          Story (all the story text), Physics (JumpPhysics + collision), Frustum, Player,
          OrbitCamera, FlyCamera, Primitives, AABB
  util/   Resource path lookup, PixelFont, Perlin noise, procedural textures
shaders/  lit, shadow, sky, ui (.vert/.frag)
assets/   models (OBJ/MTL) and sounds (WAV), generated by tools/gen_assets.py
tools/    gen_assets.py (models, and calls gen_audio.py), gen_audio.py (music and sound effects)
tests/    Unit tests
docs/     Screenshots, AI log, architecture diagram, playtesting documents
.github/  CI workflow (build and test on Windows and Linux)
external/ GLAD (generated for GL 4.5 core), GLM (bundled headers)
```

## Architecture

The code is split into layers that only depend downwards. `game/` holds all the gameplay rules and contains **no OpenGL**, so it is built as a separate library (`sr_core`) and unit-tested without a window. `gfx/` turns the game state into draw calls, and `App` owns everything and runs the loop. Audio sits behind an interface, so the game runs (silently) on a machine without irrKlang.

```mermaid
classDiagram
    direction TB

    namespace app {
        class App {
            -AppOptions m_options
            -Window m_window
            +run() int
            -fixedUpdate(dt)
            -buildScene(time, alpha) RenderScene
        }
        class Window
        class Input
        class menus {
            <<namespace>>
        }
        class hud {
            <<namespace>>
        }
    }

    namespace gfx {
        class Renderer {
            +render(RenderScene, size, settings)
            +stats() RenderStats
        }
        class UiRenderer {
            +rect()
            +text()
            +end()
        }
        class Shader
        class Mesh
        class Model {
            Assimp loader
        }
        class Texture2D
        class ShadowMap
    }

    namespace util {
        class PixelFont {
            <<namespace>>
        }
        class PerlinNoise
    }

    namespace audio {
        class IAudio {
            <<interface>>
            +play(sound)
            +setMuted(bool)
        }
        class IrrKlangAudio
        class SilentAudio
    }

    namespace game {
        class LevelGenerator {
            +generate(seed, level) LevelDesc
        }
        class JumpPhysics {
            +maxHorizontalReach(dy, speed) float
        }
        class Level {
            platforms, crystals, hearts, portal
            +update(dt)
        }
        class Player {
            +update(dt, input, ...) PlayerEvents
        }
        class RunState {
            lives, score, best
            +loseLife() bool
            +gainLife() bool
            +levelCleared()
        }
        class Lighthouse {
            fuel, ignition
            +update(dt) bool
            +addFuel(seconds)
            +ignite()
        }
        class Decor {
            <<functions>>
            +placeDecorations(level)
        }
        class PlatformKit {
            <<functions>>
            +buildPlatformPieces(platform, salt)
        }
        class Story {
            <<namespace>>
            +intro()
            +relitLine(level)
        }
        class HighScoreTable {
            top 10: initials + score
            +insert(initials, score) int
            +load(path) / save(path)
        }
        class Physics {
            <<functions>>
            moveAndCollide()
        }
        class Frustum {
            +intersects(AABB) bool
        }
        class OrbitCamera
        class FlyCamera
    }

    App *-- Window
    App *-- Renderer
    App *-- UiRenderer
    App *-- "3" Model
    App *-- IAudio
    App *-- LevelGenerator
    App *-- Level
    App *-- Player
    App *-- RunState
    App *-- HighScoreTable
    App *-- Lighthouse
    App ..> Decor : lamp posts, bunting
    App ..> PlatformKit : planks
    App ..> Story
    App *-- OrbitCamera
    App *-- FlyCamera
    App ..> menus
    App ..> hud
    Window ..> Input

    IAudio <|.. IrrKlangAudio
    IAudio <|.. SilentAudio

    Renderer *-- "3" Shader
    Renderer *-- Mesh
    Renderer *-- Texture2D
    Renderer *-- ShadowMap
    Renderer ..> Frustum : culls with
    Renderer ..> PerlinNoise : cloud sea
    Model *-- Mesh
    UiRenderer *-- Shader
    UiRenderer ..> PixelFont
    menus ..> UiRenderer
    hud ..> UiRenderer

    LevelGenerator ..> JumpPhysics : checks every jump
    Level ..> LevelGenerator : built from LevelDesc
    Player ..> Physics
    Player ..> JumpPhysics
    Player ..> Level : collides with
```

*Each shaded box is a source folder. Filled diamond: owns. Hollow triangle: implements. Dashed arrow: uses.* GitHub draws this diagram automatically from the text.

The main loop runs the game logic at a **fixed 120 Hz** and renders as fast as the screen allows, blending between the last two physics states. That keeps jumps identical on every machine and lets the tests replay physics exactly.

## Game programming patterns

- **Layered architecture / separation of concerns:** `game/` has no OpenGL and builds as `sr_core`, `gfx/` turns a `RenderScene` into draw calls, and `app/` owns the window, loop and screens. Keeping game rules independent of rendering is what makes the 55 unit tests possible without a window.
- **Game loop with a fixed timestep:** `App` steps the physics at 120 Hz and interpolates rendering between steps, so the game plays the same at any frame rate.
- **State machines:** the screens (title, story, instructions, playing, game over, level complete), `RunState` (lives, score, seed, level) and the `Lighthouse` (burning, out, ignited) are explicit states with defined transitions, which also makes their behaviour unit-testable.
- **Strategy / dependency inversion:** `IAudio` separates the game from its audio backend — `IrrKlangAudio` on Windows, `MacAudio` on macOS, and a silent fallback when no SDK is present — so gameplay code never names a sound library.
- **Flyweight / instanced rendering:** all platforms share one cube mesh, and platform and plank transforms are packed into an instance buffer so hundreds of pieces draw in one call per pass. `RenderScene` acts as a per-frame snapshot passed down to `Renderer`.
- **Composition for animation:** the character's moving parts (lantern on a pendulum, scarf tails, blinking eyes) are separate models with their own matrices on top of the body's, avoiding a skeleton while keeping each part testable (`game/Pendulum`).

## Roadmap

| Milestone | Content | Status |
|---|---|---|
| 1 | Window, shaders, camera, sky, level generation | Done |
| 2 | Player controller, collision, fixed timestep, physics tests | Done |
| 2.5 | Moving platforms and bounce pads | Done |
| 3 | Crystals, exit portal and winning a level | Done |
| 4 | Shadow mapping, procedural terrain and textures, Assimp models | Done |
| 5 | Instancing, frustum culling, HUD, irrKlang audio, polish | Done |

## Changes from the proposal

The game delivers everything the proposal promised. Some details changed during development once I learned more about OpenGL and saw what played better. Each change and the reason for it:

| Proposal said | What was built | Why |
|---|---|---|
| Tab pauses the game | Tab frees the mouse cursor; Esc returns to the title screen | A game window that captures the mouse needs a way to release it. Esc already leaves the level, so a separate pause screen added little. |
| Debug keys: culling toggle on F2 | F1 wireframe, F2 free camera, F3 shadows, F4 landing marker, F5 culling | The free camera was added for debugging and testing culling. It took F2, and the debug keys were put in a logical order. |
| HUD shapes drawn in a shader | Hand-drawn 5×7 pixel font, all drawn in one batched call | The HUD needed real text (crystals, timer, falls) and menu screens. A bitmap font in code needs no extra library or image files. |
| A `Game` class runs the loop | `App` runs the loop and the screens | It also manages the title, instructions and game screens, so `App` is a more accurate name. |
| 23 unit tests, about 6,700 checks | 55 tests, about 91,600 checks | Tests were added with every milestone and update: culling, noise, textures, moving platforms, crystal reachability, lives, the new platform types and side paths, the high-score table, the lighthouse, the lantern's swing, decorations, the plank platforms, random seeds and bounce pads. |
| Procedural terrain (a landscape below the level) | A procedural **sea of clouds** from the same Perlin-noise height field | Playtesters pointed out that a visible ground didn't fit a game called *Skyward* Ruins. The noise and mesh code is unchanged; the mesh is squeezed into cloud-sized billows and shaded as cloud, and the water was removed. |
| Falls send you back to a checkpoint, with no limit | 3 lives, game over, and a score of levels cleared | Playtesters found the game endless with no sense of score. The falls counter is still shown on the level-complete screen. |
| Moving platforms and bounce pads | Plus crumbling platforms, lifts, cloud platforms and ice, one new type per level | Playtesters had seen every platform type by the end of level 1. Introducing one type per level gives a sense of progression. |
| The name **Skyward Ruins** | **Little Lantern** | The game grew from a tech demo about ruins in the sky into a cosy game about a small lantern-bearer keeping lighthouses lit. Once the character was redesigned to be friendly, the old name described neither the world nor the hero. The executable keeps its original name (`SkywardRuins.exe`), so the build steps and the CI workflow are unchanged. |
| Collect crystals, enter an exit portal, in daylight | **The Lightkeeper story**: gather light particles and carry them to a lighthouse that is slowly burning out, at night; relighting it turns the sky golden | After playtesting, the game still felt like a tech demo with no identity. The story gives every system a reason to exist, and makes lighting (the lecture topic) the heart of the game's look. The rules are the same underneath (`Level` still tracks "crystals" and an open/closed goal), so all the existing tests still apply. |
| Roadmap of 5 milestones in a set order | 6 milestone pushes (milestone 2.5 added), finished before the planned dates, then smaller pushes for each playtest fix and update | Milestone 3 was split in two to keep each push small and testable, and later work was pushed one feature at a time so each change could be checked on its own. |

**Added beyond the proposal:**
- **Title, instructions and level-complete screens**, so a new player knows the goal and controls before starting (this also helps playtesting).
- **Free fly camera (F2)**, to check level generation and culling from any angle.
- **Locked-portal warning**: the portal is grey until every crystal is collected, and a message appears if you reach it too early.
- **Squash and stretch** on jumping and landing, to make movement feel better.
- **R fully restarts the level** (timer, falls and crystals), as the proposal describes. N and B switch to the next or previous seed.
- *(After playtest round 1)* **bonus side paths with extra-life hearts**, the **camera turning to face forward** after a restart or fall, and the **texture fix** for moving platforms. See [the round 1 results](docs/playtesting/round-1-results.md).
- *(Later updates)* the **Lightkeeper story** and night setting, the **hooded wanderer** with a swinging lantern, the **cosy pass** (rename, decorations, softer UI), **platforms built from real, instanced planks**, **detailed clothes** on the character (after trying three alternative designs), **truly random levels** every time you play, **macOS support** (an OpenGL 4.1 path), and *(after playtest round 2)* **original music, new sound effects and trampoline bounce pads**.

## Known limitations and future work

This is my first OpenGL project, and most of these limitations come from learning how OpenGL works while building it. Each one notes what I learned and what I would do differently next time.

| Limitation | What it taught me about OpenGL | Next time |
|---|---|---|
| **Shadows only cover the area around the player**, and the cloud sea far below receives none. | A shadow map is a depth texture rendered from the light, and its fixed number of texels is spread over whatever area it covers. Covering the whole world would make each texel huge and the shadows blocky. | **Cascaded shadow maps**: several shadow maps at different distances. |
| **At most 8 point lights**, in a fixed uniform array. Since the Lightkeeper update the game is set at night, so these lights are what you see by, and they are chosen by importance (the player's light, the lighthouse, then the nearest particles). | Uniform arrays need a size fixed when the shader is compiled, and every fragment loops over every light. | A **uniform buffer or SSBO**, with lights culled per screen tile (forward+ or deferred shading). |
| **Normals are corrected with `inverse()` in the vertex shader**, for every vertex. | I learned why the normal matrix is needed (non-uniform scaling bends normals) only after getting the lighting wrong. Doing it per vertex was the simplest correct fix. | Compute the normal matrix **once per object on the CPU** and pass it in with the instance data. |
| **Textures are generated in code**; no images are loaded. | How textures, samplers, mipmaps and wrapping work, and how triplanar mapping avoids needing UV coordinates. | Load image files (e.g. with stb_image, if approved) and add **normal maps**. |
| **Models are flat-coloured (no textures), and the character has no skeleton.** Its moving parts (the swinging lantern, the scarf tails and the blinking eyes) are separate models, each moved with its own matrix on top of the body's. | How Assimp turns a file into vertex and index buffers, how a VAO describes the vertex layout to the GPU, and how a hierarchy of matrices can animate rigid parts without bones. | **Skeletal animation** (bone weights in the vertex data and bone matrices in the shader), so the cloak and legs could move as well. |
| **Collision uses only axis-aligned boxes.** | Keeping game logic separate from OpenGL made physics easy to unit-test, but boxes can't rotate or slope. | Oriented boxes or capsules, or the optional PhysX library. |
| **No rendering after effects** (bloom, anti-aliasing). Tone mapping and fog are done inside the lit shader. | The shadow map taught me off-screen **framebuffers**, but the main scene still goes straight to the screen. Effects like bloom need the whole scene in a framebuffer first. | Render to an HDR framebuffer, then apply bloom, tone mapping and FXAA as separate passes. |
| **On macOS it runs on OpenGL 4.1, with Apple's audio instead of irrKlang.** At first the game didn't run on a Mac at all. | The project used three OpenGL 4.5 features (`glDrawElementsInstancedBaseInstance`, GLSL 4.50 and `KHR_debug`), but Apple stopped at OpenGL 4.1. Adding a 4.1 path showed how little of 4.5 the game really needed, and how `baseInstance` can be replaced by offsetting the attribute pointers. See [Building on macOS](#building-on-macos-vs-code). | Check the minimum OpenGL version a feature needs before using it, and learn Vulkan (through MoltenVK) or Metal for real Mac support. |
| **Sound is 2D**, with no position in the world, and the music is a single loop. | Audio was kept behind an `IAudio` interface, so the game still runs without irrKlang. | irrKlang's 3D sounds, using the camera as the listener. |
| **The high-score table is one local file**, and initials are typed with the keyboard only. | Saving it as plain text was simple and easy to test, but anyone can edit it, and a gamepad player can't enter a name. | Letter-by-letter entry with the gamepad, and keeping best times per seed as well as levels cleared. |
| **The cloud sea is a fixed height field**, not real volumetric cloud. | Re-using the terrain mesh showed how much the look depends on the shader rather than the geometry. Volumetric clouds would need ray marching through 3D noise, every pixel. | Ray-marched clouds in a full-screen pass, or layered transparent cloud sheets with depth fading. |
| **Glows are drawn additively on top of a finished image**, so on bright surfaces they can clip to white. | Additive blending can't be undone: once a pixel reaches 1.0 it stays white. I hit this with halos in front of the white lighthouse wall. | Render to an HDR framebuffer and add bloom before tone mapping, so bright areas roll off smoothly. |

## Libraries

| Library | Purpose |
|---|---|
| GLFW 3.3+ | Window, context, input |
| GLAD (GL 4.5 core) | OpenGL function loading (`external/glad`) |
| GLM 1.0.1 | Vector and matrix maths (header-only, bundled in `external/glm`, MIT licence) |
| Assimp 5.4 | Loading the OBJ/MTL models |
| irrKlang 1.6 | Sound effects and ambience (optional at build time) |

## Assets and credits

All models, sounds and music are original, generated by `tools/gen_assets.py` and `tools/gen_audio.py` (run `python tools/gen_assets.py`; it needs only Python's standard library, plus ffmpeg if you want the music compressed to OGG). The music, "Lantern Waltz", is my own composition, synthesised note by note. The game uses the scavenger (with its lantern, eyes and scarf tails), lighthouse, lighthouse lamp, light orb, beam, cloud puff, lamp post, bunting and bounce-pad models; the crystal, portal and heart models are still generated but no longer used. Textures are generated in code at start-up, and the font is hand-drawn in `util/PixelFont.cpp`. No third-party art or audio is used.

## AI use

I used **OpenCode (open source)** as an AI assistant on part of this project, which the brief permits. I wrote 13 of the 23 entries in the AI development log myself without AI help; OpenCode produced one entry from my instructions (documentation and CI) and helped me with nine others (code, shaders, tests, documentation and diagnosing build problems).

How I used it, and how I kept control of the work:
- **Planning:** I chose the concept, the toolchain and the order of work, and pushed in small milestones I could check.
- **Verification:** every milestone was built and run, passed its unit tests and was checked for OpenGL errors before being committed.
- **Understanding:** I commented the code throughout to explain what each part does, and I can explain and modify every part of it.
- **Decisions:** where the game differed from the proposal, I decided what to change and what to justify (see [Changes from the proposal](#changes-from-the-proposal)).

Each entry in the log is marked **M** (my own work), **O** (produced by OpenCode from my instructions) or **B** (me and OpenCode together), so my own contribution is clear. The full record, with what was asked, what was produced, how it was checked and what I changed and learned at each step, is in the **[AI development log](docs/AI-log.md)**.
