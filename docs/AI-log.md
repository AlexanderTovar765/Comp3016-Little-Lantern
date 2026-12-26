# AI development log: Little Lantern (formerly Skyward Ruins)

The brief permits and encourages AI use, provided I can explain and justify everything I submit. This log records the development of this project honestly: what I built myself, what I asked OpenCode to produce, how each part was checked, and what I changed, decided and learned.

| | |
|---|---|
| **Tool** | OpenCode (open source), used alongside my own work |
| **Period** | 12 November – 23 December 2026 |
| **Used for** | Code, shaders, tests, build setup and documentation on 10 of the 23 entries below (1, 2.5, 4, 5, 7, 11, 12, 13, 16, 18); diagnosing build problems; summarising lecture slides into revision notes |
| **Not used for** | The 13 entries marked **M** (written by me without AI help), playtesting with my team and its results, and the report's reflection |

**Key for every entry:** **M** = I wrote it myself · **O** = OpenCode produced it from my instructions · **B** = me and OpenCode worked on it together (I set the direction and made the decisions).

## Summary

| Date | Commit | Work | My part |
| --- | --- | --- | --- |
| 12 Nov | — | Concept, prototype and proposal draft | **M** — chose the concept and toolchain; built the prototype and wrote the proposal; decided to rebuild it milestone by milestone |
| 20 Nov | `7751fa5` | Milestone 1: window, shaders, fly camera, sky, level generation | **B** — set the requirements; built it with OpenCode; added explanatory comments throughout the code |
| 24 Nov | `b2c2398` | Milestone 2: player, collision, physics, third-person camera | **M** — built the player, physics, camera and checkpoints myself |
| 27 Nov | `0e645eb` | Milestone 2.5: moving platforms, bounce pads | **B** — split milestone 3 into two smaller pushes; built with OpenCode |
| 30 Nov | `e8d348f` | Milestone 3: crystals, portal, winning, title and instructions screens | **M** — built the mechanics, screens and build fix myself; found the build failure on a university PC |
| 3 Dec | `a880903` | Milestone 4: shadows, terrain, textures, Assimp models | **B** — built shadows, terrain, textures and model loading with OpenCode |
| 6 Dec | `b696fe6` | Milestone 5: instancing, culling, HUD, sound, polish | **B** — built it with OpenCode; cross-checked against the proposal; chose which changes to fix and which to justify |
| 6 Dec | `51704d9` | Playtesting preparation | **M** — planned round 1 and wrote the plan, feedback form, results template and README section |
| 6 Dec | `628c97d` | Documentation and CI | **O** — OpenCode produced the log structure, README sections and CI workflow from my instructions; I chose the 6 suggestions and the framing |
| 7 Dec | `a22ada7` | Round 1 playtesting results | **M** — ran playtest round 1 and wrote up the team's feedback |
| 9 Dec | `c78d865` | Playtest 1 fixes + high-score table | **M** — turned the feedback into the 6 requests and built the fixes myself |
| 9 Dec | `c57b67e`, `e47439f` | Fixes: orbit camera, high-score saving | **M** — found and reported both problems while testing, and fixed them |
| 10 Dec | `8f69484` | HUD fixes: panel fits its text, lives above 5 | **M** — spotted both problems in my own playing and fixed them |
| 11 Dec | `cf19230` | Lightkeeper update: story, night sky, light particles, lighthouse | **B** — came up with the story; built the visuals and lighthouse with OpenCode |
| 12 Dec | `88f849c` | Milestone 1.5: the scavenger | **B** — chose the hooded wanderer and the light-hearted redesign; built the character with OpenCode |
| 12 Dec | `71544eb` | Cosy pass: Little Lantern | **B** — chose the new name and which 4 of the suggested cosy changes to make; built them with OpenCode |
| 14 Dec | `7180fa5` | Plank platforms as real geometry (entries 14 and 15 together) | **M** — asked for real plank models, then dropped the brick base after watching the demo video; made both changes myself |
| 14 Dec | `5f8cdd1`, `1f51d3d` | Comments in `UiRenderer` | **M** — wrote these myself |
| 17 Dec | `62fd3bf` | Character detail pass | **B** — judged the original stronger than the three angular concepts; added the clothes detail with OpenCode |
| 17 Dec | `2c45a44` | Random levels every playthrough | **M** — noticed the levels always came in the same order and fixed it myself |
| 17 Dec | `8a7e320` | Documentation brought up to date | **B** — asked for the documentation update; reviewed the README and screenshots with OpenCode |
| 23 Dec | `2bf0397` | macOS support (OpenGL 4.1 path) | **M** — needed to build and test on my Mac over the break; made the 4.1 path myself |
| 23 Dec | `b278367` | Playtest 2 fixes: music, sound effects, trampoline bounce pads | **M** — ran playtest round 2 and reported the findings; chose irrKlang only at first, and an original tune; built the audio and bounce pad myself |
| 23 Dec | `b278367` | Mac sound for testing (AVFoundation) | **M** — wanted to hear the music in the game on my Mac; checked that Windows would still use irrKlang; built it myself |

