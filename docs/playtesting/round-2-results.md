# Playtest round 2: results

Compared with [round 1](round-1-results.md) in the last column of the ratings.

| | |
|---|---|
| Date(s) | 22–23 December 2026 |
| Build | `8a7e320` ("Documentation update") |
| Testers | 2: one returning from round 1, one new |

## Ratings (1–5)

The same 13 statements as round 1, so the two rounds can be compared. Statement 7 now means the sparks of light, and 8 the lighthouse.

| # | Statement | T1 | T2 | Average | Round 1 |
|---|---|---|---|---|---|
| 1 | Understood the goal | 5 | 5 | 5.0 | 3.7 |
| 2 | Controls easy to learn | 3 | 5 | 4.0 | 4.7 |
| 3 | Jumping responsive and fair | 5 | 5 | 5.0 | 5.0 |
| 4 | Camera easy to control | 4 | 4 | 4.0 | 4.7 |
| 5 | Could judge landings | 3 | 5 | 4.0 | 4.0 |
| 6 | Level layouts fair | 4 | 5 | 4.5 | 3.0 |
| 7 | Light easy to spot | 4 | 4 | 4.0 | 5.0 |
| 8 | Lighthouse state clear | 5 | 5 | 5.0 | 4.7 |
| 9 | HUD easy to read | 5 | 5 | 5.0 | 3.0 |
| 10 | Ran smoothly | 5 | 5 | 5.0 | 5.0 |
| 11 | Sound added to the game | 5 | 4 | 4.5 | n/a |
| 12 | Enjoyed playing | 5 | 4 | 4.5 | 2.7 |
| 13 | Would play another level | 4 | 4 | 4.0 | 3.3 |

**Biggest improvements since round 1:** enjoyed playing (2.7 → 4.5), HUD easy to read (3.0 → 5.0), level layouts fair (3.0 → 4.5) and understood the goal (3.7 → 5.0). **Slightly lower:** light easy to spot (5.0 → 4.0), and controls and camera (4.7 → 4.0).

## Findings

| # | Problem | Testers affected | Evidence | Severity | GitHub issue |
|---|---|---|---|---|---|
| F1 | No audio: players wanted music that fits the cosy tone, and sound effects | / 5 | The build was played **silent**: irrKlang hadn't been set up on the playtest PC (CMake's `IRRKLANG_ROOT` was empty), so the game ran with its silent fallback. Players asked for something cheerful, with holiday vibes | high | # |
| F2 | Bounce pads look identical to ordinary platforms | / 5 | Since the plank platforms, a bounce pad was the same wooden deck with only a peach tint, so players couldn't tell it would launch them | medium | # |

## What went well

- The players returning and new liked the game. The new look I made before testing definetly influenced that but it created a more defined personality that both testers enjoyed. the changes from 1 to 2 were acknowledged by the returning tester, and overall the game is in a much clearer state that I feel more proud of.

## Changes made after this round

| Finding | Change | Where | Checked by |
|---|---|---|---|
| F1 music | **"Lantern Waltz"**: an original cosy holiday waltz in G major (music box, glockenspiel, sleigh bells, plucked bass, soft strings, a touch of reverb), 87 seconds, looping seamlessly. It plays quietly under the effects from the moment the game opens, with the wind softer beneath it | `tools/gen_audio.py` (`make_music`), `IrrKlangAudio::startAmbience` | Loudness, frequency balance and the loop join measured; a 24-second clip mixed exactly as the game plays it |
| F1 sound effects | All 11 effects rebuilt in the same bell-and-wood palette and key: a twinkly bell arpeggio for light, a wooden knock for landing on planks, a springy "boing" for bounce pads, a cartoon slide and cloud "poof" for a tumble, a bell fanfare with sleigh bells when a lighthouse is relit, a lullaby phrase for "goodnight" | `tools/gen_audio.py` (`make_sfx`) | Loudness matched to the music |
| F1 silent build | So it can't happen silently again: CMake now **finds the irrKlang SDK by itself** in `external/`, `C:/libs/`, Downloads or Desktop, or from an `IRRKLANG_ROOT` environment variable; and a build without sound says **"NO SOUND IN THIS BUILD - SEE README"** on the title screen, so it is spotted before a session starts | `CMakeLists.txt`, `menus::drawTitle`, `IAudio::hasSound` | CMake tested with and without a (stand-in) SDK; the irrKlang code compile-checked against a stand-in header |
| F1 testing on a Mac | Afterwards, so I could hear it on my Mac over the break: macOS plays the same music and effects through Apple's **AVFoundation** (`MacAudio.mm`, only built on Apple). Windows still uses irrKlang | `src/audio/MacAudio.mm`, `CMakeLists.txt` | Syntax and ARC checked against stand-in Apple headers; heard on my Mac ☐ |
| F2 bounce pads | Bounce pads are now **holiday trampolines**: a red-and-white candy-cane mat in a wooden frame, on a ring of metal coil springs, with gold corner knobs and a gold star. When you bounce, the pad **squashes down on its springs and wobbles back**. Its top is exactly where it was, so every jump is unchanged | `make_bounce_pad` in `tools/gen_assets.py`, `App::buildScene`, `kBouncePadHalfExtents` | Test `bounce_pads_are_full_size_trampolines`; screenshots; the bounce in the preview clip |

**For round 3 (if there is one):** check that the music isn't tiring over a long session, and that players now spot bounce pads before they land on them.

## Quotes worth keeping

> The returning player who wasnt to interested in the original said "This is much better", and that made me smile.
