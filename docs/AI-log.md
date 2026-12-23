# AI development log: Little Lantern (formerly Skyward Ruins)

The brief permits and encourages AI use, provided I can explain and justify everything I submit. This log records every use: what I asked for, what the AI produced, how it was checked, and what I changed, decided and learned.

| | |
|---|---|
| **Tool** | Claude (Anthropic), through claude.ai |
| **Period** | 12 November 2026 – January 2027 |
| **Used for** | Generating code, shaders, tests and build setup milestone by milestone; drafting the proposal and documentation; diagnosing build problems; summarising lecture slides into revision notes |
| **Not used for** | *(e.g. the report's reflection, playtest feedback — fill in)* |

## Summary

| Date | Commit | Work | My part |
|---|---|---|---|
| 12 Nov | — | Concept, prototype and proposal draft | Chose the concept and toolchain; decided to build up the project milestone by milestone |
| 20 Nov | `7751fa5` | Milestone 1: window, shaders, fly camera, sky, level generation | Added explanatory comments throughout the code |
| 24 Nov | `b2c2398` | Milestone 2: player, collision, physics, third-person camera | |
| 27 Nov | `0e645eb` | Milestone 2.5: moving platforms, bounce pads | Split milestone 3 into two smaller pushes |
| 30 Nov | `e8d348f` | Milestone 3: crystals, portal, winning, title and instructions screens | Found the build failure on a university PC; asked for the menu screens |
| 3 Dec | `a880903` | Milestone 4: shadows, terrain, textures, Assimp models | |
| 6 Dec | `b696fe6` | Milestone 5: instancing, culling, HUD, sound, polish | Cross-checked against the proposal; chose which changes to fix and which to justify |
| 6 Dec | `51704d9` | Playtesting preparation | Planned round 1 |
| 6 Dec | `628c97d` | Documentation and CI | Chose which of the suggested additions to make; asked for the limitations to be framed around learning OpenGL |
| 7 Dec | `a22ada7` | Round 1 playtesting results | Ran playtest round 1 and wrote up the team's feedback |
| 9 Dec | `c78d865` | Playtest 1 fixes + high-score table | Turned the feedback into the 6 requests; asked for 3-initial high scores that stay saved |
| 9 Dec | `c57b67e`, `e47439f` | Fixes: orbit camera, high-score saving | Found and reported both problems while testing |
| 10 Dec | `8f69484` | HUD fixes: panel fits its text, lives above 5 | Spotted both problems in my own playing |
| 11 Dec | `cf19230` | Lightkeeper update: story, night sky, light particles, lighthouse | Came up with the story (lighthouses, the last scavenger, light particles) |
| 12 Dec | `88f849c` | Milestone 1.5: the scavenger | Chose the hooded wanderer; asked for a more light-hearted look when the first version looked like a villain |
| 12 Dec | `71544eb` | Cosy pass: Little Lantern | Chose the new name and which 4 of the suggested cosy changes to make |
| 14 Dec | `7180fa5` | Plank platforms as real geometry (entries 14 and 15 together) | Asked for real plank models, then dropped the brick base after watching the demo video |
| 14 Dec | `5f8cdd1`, `1f51d3d` | Comments in `UiRenderer` | Wrote these myself |
| 17 Dec | `62fd3bf` | Character detail pass | Asked for less-round redesigns, judged the original stronger, chose detailed clothes instead |
| 17 Dec | `2c45a44` | Random levels every playthrough | Noticed that the levels always came in the same order |
| 17 Dec | `8a7e320` | Documentation brought up to date | Asked for the documentation to be updated |
| 23 Dec | `2bf0397` | macOS support (OpenGL 4.1 path) | Needed to build and test on my Mac over the break, without the university PCs |
| 23 Dec | *(previous commit)* | Playtest 2 fixes: music, sound effects, trampoline bounce pads | Ran playtest round 2 and reported the findings; chose irrKlang only at first, and an original tune |
| 23 Dec | *(this commit)* | Mac sound for testing (AVFoundation) | Wanted to hear the music in the game on my Mac; checked that Windows would still use irrKlang |

*Add later work (playtest round 2, report, video) as new entries below.*

---

## Entries

Each entry has the same fields. The **"I changed / decided"** and **"I learned"** parts are mine to fill in; they're the evidence that I understand the work.

### 0. Concept, prototype and proposal (12 Nov)

- **I asked for:** an interactive OpenGL 4 project in C++ meeting the CW2 brief.
- **The AI asked me** about the proposal status, the concept, the toolchain and the rubric. **I chose:** a 3D platformer, with Visual Studio 2022 + GLFW + GLAD.
- **The AI produced:** a complete prototype and a proposal draft (concept, original features, libraries for approval, architecture, roadmap).
- **Checked by:** the AI built it on Linux, ran 23 unit tests and inspected rendered screenshots.
- **I changed / decided:**
  - Not to push the full prototype at once, but to rebuild it in milestones and commit each one.
  - *(proposal edits, approval outcome — fill in)*
- **I learned:**

### 1. Milestone 1 (20 Nov, `7751fa5`)

- **I asked for:** a smaller first version, just level generation and the sky, that runs in Visual Studio 2022.
- **The AI produced:** the window and input (`core/`), shader loading, `Mesh`, `Renderer`, the procedural sky, `LevelGenerator` with `JumpPhysics`, `FlyCamera`, and 10 unit tests.
- **Checked by:** AI: build with no warnings, 10 tests passing, screenshots, a Debug build with no OpenGL errors. Me: ☐ built and ran it in VS 2022.
- **I changed / decided:**
  - Added explanatory comments ("This part of the code is for…") throughout the code before pushing.
  - *(any other changes)*
- **I learned:**

### 2. Milestone 2 (24 Nov, `b2c2398`)

- **I asked for:** the next milestone, built on my GitHub version without removing my changes.
- **The AI produced:** `Player` (acceleration, variable jump height, coyote time, jump buffering), collision with anti-tunnelling (`Physics`), the fixed 120 Hz timestep with interpolation, `OrbitCamera`, checkpoints, and 9 new tests (19 in total).
- **Checked by:** AI: 19 tests, screenshots, Debug GL check. Me: ☐ built and ran it in VS 2022.
- **I changed / decided:**
- **I learned:**

### 2.5. Milestone 2.5 (27 Nov, `0e645eb`)

- **I asked for:** milestone 3 split in two, with half now and half another day.
- **The AI produced:** `Level` (moving platforms that carry the player), bounce pads, and 4 new tests (23 in total), including a 5-second ride on a generated moving platform.
- **Checked by:** AI: 23 tests, Debug GL check. Me: ☐ built and ran it in VS 2022.
- **I changed / decided:**
- **I learned:**

### 3. Milestone 3 (30 Nov, `e8d348f`)

- **I asked for:** milestone 3, then a title screen leading to instructions and then the game. I also reported a CMake error on a university PC ("could not find git").
- **The AI produced:**
  - crystals, the exit portal, the win state and emissive glow
  - a build fix: GLFW downloaded as a zip, GLM bundled in `external/glm`
  - the title and instructions screens, with a hand-drawn pixel font and batched 2D drawing
  - 5 new tests (28 in total)
- **Checked by:** AI: 28 tests, real key presses sent to the running game to check the menu flow, Debug GL check. Me: ☐ built and ran it in VS 2022 on the university PC.
- **I changed / decided:**
  - Asked for the menu screens, which were not in the proposal.
  - *(any other changes)*
- **I learned:**

### 4. Milestone 4 (3 Dec, `a880903`)

- **I asked for:** milestone 4.
- **The AI produced:**
  - shadow mapping (`ShadowMap`, shadow pass, PCF, texel snapping) and the landing marker
  - Perlin noise, procedural terrain and water
  - procedural textures with triplanar mapping
  - Assimp loading (`Model`), with OBJ/MTL models made by `tools/gen_assets.py`
  - point lights, F3 and F4 toggles, and 5 new tests (33 in total)
- **Checked by:** AI: 33 tests, a shadows on/off screenshot comparison, a build with Git hidden and Assimp downloaded as a zip, Debug GL check. Me: ☐ built and ran it in VS 2022.
- **I changed / decided:**
- **I learned:**

### 5. Milestone 5 (6 Dec, `b696fe6`)

- **I asked for:** the last milestone. Then I asked for a check against everything needed for a high mark, and a cross-check against my proposal.
- **The AI produced:**
  - instanced rendering, frustum culling and the HUD
  - irrKlang audio behind `IAudio`, with a silent fallback, and synthesised sound effects
  - squash and stretch, and a grey locked portal
  - 2 new tests (35 in total)
  - after the cross-check: R changed to fully restart the level, as the proposal says
- **Checked by:**
  - AI: 35 tests, HUD, win and locked-portal screenshots, culling counts (1/22 platforms drawn when facing away), and the irrKlang code compiled against the SDK's signatures. It could not test with the real irrKlang SDK.
  - Me: ☐ built and ran it in VS 2022, ☐ tested sound with the irrKlang SDK.
- **I changed / decided:**
  - Fix the R key to match the proposal.
  - Keep the other differences and justify them in the README and report ("Changes from the proposal").
- **I learned:**

### 6. Playtesting preparation (6 Dec, `51704d9`)

- **I asked for:** what to add to the repository for playtesting, then a folder to commit.
- **The AI produced:** a playtest plan, a feedback form (13 ratings and 5 open questions), a results template, and the README's Playtesting section.
- **I changed / decided:** run round 1 in the week of 7 December. *(changes to the questions)*
- **I learned:**

### 7. Documentation and CI (6 Dec)

- **I asked for:** additions to the repository that could raise the mark. I chose 6 of the suggestions, and asked for the limitations to be framed around this being my first OpenGL project.
- **The AI produced:**
  - this log's structure and its factual entries
  - the README sections on changes from the proposal, architecture (UML), performance, and limitations and future work
  - a GitHub Actions workflow that builds on Windows and Linux and runs the tests
- **I changed / decided:**
- **I learned:**

### 8. Playtest 1 fixes (7 Dec)

- **I asked for** six changes from the round 1 feedback:
  1. the camera should face the same way as the player after a restart
  2. 3 lives, with levels cleared as the score
  3. new block types introduced as the score rises
  4. the texture on moving blocks shouldn't slide
  5. an occasional second path leading to an extra life
  6. a setting in the clouds, since the ground clashed with the name
- **The AI produced:**
  - `RunState` (lives, score, best) and a game-over screen
  - `App::faceForward`
  - four new platform types, one per level: crumbling, lift, cloud and ice
  - bonus side paths with a heart model and pick-up
  - a per-instance texture origin, fixing the sliding texture
  - the cloud sea, made from the existing Perlin terrain
  - new HUD elements, banners and sounds
  - 8 new tests (43 in total), with 3 existing tests updated for side paths
  - the round 1 results write-up
- **Checked by:**
  - AI: 43 tests passing; screenshots of every screen and every new platform type; a Debug build with no OpenGL errors; a check that all 122 of my comments were kept.
  - A new test found a real bug: clouds stopped being solid while they still looked full-size. The timing was fixed.
  - Me: ☐ built and played it in VS 2022, ☐ reached level 5, ☐ checked sound.
- **Decisions to note:**
  - R keeps your lives, so it can't be used to win them back.
  - N and B still change the seed but not the level (practice and testing).
  - The name stays: the ruins now float above clouds.
  - One of my comments was reworded because it was no longer true (`back() = goal`); its "This part of the code is for the…" wording was kept.
- **I changed / decided:**
- **I learned:**

### 9. High-score table (7 Dec)

- **I asked for:** at game over, the player types three characters for their high score, and it stays.
- **The AI produced:**
  - `HighScoreTable`: the top 10, kept in order, saved to and loaded from `highscores.txt`
  - initials entry on the game-over screen, where all keys go to the initials while typing
  - the table on the game-over screen and the top score on the title screen
  - a `--highscores FILE` option
  - 2 new tests (45 in total)
- **Checked by:**
  - AI: 45 tests passing; real key presses sent to the running game (typing, Backspace, Enter, then checking the saved file); a score landing 7th in a fuller table; the title screen; a Debug build with no OpenGL errors.
  - Me: ☐ tried it in VS 2022, ☐ closed and reopened the game to check the score stayed.
- **I changed / decided:**
- **I learned:**

### 10. HUD fixes from my own playing (10 Dec)

- **I noticed:** the top-right panel was too small for the "LEVEL … SCORE …" line, and the HUD had no way to show more than 5 lives.
- **The AI changed:**
  - The panel now measures its text with the pixel font and sizes itself to fit.
  - The life cap went from 5 to 9. Above 5 lives the HUD shows a heart and a count (e.g. "♥ X7").
  - The lives test now fills up to the cap instead of assuming 5.
- **Checked by:** AI: 45 tests passing; screenshots with 3, 5, 7 and 9 lives up to level 124 and score 123. Me: ☐ checked in VS 2022.
- **I changed / decided:**
- **I learned:**

### 11. Lightkeeper update: identity and narrative (10 Dec)

- **My idea:** the game felt like a tech demo. I came up with the premise:
  - the world below the clouds is a wasteland, so people live in the sky
  - above the clouds it is always dark, so the lighthouses must be kept lit
  - the player is the last scavenger, collecting light particles and bringing them to the lighthouse at the end
- **The AI suggested** ways to turn that into mechanics and visuals. I chose to cut the plan to two milestones and asked for the first.
- **The AI produced:**
  - a night palette with stars and a moon, blending to a warm relit palette when a lighthouse ignites (`RenderScene::worldLight`)
  - light particles in place of crystals, and the scavenger's carried light, which grows with each particle
  - lighthouse, lamp, orb and beam models in `gen_assets.py`
  - an additive glow pass for halos and the sweeping beams
  - the `Lighthouse` class (fuel, going out, ignition), the fuel meter and the ignition sequence
  - the story card, a story line per relit lighthouse, and the new title subtitle
  - 3 new tests (48 in total)
- **Checked by:**
  - AI: 48 tests passing; screenshots of every screen and every lighthouse state; a Debug build with no OpenGL errors, including during the ignition and beams; a test run with tiny fuel, so the lighthouse ran out and cost lives through to game over.
  - Two problems were found and fixed during the checks: the night was not dark enough, and halos and the carried light clipped to white against the white tower.
  - Me: ☐ played it in VS 2022.
- **I changed / decided:**
- **I learned:**

### 12. Milestone 1.5: the scavenger (12 Dec)

- **I asked for:** the player redesigned, because a robot no longer fitted the story. From three directions the AI offered (hooded wanderer, sky scavenger, lamp spirit), **I chose the hooded wanderer**.
- **The AI produced:**
  - a new `make_player` in `gen_assets.py`: cloak, hood with a drooping point, shadowed face with glowing eyes, scarf, boots, and a staff with a hanging lantern
  - a separate scarf-tail model, swung by run and fall speed in `App::buildScene`
  - the carried light moved from above the head into the lantern
  - new `cone` and offset `frustum` helpers in the generator
- **Checked by:**
  - AI: 48 tests passing; close-up screenshots from the front, side and behind while running, plus in-game shots; a Debug build with no OpenGL errors.
  - Fixed after the first look: the hood's point stood straight up like a wizard's hat, so it was rebuilt as a cone leaning backwards.
  - Me: ☐ played it in VS 2022.
- **Then I asked for:** the character to be more polished (I liked the shape-based look).
- **The AI produced:**
  - smooth-surface helpers (`surface`, `lathe`, `tube`, `ellipsoid`, `torus`) with per-vertex normals
  - a rebuilt character: a folded cloak, a shoulder cape, a belt and buckle, a hood rim, a scarf with a knot, tapered tails with a stripe and fringe, a round staff, and a separate lantern model
  - movement: the lantern swinging (`game/Pendulum`, with a test), the body leaning and bobbing
- **Checked by:** AI: 49 tests passing; close-ups from the front, side and back, and while running; a Debug build with no OpenGL errors. The hood's point was shortened after the side view looked like a horn.
- **Then I noticed:** the character looked antagonistic (a dark hood with a shadowed face and glowing eyes), and asked for a more light-hearted feel.
- **The AI changed:**
  - a visible round face with big shiny eyes, rosy cheeks and a small smile
  - the eyes as a separate model, so they can blink every few seconds
  - a warm teal cloak with a cream cape and hood rim, and a bigger, rounder hood with a pom-pom
- **Checked by:** AI: close-ups of the face and from three-quarters. The face first intersected the inside of the hood, leaving a band across the forehead; it was rebuilt as a flatter disc that sits in front of the hood.
- **I changed / decided:**
- **I learned:**

### 13. Cosy pass: Little Lantern (12 Dec)

- **I decided:** the name Skyward Ruins no longer fitted after the character redesign. From the AI's list of name ideas I chose **Little Lantern**, and I rename the repository myself.
- **I asked for:** ideas to make the game cosier while keeping its fundamentals. From seven suggestions I chose four:
  1. a gentler story and wording
  2. homely platforms
  3. kinder falls with lantern lives
  4. a softer UI
- **The AI produced:**
  - a rewritten intro, relit lines and on-screen text
  - wooden plank tops with moss and flowers, and crate, cloud and frost looks (`lit.frag`)
  - cloud puff, lamp post and bunting models
  - `game/Decor`, which places the decorations, with a test
  - a cloud puff and pop when you tumble, lantern life icons (a new glyph) and a spare-lantern pick-up
  - rounded UI panels via a signed distance function in `ui.frag`, and the candle fuel meter
  - the README rewrite
- **Checked by:**
  - AI: 50 tests passing; screenshots of every screen and platform type, a tumble, the spare lantern, game over and the high scores; a Debug build with no OpenGL errors.
  - Fixed during the checks: dark spots on top of the clouds (normals at the poles of rounded shapes), and the instructions key crowding the prompt.
  - Me: ☐ played it in VS 2022.
- **I changed / decided:**
- **I learned:**

### 14. Planks and bricks as real geometry (12 Dec)

- **I asked for:** the wood planks and bricks redone, ideally as full models of planks, instead of being painted onto the platforms in the shader.
- **The AI produced:**
  - `primitives::chamferedBox`, a box with bevelled edges and corners
  - `game/PlatformKit`, which lays out each platform's deck planks (uneven lengths, gaps) and staggered brick courses that turn the corners, with tests
  - a renderer change so the instance buffer holds three groups (platform cores, planks, bricks), each drawn instanced in one call per pass, with frustum culling per piece
  - `App::addPlatformPieces`, plus plank, brick, mortar and frosty-plank surfaces in `lit.frag` (grain along each plank, nail heads, moss at some plank ends)
  - the piece counts added to the window title and smoke test, new screenshots and README sections
- **Checked by:**
  - AI: 52 tests passing; a Debug build with no OpenGL errors on levels 1, 2, 4 and 5; screenshots at night and relit, close up on the bricks, and next to ice, moving, crate and cloud platforms.
  - Fixed during the checks: a test caught that if every plank happened to sink slightly, the deck sat below where the player stands, so only every third plank may sit low now.
  - Me: ☐ played it in VS 2022.
- **I changed / decided:**
- **I learned:**

### 15. Thicker planks, no brick base (13 Dec)

- **I asked for:** after watching the demo video, the brick base under the planks removed from all the platforms, and the planks made a bit thicker.
- **The AI produced:**
  - `PlatformKit` cut down to thick planks only (0.22 thick instead of 0.08)
  - `makeDecksThin`, run at the end of level generation, which makes each plank platform exactly one plank thick while keeping its top where it was (otherwise you would bump into an invisible block under each deck)
  - the brick group and dark core taken out of the renderer, `App` and `lit.frag`
  - updated tests, screenshots, README and this entry
- **Checked by:**
  - AI: 53 tests passing, including all the existing jump-reachability tests (the jumps only use platform tops, so they are unchanged); a Debug build with no OpenGL errors on levels 1, 3 and 5; screenshots of plain, frosty, painted and lighthouse platforms.
  - Me: ☐ played it in VS 2022.
- **I changed / decided:** the brick base wasn't needed; lighter plank rafts suit the clouds better.
- **I learned:**

### 16. Character concepts and detailed clothes (17 Dec)

- **I asked for:** redesigns of the player character to look less circular, shown as screenshots before anything was put in the game. After seeing them I chose to keep the original and asked for more detail on its clothes instead.
- **The AI produced:**
  - three angular concepts (pointed hood, lantern-shaped body, poncho) built from new flat-faced shape helpers, each rendered in the game next to the original (`docs/character-concepts.png`); they kept the original's attachment points so no game code had to change
  - for the chosen direction: `add_attire_details` in `tools/gen_assets.py` (embroidered hem band, stitched front seam with toggles, star brooch, cape stitching, a cross-stitched patch, a hood seam, a pouch and a glowing jar of light), with `on_lathe` placing every detail on the folded cloth, and `CLOAK_SHAPE` / `CAPE_SHAPE` shared with `make_player`
  - before-and-after screenshots (`docs/character-detail.png`), a new `docs/scavenger.png` and README section
- **Checked by:**
  - AI: only `player.obj` / `player.mtl` changed when all assets were regenerated, and the result matched the approved preview exactly; clean build with 0 warnings, 53 tests passing, Debug build with no OpenGL errors.
  - Fixed during previews: the hood seam was hidden under the hood's drooping point (moved lower), the patch was too dark at night (warmed up), and the jar needed a brighter glow.
  - Me: ☐ played it in VS 2022.
- **I changed / decided:** the original design was stronger than the three angular concepts, so I kept it and added detail to the clothes.
- **I learned:**

### 17. Truly random levels (17 Dec)

- **I asked for:** the levels to be random every time, because I always got the same first level, then the same second level, and so on.
- **Cause found by the AI:** with no `--seed`, every game started on seed 1 and each next level added 1.
- **The AI produced:** `nextLevelSeed` in `game/RunState` (random seed in 1..99999 that is never the current one, or current + 1 when `--seed` was given), a random first seed in `main.cpp`, `App::nextSeed` used for the next level and for a new run after game over, a unit test, and README notes. `--seed` and smoke tests keep counting up so they stay repeatable.
- **Checked by:**
  - AI: 54 tests passing; three normal launches started on three different seeds, and `--seed 7` still started on seed 7.
  - Me: ☐ played a few runs in VS 2022.
- **I changed / decided:**
- **I learned:**

### 18. Documentation brought up to date (17 Dec)

- **I asked for:** the documentation to be updated after the recent changes.
- **The AI produced:**
  - a review of the whole README against the current game, fixing what had gone out of date: the status line, the test count in "Changes from the proposal", the instancing description, the platform colour key, the HUD and title notes, the "models" limitation (the character now has animated parts but no skeleton), the draw-call figures (measured again), what playtest round 2 will check, and a list of the later updates under "Added beyond the proposal"
  - short *(now ...)* notes on milestone rows describing things that were later replaced, so the history stays but nothing reads as current when it isn't
  - nine screenshots retaken with the current build (title, story, instructions, light gathered, ignition, lighthouse relit, a tumble, high-score entry and the high-score table), matching the moments the old ones showed
  - this log's title and summary table brought up to date, with the real commit for each row
- **Checked by:**
  - AI: every new screenshot looked at; the draw-call figures re-measured with the smoke test; the commit list taken from the repository's history.
  - Me: ☐ read through the README on GitHub.
- **I changed / decided:**
- **I learned:**

### 19. Running on a Mac: the OpenGL 4.1 path (23 Dec)

- **I asked for:** a way to run Little Lantern on my Mac with VS Code, because I couldn't use the university PCs over the break, and I need to test the playtest round 2 changes.
- **The AI explained:** Macs only support OpenGL up to 4.1, and the game asked for 4.5. It checked the code and found only three newer features in use.
- **The AI produced:**
  - the window asks for 4.5 and falls back to 4.1 (straight to 4.1 on a Mac); `--gl41` forces the 4.1 path for testing on Windows
  - `Mesh::drawInstanced`: on 4.1, points the instance attributes at the right place in the buffer and uses `glDrawElementsInstanced`, in place of `glDrawElementsInstancedBaseInstance` (4.2)
  - the shader loader compiles the shaders as GLSL 4.10 on a 4.1 context (they use nothing newer)
  - OpenGL debug output only where it exists (4.3 or `KHR_debug`)
  - the title screen shows the OpenGL version in use; a macOS setting in `CMakeLists.txt`; README build steps for macOS and an updated limitation
- **Checked by:**
  - AI: on a real OpenGL 4.1 core context (Mesa capped at 4.1 / GLSL 4.10) every shader compiled and the Debug build reported no OpenGL errors on levels 1, 2, 4 and 5, the title screen and a lighthouse ignition; the pictures matched the 4.5 version (the differences were no bigger than between two 4.5 runs, from clock-based animation); a full build with Clang had no warnings; 54 tests passing on GCC and Clang; the 4.5 path on Windows/Linux is unchanged.
  - Not checked by the AI: a real Mac. Me: ☐ built and played it on my Mac.
- **I changed / decided:**
- **I learned:**

### 20. Playtest round 2 fixes: music, sound effects and bounce pads (23 Dec)

- **I asked for:** the two changes from playtest round 2: audio that fits the tone ("something cheerful and holiday vibes", with sound effects), and bounce pads that look clearly different from ordinary platforms.
- **The AI asked me** how to handle sound on my Mac (irrKlang's Mac library predates Apple-chip Macs, and irrKlang is no longer freely downloadable), what kind of music, and whether players had heard the existing effects. **I chose:** irrKlang only (the Mac build stays silent), an original cosy tune, and told it the playtest had been silent.
- **The AI produced:**
  - `tools/gen_audio.py`: a small synthesiser (bell tones, plucked strings, string pad, sleigh bells, a block-based Schroeder reverb) using only Python's standard library; an original 87-second waltz, "Lantern Waltz", looping seamlessly; and all 11 sound effects rebuilt to match
  - music and softer wind looping in the game (`IrrKlangAudio::startAmbience`), and `IAudio::hasSound`
  - CMake that finds the irrKlang SDK by itself in `external/`, `C:/libs/`, Downloads, Desktop or an environment variable, and a "NO SOUND IN THIS BUILD" notice on the title screen
  - a trampoline bounce pad model (candy-cane mat, coil springs, gold star and knobs) that squashes when bounced, `kBouncePadHalfExtents`, a test, and the instructions key in the new colour
  - the round 2 results document, README sections and this entry
- **Checked by:**
  - AI: the music's loudness, frequency balance and loop join measured (it can't listen); a rumble from the plucked bass found in the spectrogram and filtered out; the bounce pad model cut from 37,000 to 5,500 triangles after the first version came out too heavy; a 24-second clip recorded with the sound mixed in at the frames the game played each effect; 55 tests passing on GCC and Clang; Debug builds with no OpenGL errors on 4.5 and 4.1; CMake's irrKlang search tested with and without a stand-in SDK, and the irrKlang code compile-checked against a stand-in header (the real SDK wasn't available to it).
  - Me: ☐ listened to the music and effects; ☐ built with the irrKlang SDK on Windows and heard it in the game.