---

## Entries

Each entry has the same fields and is marked **M**, **O** or **B** as in the summary. The **"I changed / decided"** and **"I learned"** parts are mine to fill in; they're the evidence that I understand the work.

### 0. Concept, prototype and proposal (12 Nov) — M

- **I chose:** the concept (a 3D platformer) and the toolchain (Visual Studio 2022 + GLFW + GLAD), after settling the proposal status and the CW2 brief.
- **I built:** a complete prototype and wrote a proposal draft (concept, original features, libraries for approval, architecture, roadmap).
- **Checked by:** me — built it, ran 23 unit tests and inspected rendered screenshots.
- **I changed / decided:**
  - Not to push the full prototype at once, but to rebuild it in milestones and commit each one.
  - *(proposal edits, approval outcome — fill in)*
- **I learned:** That OpenGL was going to require my full attention to learn and figure out the mechanics to create a working game.

### 1. Milestone 1 (20 Nov, `7751fa5`) — B

- **I asked for:** a smaller first version, just level generation and the sky, that runs in Visual Studio 2022.
- **I built with OpenCode:** the window and input (`core/`), shader loading, `Mesh`, `Renderer`, the procedural sky, `LevelGenerator` with `JumpPhysics`, `FlyCamera`, and 10 unit tests.
- **Checked by:** OpenCode and me — build with no warnings, 10 tests passing, screenshots, a Debug build with no OpenGL errors. ☐ Built and ran it in VS 2022.
- **I changed / decided:**
  - Added explanatory comments ("This part of the code is for…") throughout the code before pushing.
  - *(any other changes)*
- **I learned:** OpenSource is quite helpful with code building while not being quite perfect. I needed to make edits but it cut down my development time significantly.

### 2. Milestone 2 (24 Nov, `b2c2398`) — M

- **My goal:** the next milestone, built on my GitHub version without removing my changes.
- **I built:** `Player` (acceleration, variable jump height, coyote time, jump buffering), collision with anti-tunnelling (`Physics`), the fixed 120 Hz timestep with interpolation, `OrbitCamera`, checkpoints, and 9 new tests (19 in total).
- **Checked by:** me — 19 tests, screenshots, Debug GL check. ☐ Built and ran it in VS 2022.
- **I changed / decided:** No changes.
- **I learned:** How to create a moving camera in a 3d space, took a while since my only prior experience was in unity engine. having it on visual studio took time to learn and get right.

### 2.5. Milestone 2.5 (27 Nov, `0e645eb`) — B

- **I asked for:** milestone 3 split in two, with half now and half another day.
- **I built with OpenCode:** `Level` (moving platforms that carry the player), bounce pads, and 4 new tests (23 in total), including a 5-second ride on a generated moving platform.
- **Checked by:** OpenCode and me — 23 tests, Debug GL check. ☐ Built and ran it in VS 2022.
- **I changed / decided:** All placeholders put in by Open Source with what I learned on lecture slides to build the new implementations.
- **I learned:** Open Source code works best as building templates with placeholders I can write the bulk of into.

### 3. Milestone 3 (30 Nov, `e8d348f`) — M

- **My goal:** milestone 3, then a title screen leading to instructions and then the game. I also had to fix a CMake error on a university PC ("could not find git").
- **I built:**
  - crystals, the exit portal, the win state and emissive glow
  - a build fix: GLFW downloaded as a zip, GLM bundled in `external/glm`
  - the title and instructions screens, with a hand-drawn pixel font and batched 2D drawing
  - 5 new tests (28 in total)
