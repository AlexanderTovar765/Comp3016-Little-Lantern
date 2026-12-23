# Playtest plan: Little Lantern

*(The game was called Skyward Ruins in round 1. The plan was updated for round 2 and later rounds; the round 1 records are kept below as they were taken.)*

## Goals

What each round should find out:

1. Do players understand the goal (**gather every spark of light, then walk to the lighthouse before its candle burns down**) **from the title, story and How to Play screens alone**?
2. Do the controls and the jump feel **responsive and fair**?
3. Is the **camera** easy to control, and can players judge **where they will land**?
4. Do the **generated levels** feel fair (no impossible or frustrating jumps), and is the difficulty right?
5. Are the **sparks of light, the lighthouse's candle, the lanterns (lives) and the HUD** clear? Can players tell the **platform types** apart (especially bounce pads)?
6. Does the **music and sound** fit the cosy tone? *(Added for round 2.)*
7. Does the game run smoothly on the test machines? Are there any **bugs**?

## Build

| | |
|---|---|
| Version tested | *(commit hash and title, e.g. `6370a4b` "Clearer goal text on the How to Play screen")* |
| Machine(s) | *(e.g. lab PC, Windows 11, GPU model)* |
| Sound | *(on with irrKlang / off)*: **check before the first tester.** If the title screen says **"NO SOUND IN THIS BUILD"**, the irrKlang SDK isn't set up (see *Sound* in the README). Round 2 was accidentally played without sound because of this. |

## Before the session

- **Start the game with `--seed 1`** (in Visual Studio: the launch arguments, or from a terminal `SkywardRuins.exe --seed 1`). Without it every game starts on a random level, and the testers' times and falls can't be compared.
- Check the sound is on and the volume is up (M mutes and unmutes).
- Delete `highscores.txt` next to the exe if you want an empty high-score table for the session.

## Testers

- Target: **3 to 5 testers**, with a mix of people who play games often and people who rarely do. New testers each round where possible, plus one or two returning ones to compare.
- Testers are anonymous (T1, T2, …). No personal data is recorded.
- Testers can stop at any time.

## Session (about 15 minutes per tester)

1. **First play, no help (5 min).** Start on the title screen. The tester reads the story and the How to Play screen and plays **seed 1** until they finish the level or 5 minutes pass. Ask them to think aloud. **Don't explain anything unless they are completely stuck**; note it if you do.
2. **Keep playing (5 min).** After the lighthouse is relit, press Enter for the next level and keep going. This shows whether they improve once they understand the game, and lets them meet the new platform types (crates from level 2, lifts 3, clouds 4, frosty planks 5).
3. **Feature check (2 min).** Toggle **F3** (shadows) and **F4** (landing marker) and ask whether either helps them judge jumps. Ask whether they can tell a **bounce pad** from an ordinary platform before landing on it.
4. **Feedback form (3 min).** The tester fills in [the feedback form](feedback-form.md).

## What to record during each session

Copyable table for each round:

| Tester | Seed | Finished? | Time (from the level-complete screen) | Falls | Where they fell / got stuck | Help given? | Bugs seen | Notable quotes |
|---|---|---|---|---|---|---|---|---|
| T1 | 1 | | | | | | | |

### Round 1 records (7 December 2026, build `628c97d`)

| Tester | Seed | Finished? | Time (from the level-complete screen) | Falls | Where they fell / got stuck | Help given? | Bugs seen | Notable quotes |
|---|---|---|---|---|---|---|---|---|
| T1 | 1 | Yes, 1 level | 43 sec | 2 | Test falls, no stuck | No | None | "Bit repetitive" |
| T2 | 1 | Yes, 1 level | 1 min 13 sec | 6 | Test falls, no stuck | Yes (movement) | Texture moves on moving block | "I like how the robot squishes when you bounce" |
| T3 | 1 | Yes, 2 levels | 1 min 30 sec | 1 | Test falls, no stuck | No | Texture moves on moving block | "Is the stone supposed with the block or not" |

*Average time on seed 1:* 57.9 sec. *Average falls on seed 1:* 3.

### Round 2 records

| Tester | Seed | Finished? | Time (from the level-complete screen) | Falls | Where they fell / got stuck | Help given? | Bugs seen | Notable quotes |
|---|---|---|---|---|---|---|---|---|
| T1 | | | | | | | | |
| T2 | | | | | | | | |
| T3 | | | | | | | | |

## After each round

1. Summarise the results in that round's results file: [round 1](round-1-results.md), [round 2](round-2-results.md).
2. Create a GitHub issue (label `playtest`) for each problem found.
3. Fix the most important ones, and commit with messages like `Playtest 2 fixes: … (fixes #N)`.
4. Run the next round with the fixed build, ideally with some new testers, and compare the numbers with the round before.