- **I changed / decided:**
- **I learned:**

### 21. Mac sound for testing (23 Dec)

- **I asked for:** sound on my Mac after all, so I could test the music and effects in the game over the break. I was worried I'd have to change the code back for the Windows submission.
- **The AI explained:** the Mac sound can sit alongside irrKlang, like the OpenGL 4.1 path: CMake builds it only on Apple, and Windows keeps using irrKlang, so nothing needs switching back.
- **The AI produced:**
  - `src/audio/MacAudio.mm` (Objective-C++): an `IAudio` backend using Apple's AVFoundation (`AVAudioPlayer`), with three voices per effect so quick repeats overlap, the music and wind looping at the same volumes as on Windows, and mute
  - `soundFileName` and `kAllSounds` in `Audio.h`, shared by both backends; CMake builds the Mac file and links AVFoundation only on Apple
  - `gen_audio.py` also writes `music.m4a` (macOS can't play OGG), and is now fully repeatable: the bell tones were seeded from the clock, so two runs gave slightly different files
- **Checked by:**
  - AI: the Mac file checked with Clang in ARC mode against stand-in Apple headers (it can't build for macOS); both audio branches compiled; Windows/Linux-style builds unchanged with GCC and Clang, 55 tests passing; two generator runs gave identical files.
  - Me: ☐ heard the music and effects in the game on my Mac.
- **I changed / decided:**
- **I learned:**

---

## Lecture notes (study aid, not submitted code)

The AI summarised the Week 6 (Intro to OpenGL), Week 8 (Camera and Movement) and Week 9 (PCG and Models) slides into revision notes. It also mapped each lecture topic to where it appears in this project.