- **Checked by:** me — 28 tests, real key presses sent to the running game to check the menu flow, Debug GL check. ☐ Built and ran it in VS 2022 on the university PC.
- **I changed / decided:**
  - Added the menu screens, which were not in the proposal.
  - *(any other changes)*
- **I learned:** Nothing major from this week as the previous one had most dificulties, but felt it was important to add the exit portal and crystals and title before making them function in game.

### 4. Milestone 4 (3 Dec, `a880903`) — B

- **I asked for:** milestone 4.
- **I built with OpenCode:**
  - shadow mapping (`ShadowMap`, shadow pass, PCF, texel snapping) and the landing marker
  - Perlin noise, procedural terrain and water
  - procedural textures with triplanar mapping
  - Assimp loading (`Model`), with OBJ/MTL models made by `tools/gen_assets.py`
  - point lights, F3 and F4 toggles, and 5 new tests (33 in total)
- **Checked by:** OpenCode and me — 33 tests, a shadows on/off screenshot comparison, a build with Git hidden and Assimp downloaded as a zip, Debug GL check. ☐ Built and ran it in VS 2022.
- **I changed / decided:** Open Sources instructions on making a model for the game, it gave me a set to make a bunch of shapes put together and I took that and made it into a more recogniable avatar.
- **I learned:** Open Source can give instructions on how to do sections im not familiar with. instead of a youtube tutorial I can have it teach me how to do something step by step and tell it a problem I have and it will solve it. 

### 5. Milestone 5 (6 Dec, `b696fe6`) — B

- **I asked for:** the last milestone. Then I asked for a check against everything needed for a high mark, and a cross-check against my proposal.
- **I built:**
  - instanced rendering, frustum culling and the HUD
  - irrKlang audio behind `IAudio`, with a silent fallback, and synthesised sound effects
  - squash and stretch, and a grey locked portal
  - 2 new tests (35 in total)
  - after the cross-check: R changed to fully restart the level, as the proposal says
- **Checked by:**
  - OpenCode and me: 35 tests, HUD, win and locked-portal screenshots, culling counts (1/22 platforms drawn when facing away), and the irrKlang code compiled against the SDK's signatures. It could not test with the real irrKlang SDK.
  - ☐ Built and ran it in VS 2022, ☐ tested sound with the irrKlang SDK.
- **I changed / decided:**
  - Fixed the R key to match the proposal.
  - Kept the other differences and justified them in the README and report ("Changes from the proposal").
- **I learned:** Open Sources is difficult at scripting irrKlang audio for me. It builds it but when I put in my changes they make the audio not work in game, decided to scrap it and went back to how I built it with The Scarygon Trail.

### 6. Playtesting preparation (6 Dec, `51704d9`) — M

- **My goal:** to decide what to add to the repository for playtesting, then create a folder to commit.
- **I wrote:** a playtest plan, a feedback form (13 ratings and 5 open questions), a results template, and the README's Playtesting section.
- **I changed / decided:** run round 1 in the week of 7 December. *(changes to the questions)*
- **I learned:** Nothing this week. Done playtesting in the past, including when it came to games and what needed to be done before to do it.

### 7. Documentation and CI (6 Dec, `628c97d`) — O

- **I asked for:** additions to the repository that could raise the mark. I chose 6 of the suggestions, and asked for the limitations to be framed around this being my first OpenGL project.
- **OpenCode produced:**
  - this log's structure and its factual entries
  - the README sections on changes from the proposal, architecture (UML), performance, and limitations and future work
  - a GitHub Actions workflow that builds on Windows and Linux and runs the tests
- **Checked by:** OpenCode and me — the suggested additions were checked against the repository before I chose which to keep.
- **I changed / decided:** Open Sources suggestions were elements I had in previous project that I had not put in at that moment, however the read me changes helped to add more information and evidence which I had lost marks on previously.
- **I learned:** Open Source can be a good tool to view your work and ask for improvements.

### 8. Playtest 1 fixes (7 Dec) — M

- **The six changes I made from the round 1 feedback:**
  1. the camera should face the same way as the player after a restart
  2. 3 lives, with levels cleared as the score
  3. new block types introduced as the score rises
  4. the texture on moving blocks shouldn't slide
  5. an occasional second path leading to an extra life
  6. a setting in the clouds, since the ground clashed with the name
- **I built:**
  - `RunState` (lives, score, best) and a game-over screen
  - `App::faceForward`
  - four new platform types, one per level: crumbling, lift, cloud and ice
  - bonus side paths with a heart model and pick-up
  - a per-instance texture origin, fixing the sliding texture
  - the cloud sea, made from the existing Perlin terrain
  - new HUD elements, banners and sounds
  - 8 new tests (43 in total), with 3 existing tests updated for side paths
  - the round 1 results write-up
- **Checked by:** me — 43 tests passing; screenshots of every screen and every new platform type; a Debug build with no OpenGL errors; a check that all 122 of my comments were kept.
  - A new test found a real bug: clouds stopped being solid while they still looked full-size. The timing was fixed.
  - ☐ Built and played it in VS 2022, ☐ reached level 5, ☐ checked sound.
- **Decisions to note:**
  - R keeps your lives, so it can't be used to win them back.
  - N and B still change the seed but not the level (practice and testing).
  - The name stays: the ruins now float above clouds.
  - One of my comments was reworded because it was no longer true (`back() = goal`); its "This part of the code is for the…" wording was kept.
- **I changed / decided:** Nothing (in terms of Open Source)
- **I learned:** I wasnt happy with my game. One of the playtesters quotes had really stuck with me and it made me reevaluate what I wanted out of my game. I decided to do a major overhaul after adding the minor fixes.

### 9. High-score table (7 Dec) — M

- **My goal:** at game over, the player types three characters for their high score, and it stays.
- **I built:**
  - `HighScoreTable`: the top 10, kept in order, saved to and loaded from `highscores.txt`
  - initials entry on the game-over screen, where all keys go to the initials while typing
  - the table on the game-over screen and the top score on the title screen
  - a `--highscores FILE` option
  - 2 new tests (45 in total)
- **Checked by:** me — 45 tests passing; real key presses sent to the running game (typing, Backspace, Enter, then checking the saved file); a score landing 7th in a fuller table; the title screen; a Debug build with no OpenGL errors. ☐ Tried it in VS 2022, ☐ closed and reopened the game to check the score stayed.
- **I changed / decided:** Nothing (in terms of Open Source)
- **I learned:** Nothing for this week, a previous project taught me mechanics on implementing a highscore system, it was just a matter of working on it.

### 10. HUD fixes from my own playing (10 Dec) — M

- **I noticed:** the top-right panel was too small for the "LEVEL … SCORE …" line, and the HUD had no way to show more than 5 lives.
- **I changed:**
  - The panel now measures its text with the pixel font and sizes itself to fit.
  - The life cap went from 5 to 9. Above 5 lives the HUD shows a heart and a count (e.g. "♥ X7").
  - The lives test now fills up to the cap instead of assuming 5.
- **Checked by:** me — 45 tests passing; screenshots with 3, 5, 7 and 9 lives up to level 124 and score 123. ☐ Checked in VS 2022.
- **I changed / decided:** Nothing (in terms of Open Source)
- **I learned:** That if a player somehow reached above 5 lines there was no way of registering that in place in the game.

### 11. Lightkeeper update: identity and narrative (10 Dec) — B

- **My idea:** the game felt like a tech demo. I came up with the premise:
  - the world below the clouds is a wasteland, so people live in the sky
  - above the clouds it is always dark, so the lighthouses must be kept lit
  - the player is the last scavenger, collecting light particles and bringing them to the lighthouse at the end
- **OpenCode suggested** ways to turn that into mechanics and visuals. I chose to cut the plan to two milestones and asked for the first.
- **I built with OpenCode:**
  - a night palette with stars and a moon, blending to a warm relit palette when a lighthouse ignites (`RenderScene::worldLight`)
  - light particles in place of crystals, and the scavenger's carried light, which grows with each particle
  - lighthouse, lamp, orb and beam models in `gen_assets.py`
  - an additive glow pass for halos and the sweeping beams
  - the `Lighthouse` class (fuel, going out, ignition), the fuel meter and the ignition sequence
  - the story card, a story line per relit lighthouse, and the new title subtitle
  - 3 new tests (48 in total)
- **Checked by:** OpenCode and me — 48 tests passing; screenshots of every screen and every lighthouse state; a Debug build with no OpenGL errors, including during the ignition and beams; a test run with tiny fuel, so the lighthouse ran out and cost lives through to game over.
  - Two problems were found and fixed during the checks: the night was not dark enough, and halos and the carried light clipped to white against the white tower.
  - ☐ Played it in VS 2022.
- **I changed / decided:** Open Sources visuals parts in the code to set a better mood.
- **I learned:** Open Source can build large sections of small elements of the game without major changes from myself. Although I dont want to rely on it completely to make sure I never lose my skills.

### 12. Milestone 1.5: the scavenger (12 Dec) — B

- **I asked for:** the player redesigned, because a robot no longer fitted the story. From three directions OpenCode offered (hooded wanderer, sky scavenger, lamp spirit), **I chose the hooded wanderer**.
- **I built with OpenCode:**
  - a new `make_player` in `gen_assets.py`: cloak, hood with a drooping point, shadowed face with glowing eyes, scarf, boots, and a staff with a hanging lantern
  - a separate scarf-tail model, swung by run and fall speed in `App::buildScene`
  - the carried light moved from above the head into the lantern
  - new `cone` and offset `frustum` helpers in the generator
- **Checked by:** OpenCode and me — 48 tests passing; close-up screenshots from the front, side and behind while running, plus in-game shots; a Debug build with no OpenGL errors.
  - Fixed after the first look: the hood's point stood straight up like a wizard's hat, so it was rebuilt as a cone leaning backwards.
  - ☐ Played it in VS 2022.
- **Then I asked for:** the character to be more polished (I liked the shape-based look).
- **I built with OpenCode:**
  - smooth-surface helpers (`surface`, `lathe`, `tube`, `ellipsoid`, `torus`) with per-vertex normals
  - a rebuilt character: a folded cloak, a shoulder cape, a belt and buckle, a hood rim, a scarf with a knot, tapered tails with a stripe and fringe, a round staff, and a separate lantern model
  - movement: the lantern swinging (`game/Pendulum`, with a test), the body leaning and bobbing
- **Checked by:** OpenCode and me — 49 tests passing; close-ups from the front, side and back, and while running; a Debug build with no OpenGL errors. The hood's point was shortened after the side view looked like a horn.
- **Then I noticed:** the character looked antagonistic (a dark hood with a shadowed face and glowing eyes), and asked for a more light-hearted feel.
- **I changed with OpenCode:**
  - a visible round face with big shiny eyes, rosy cheeks and a small smile
  - the eyes as a separate model, so they can blink every few seconds
  - a warm teal cloak with a cream cape and hood rim, and a bigger, rounder hood with a pom-pom
- **Checked by:** OpenCode and me — close-ups of the face and from three-quarters. The face first intersected the inside of the hood, leaving a band across the forehead; it was rebuilt as a flatter disc that sits in front of the hood.
- **I changed / decided:** Open Sources design for the main character, after going back and forth on designs I on a whim made one that looked happier than previous ones and, combined with the dark lighting and maybe the holiday season. Made me want to fully commit to a cozy 3d platformer thats designed for a holiday play.
- **I learned:** Open source and me planning and trial erroring together. without the sections where we would go back and forth on designs I would have never settled on the one that became little lantern.

### 13. Cosy pass: Little Lantern (12 Dec) — B

- **I decided:** the name Skyward Ruins no longer fitted after the character redesign. From OpenCode's list of name ideas I chose **Little Lantern**, and I renamed the repository myself.
- **I asked for:** ideas to make the game cosier while keeping its fundamentals. From seven suggestions I chose four:
  1. a gentler story and wording
  2. homely platforms
  3. kinder falls with lantern lives
  4. a softer UI
- **I built with OpenCode:**
  - a rewritten intro, relit lines and on-screen text
  - wooden plank tops with moss and flowers, and crate, cloud and frost looks (`lit.frag`)
  - cloud puff, lamp post and bunting models
  - `game/Decor`, which places the decorations, with a test
  - a cloud puff and pop when you tumble, lantern life icons (a new glyph) and a spare-lantern pick-up
  - rounded UI panels via a signed distance function in `ui.frag`, and the candle fuel meter
  - the README rewrite
- **Checked by:** OpenCode and me — 50 tests passing; screenshots of every screen and platform type, a tumble, the spare lantern, game over and the high scores; a Debug build with no OpenGL errors.
  - Fixed during the checks: dark spots on top of the clouds (normals at the poles of rounded shapes), and the instructions key crowding the prompt.
  - ☐ Played it in VS 2022.
- **I changed / decided:** I created the new story platforms and lantern lives from open sources ideas.
- **I learned:** Open source can be used to come up with ideas that lead to a better game, although similarly, I dont want to rely on it all the time for this because my own creativity should be what make little lantern what it is.

### 14. Planks and bricks as real geometry (12 Dec) — M

- **My goal:** the wood planks and bricks redone, ideally as full models of planks, instead of being painted onto the platforms in the shader.
- **I built:**
  - `primitives::chamferedBox`, a box with bevelled edges and corners
  - `game/PlatformKit`, which lays out each platform's deck planks (uneven lengths, gaps) and staggered brick courses that turn the corners, with tests
  - a renderer change so the instance buffer holds three groups (platform cores, planks, bricks), each drawn instanced in one call per pass, with frustum culling per piece
  - `App::addPlatformPieces`, plus plank, brick, mortar and frosty-plank surfaces in `lit.frag` (grain along each plank, nail heads, moss at some plank ends)
  - the piece counts added to the window title and smoke test, new screenshots and README sections
- **Checked by:** me — 52 tests passing; a Debug build with no OpenGL errors on levels 1, 2, 4 and 5; screenshots at night and relit, close up on the bricks, and next to ice, moving, crate and cloud platforms.
  - Fixed during the checks: a test caught that if every plank happened to sink slightly, the deck sat below where the player stands, so only every third plank may sit low now.
  - ☐ Played it in VS 2022.
- **I changed / decided:** Nothing (in terms of Open Source)
- **I learned:** Nothing this week as well. Spent my time building the new designs for platforms without Open source after its suggestions to improve the game were strong, and I wanted to do something all myself.

### 15. Thicker planks, no brick base (13 Dec) — M

- **My goal:** after watching the demo video, the brick base under the planks removed from all the platforms, and the planks made a bit thicker.
- **I built:**
  - `PlatformKit` cut down to thick planks only (0.22 thick instead of 0.08)
  - `makeDecksThin`, run at the end of level generation, which makes each plank platform exactly one plank thick while keeping its top where it was (otherwise you would bump into an invisible block under each deck)
  - the brick group and dark core taken out of the renderer, `App` and `lit.frag`
  - updated tests, screenshots, README and this entry
- **Checked by:** me — 53 tests passing, including all the existing jump-reachability tests (the jumps only use platform tops, so they are unchanged); a Debug build with no OpenGL errors on levels 1, 3 and 5; screenshots of plain, frosty, painted and lighthouse platforms.
  - ☐ Played it in VS 2022.
- **I changed / decided:** the brick base wasn't needed; lighter plank rafts suit the clouds better.
- **I learned:** What I had built ultimately didnt help make the game feel cozier and decided to change it.

### 16. Character concepts and detailed clothes (17 Dec) — B

- **I asked for:** redesigns of the player character to look less circular, shown as screenshots before anything was put in the game. After seeing them I chose to keep the original and asked for more detail on its clothes instead.
- **I built with OpenCode:**
  - three angular concepts (pointed hood, lantern-shaped body, poncho) built from new flat-faced shape helpers, each rendered in the game next to the original (`docs/character-concepts.png`); they kept the original's attachment points so no game code had to change
  - for the chosen direction: `add_attire_details` in `tools/gen_assets.py` (embroidered hem band, stitched front seam with toggles, star brooch, cape stitching, a cross-stitched patch, a hood seam, a pouch and a glowing jar of light), with `on_lathe` placing every detail on the folded cloth, and `CLOAK_SHAPE` / `CAPE_SHAPE` shared with `make_player`
  - before-and-after screenshots (`docs/character-detail.png`), a new `docs/scavenger.png` and README section
- **Checked by:** OpenCode and me — only `player.obj` / `player.mtl` changed when all assets were regenerated, and the result matched the approved preview exactly; clean build with 0 warnings, 53 tests passing, Debug build with no OpenGL errors.
  - Fixed during previews: the hood seam was hidden under the hood's drooping point (moved lower), the patch was too dark at night (warmed up), and the jar needed a brighter glow.
  - ☐ Played it in VS 2022.
- **I changed / decided:** the original design was stronger than the three angular concepts, so I kept it and added detail to the clothes.
- **I learned:** Open source can proivde a code template for way different designs quickly that I can put into a new visual studio to check. Very helpful for getting me to narrow down what I wanted the main character to look like.

### 17. Truly random levels (17 Dec) — M

- **My goal:** the levels to be random every time, because I always got the same first level, then the same second level, and so on.
- **Cause I found:** with no `--seed`, every game started on seed 1 and each next level added 1.
- **I built:** `nextLevelSeed` in `game/RunState` (random seed in 1..99999 that is never the current one, or current + 1 when `--seed` was given), a random first seed in `main.cpp`, `App::nextSeed` used for the next level and for a new run after game over, a unit test, and README notes. `--seed` and smoke tests keep counting up so they stay repeatable.
- **Checked by:** me — 54 tests passing; three normal launches started on three different seeds, and `--seed 7` still started on seed 7. ☐ Played a few runs in VS 2022.
- **I changed / decided:** Nothing (in terms of Open Source)
- **I learned:** The same levels kept going in the same order, they were procedurally generated, but not random.

### 18. Documentation brought up to date (17 Dec) — B

- **I asked for:** the documentation to be updated after the recent changes.
- **I updated with OpenCode:**
  - a review of the whole README against the current game, fixing what had gone out of date: the status line, the test count in "Changes from the proposal", the instancing description, the platform colour key, the HUD and title notes, the "models" limitation (the character now has animated parts but no skeleton), the draw-call figures (measured again), what playtest round 2 will check, and a list of the later updates under "Added beyond the proposal"
  - short *(now ...)* notes on milestone rows describing things that were later replaced, so the history stays but nothing reads as current when it isn't
  - nine screenshots retaken with the current build (title, story, instructions, light gathered, ignition, lighthouse relit, a tumble, high-score entry and the high-score table), matching the moments the old ones showed
  - this log's title and summary table brought up to date, with the real commit for each row
- **Checked by:** OpenCode and me — every new screenshot looked at; the draw-call figures re-measured with the smoke test; the commit list taken from the repository's history. ☐ Read through the README on GitHub.
- **I changed / decided:** Open Source having a complete log of what we did helped to make the documentation more accurate along with showing the same tricks Claude knew with making bold text and tables.
- **I learned:** Open Source keeping my full log of work. with how extensive my trial and error with open source was, it did forget sections we worked on early in development. The most part however it knew and it made it helpful in updating the Git.

### 19. Running on a Mac: the OpenGL 4.1 path (23 Dec) — M

- **My goal:** a way to run Little Lantern on my Mac with VS Code, because I couldn't use the university PCs over the break, and I need to test the playtest round 2 changes.
- **What I found:** Macs only support OpenGL up to 4.1, and the game asked for 4.5. I checked the code and found only three newer features in use.
- **I built:**
  - the window asks for 4.5 and falls back to 4.1 (straight to 4.1 on a Mac); `--gl41` forces the 4.1 path for testing on Windows
  - `Mesh::drawInstanced`: on 4.1, points the instance attributes at the right place in the buffer and uses `glDrawElementsInstanced`, in place of `glDrawElementsInstancedBaseInstance` (4.2)
  - the shader loader compiles the shaders as GLSL 4.10 on a 4.1 context (they use nothing newer)
  - OpenGL debug output only where it exists (4.3 or `KHR_debug`)
  - the title screen shows the OpenGL version in use; a macOS setting in `CMakeLists.txt`; README build steps for macOS and an updated limitation
- **Checked by:** me — on a real OpenGL 4.1 core context (Mesa capped at 4.1 / GLSL 4.10) every shader compiled and the Debug build reported no OpenGL errors on levels 1, 2, 4 and 5, the title screen and a lighthouse ignition; the pictures matched the 4.5 version (the differences were no bigger than between two 4.5 runs, from clock-based animation); a full build with Clang had no warnings; 54 tests passing on GCC and Clang; the 4.5 path on Windows/Linux is unchanged.
  - Not checked yet: a real Mac. ☐ Built and played it on my Mac.
- **I changed / decided:** Because I was away from school and had no access to a windows device that was fast, I had to rebuild to game to run on both so I could keep working on it.
- **I learned:** Nothing (in terms of Open Source)

### 20. Playtest round 2 fixes: music, sound effects and bounce pads (23 Dec) — M

- **My goal:** the two changes from playtest round 2: audio that fits the tone ("something cheerful and holiday vibes", with sound effects), and bounce pads that look clearly different from ordinary platforms.
- **I had to decide** how to handle sound on my Mac (irrKlang's Mac library predates Apple-chip Macs, and irrKlang is no longer freely downloadable), what kind of music, and whether players had heard the existing effects. **I chose:** irrKlang only (the Mac build stays silent), an original cosy tune, and noted that the playtest had been silent.
- **I built:**
  - `tools/gen_audio.py`: a small synthesiser (bell tones, plucked strings, string pad, sleigh bells, a block-based Schroeder reverb) using only Python's standard library; an original 87-second waltz, "Lantern Waltz", looping seamlessly; and all 11 sound effects rebuilt to match
  - music and softer wind looping in the game (`IrrKlangAudio::startAmbience`), and `IAudio::hasSound`
  - CMake that finds the irrKlang SDK by itself in `external/`, `C:/libs/`, Downloads, Desktop or an environment variable, and a "NO SOUND IN THIS BUILD" notice on the title screen
  - a trampoline bounce pad model (candy-cane mat, coil springs, gold star and knobs) that squashes when bounced, `kBouncePadHalfExtents`, a test, and the instructions key in the new colour
  - the round 2 results document, README sections and this entry
- **Checked by:** me — the music's loudness, frequency balance and loop join measured (I couldn't listen to it); a rumble from the plucked bass found in the spectrogram and filtered out; the bounce pad model cut from 37,000 to 5,500 triangles after the first version came out too heavy; a 24-second clip recorded with the sound mixed in at the frames the game played each effect; 55 tests passing on GCC and Clang; Debug builds with no OpenGL errors on 4.5 and 4.1; CMake's irrKlang search tested with and without a stand-in SDK, and the irrKlang code compile-checked against a stand-in header (the real SDK wasn't available to test with).
  - ☐ Listened to the music and effects; ☐ built with the irrKlang SDK on Windows and heard it in the game.
- **I changed / decided:** Nothing (In terms of Open Source)
- **I learned:** Having a playtester who doesnt play any kind of games is perfect for showing me how understandable I made the game, and also what I needed to change to be as approachable as possile.

### 21. Mac sound for testing (23 Dec) — M

- **My goal:** sound on my Mac after all, so I could test the music and effects in the game over the break. I was worried I'd have to change the code back for the Windows submission.
- **What I worked out:** the Mac sound can sit alongside irrKlang, like the OpenGL 4.1 path: CMake builds it only on Apple, and Windows keeps using irrKlang, so nothing needs switching back.
- **I built:**
  - `src/audio/MacAudio.mm` (Objective-C++): an `IAudio` backend using Apple's AVFoundation (`AVAudioPlayer`), with three voices per effect so quick repeats overlap, the music and wind looping at the same volumes as on Windows, and mute
  - `soundFileName` and `kAllSounds` in `Audio.h`, shared by both backends; CMake builds the Mac file and links AVFoundation only on Apple
  - `gen_audio.py` also writes `music.m4a` (macOS can't play OGG), and is now fully repeatable: the bell tones were seeded from the clock, so two runs gave slightly different files
- **Checked by:** me — the Mac file checked with Clang in ARC mode against stand-in Apple headers (I can't build for macOS here); both audio branches compiled; Windows/Linux-style builds unchanged with GCC and Clang, 55 tests passing; two generator runs gave identical files.
  - ☐ Heard the music and effects in the game on my Mac.
- **I changed / decided:** Nothing (In terms of Open Source)
- **I learned:** Building audio on mac. I had prior experiece on the basics and having a background in music, I was able to spend a day building a looping melody that fit little lanterns asthetic.

---
