"""Generates Little Lantern's music and sound effects (called by gen_assets.py).

Everything is synthesised from scratch with Python's standard library, so it needs no
samples, no third-party packages and has no copyright questions:

  assets/sounds/music.ogg, .m4a  "Lantern Waltz": an original cosy holiday waltz in G major
                                 (music box, glockenspiel, sleigh bells, plucked bass, soft
                                 strings), looping seamlessly. Encoded with ffmpeg if it is
                                 installed (OGG for irrKlang, M4A for macOS); otherwise
                                 written as music.wav instead.
  assets/sounds/*.wav            sound effects in the same bell-and-wood palette and key

Added after playtest round 2: players wanted music that fits the cosy tone, and sound
effects to go with it.
"""
import math
import os
import random
import shutil
import struct
import subprocess
import wave

SFX_RATE = 22050    # sound effects: short, mono
MUSIC_RATE = 32000  # music: stereo


# ------------------------------------------------------------------ small synth toolkit

def midi_hz(n):
    return 440.0 * 2.0 ** ((n - 69) / 12.0)


def tone(freq, length, rate, partials, attack=0.004, seed=None):
    """A struck, bell-like tone: a sum of (ratio, level, decay seconds) partials, each
    fading away exponentially, after a short attack. Used for the music box, the
    glockenspiel, chimes and most of the effects."""
    n = int(length * rate)
    out = [0.0] * n
    # Seeded from the pitch when no seed is given, so every run writes identical files.
    rnd = random.Random(seed if seed is not None else int(freq * 1000))
    for ratio, level, decay in partials:
        f = freq * ratio
        if f >= rate * 0.45:   # above what the sample rate can hold: skip
            continue
        step = 2.0 * math.pi * f / rate
        fade = math.exp(-1.0 / (decay * rate))
        phase = rnd.random() * 0.3
        g = level
        for i in range(n):
            out[i] += g * math.sin(phase + step * i)
            g *= fade
    att = max(1, int(attack * rate))
    for i in range(min(att, n)):
        out[i] *= i / att
    # Fade the last 5 ms so nothing clicks when the buffer ends.
    tail = min(n, int(0.005 * rate))
    for i in range(tail):
        out[n - 1 - i] *= i / tail
    return out


def music_box(freq, rate, length=1.6):
    return tone(freq, length, rate, [(1.0, 1.0, 0.75), (2.0, 0.28, 0.35), (3.0, 0.08, 0.2), (5.4, 0.06, 0.06)])


def glockenspiel(freq, rate, length=1.8):
    return tone(freq, length, rate, [(1.0, 1.0, 1.1), (2.76, 0.35, 0.3), (5.4, 0.12, 0.08)], attack=0.002)


def chime(freq, rate, length=2.0):
    return tone(freq, length, rate, [(1.0, 1.0, 1.3), (2.0, 0.5, 0.6), (3.01, 0.25, 0.35), (4.2, 0.12, 0.15)])


def pluck(freq, length, rate, brightness=0.5, decay=0.996, seed=1):
    """Karplus-Strong plucked string: a burst of noise in a short delay line that
    smooths itself into a note. Used for the double bass and the harp chords."""
    rnd = random.Random(seed)
    period = max(2, int(rate / freq))
    buf = [rnd.uniform(-1.0, 1.0) for _ in range(period)]
    # Pre-smooth the burst so softer plucks sound rounder.
    for _ in range(int(3 * (1.0 - brightness))):
        buf = [(buf[i] + buf[i - 1]) * 0.5 for i in range(period)]
    n = int(length * rate)
    out = [0.0] * n
    idx = 0
    for i in range(n):
        nxt = (idx + 1) % period
        v = buf[idx]
        out[i] = v
        buf[idx] = decay * 0.5 * (v + buf[nxt])
        idx = nxt
    tail = min(n, int(0.01 * rate))
    for i in range(tail):
        out[n - 1 - i] *= i / tail
    return dc_block(out, rate)


def dc_block(x, rate, cutoff=30.0):
    """Removes the slow drift (DC offset) a plucked string leaves behind, and any rumble
    below `cutoff` Hz, which speakers can't play and which only muddies the mix."""
    k = math.exp(-2.0 * math.pi * cutoff / rate)
    out = [0.0] * len(x)
    prev_x = prev_y = 0.0
    for i, v in enumerate(x):
        prev_y = v - prev_x + k * prev_y
        prev_x = v
        out[i] = prev_y
    return out


def strings(freqs, length, rate, attack=0.35, release=0.4, seed=3):
    """A soft string pad: each note is a few slightly detuned, gently vibrating sines
    with a slow swell in and out."""
    n = int(length * rate)
    out = [0.0] * n
    rnd = random.Random(seed)
    for f in freqs:
        for detune in (-0.004, 0.0, 0.005):
            ff = f * (1.0 + detune)
            phase = rnd.random() * 6.28
            for h, lvl in ((1, 1.0), (2, 0.22), (3, 0.08)):
                step = 2.0 * math.pi * ff * h / rate
                vib = 2.0 * math.pi * 5.2 / rate
                for i in range(n):
                    out[i] += lvl * math.sin(phase * h + step * i + 0.0015 * h * math.sin(vib * i))
    a, r = int(attack * rate), int(release * rate)
    for i in range(n):
        e = 1.0
        if i < a:
            e = i / a
        if i > n - r:
            e = min(e, (n - i) / r)
        out[i] *= e
    return out


def jingle(rate, length=0.16, seed=5, shake=1):
    """A sleigh bell: a cluster of tiny, very bright metallic pings with some hiss."""
    rnd = random.Random(seed)
    n = int(length * rate)
    out = [0.0] * n
    for s in range(shake):
        start = int((s * 0.035 + rnd.uniform(0.0, 0.006)) * rate)
        for _ in range(4):
            off = start + int(rnd.uniform(0.0, 0.012) * rate)
            f = rnd.uniform(4200.0, min(9000.0, rate * 0.42))
            step = 2.0 * math.pi * f / rate
            fade = math.exp(-1.0 / (rnd.uniform(0.018, 0.04) * rate))
            g = rnd.uniform(0.4, 1.0)
            for i in range(off, n):
                out[i] += g * math.sin(step * (i - off))
                g *= fade
        prev = 0.0
        g = 0.35
        fade = math.exp(-1.0 / (0.02 * rate))
        for i in range(start, n):  # bright hiss: differentiated noise
            x = rnd.uniform(-1.0, 1.0)
            out[i] += g * (x - prev)
            prev = x
            g *= fade
    return out


def noise_tock(rate, length=0.12, pitch=180.0, seed=2, body=0.8):
    """A soft wooden knock: a low, quickly damped tone plus a short muffled click."""
    rnd = random.Random(seed)
    n = int(length * rate)
    out = [0.0] * n
    step = 2.0 * math.pi * pitch / rate
    fade = math.exp(-1.0 / (0.03 * rate))
    g = body
    for i in range(n):
        out[i] += g * math.sin(step * i)
        g *= fade
    lp = 0.0
    g = 0.6
    fade = math.exp(-1.0 / (0.008 * rate))
    for i in range(n):
        lp += 0.25 * (rnd.uniform(-1.0, 1.0) - lp)
        out[i] += g * lp
        g *= fade
    return out


def glide(f0, f1, length, rate, wobble=0.0, wobble_hz=14.0, partials=((1, 1.0), (2, 0.25)), decay=None):
    """A sliding tone (a springy boing or a cartoon slide), optionally wobbling."""
    n = int(length * rate)
    out = [0.0] * n
    phase = 0.0
    for i in range(n):
        t = i / n
        f = f0 * (f1 / f0) ** t
        f *= 1.0 + wobble * (1.0 - t) * math.sin(2.0 * math.pi * wobble_hz * i / rate)
        phase += 2.0 * math.pi * f / rate
        e = math.exp(-t * (decay or 3.0)) * min(1.0, i / (0.005 * rate))
        out[i] = e * sum(l * math.sin(h * phase) for h, l in partials)
    return out


def mix_into(dst, src, at, gain=1.0):
    """Adds `src` into `dst` starting at sample `at` (grows nothing; clips at the end)."""
    end = min(len(dst), at + len(src))
    if at >= end:
        return
    dst[at:end] = [d + gain * s for d, s in zip(dst[at:end], src)]


def normalise(samples, peak=0.85):
    top = max(1e-9, max(abs(x) for x in samples))
    k = peak / top
    return [math.tanh(1.2 * x * k) / math.tanh(1.2) for x in samples]


def write_wav(path, channels, rate):
    """Writes 16-bit PCM; `channels` is a list of equal-length sample lists."""
    with wave.open(path, "wb") as w:
        w.setnchannels(len(channels))
        w.setsampwidth(2)
        w.setframerate(rate)
        frames = bytearray()
        for frame in zip(*channels):
            for x in frame:
                frames += struct.pack("<h", int(max(-1.0, min(1.0, x)) * 32767))
        w.writeframes(bytes(frames))


# ------------------------------------------------------------------ reverb (in blocks)

def comb(x, delay, feedback):
    """Feedback comb filter, worked out one delay-length block at a time, so each step
    is a fast list comprehension instead of a Python loop per sample."""
    y = list(x)
    for start in range(delay, len(y), delay):
        end = min(len(y), start + delay)
        prev = y[start - delay:end - delay]
        y[start:end] = [a + feedback * b for a, b in zip(y[start:end], prev)]
    return y


def allpass(x, delay, g):
    y = [0.0] * len(x)
    y[:delay] = [-g * a for a in x[:delay]]
    for start in range(delay, len(x), delay):
        end = min(len(x), start + delay)
        xs, xd, yd = x[start:end], x[start - delay:end - delay], y[start - delay:end - delay]
        y[start:end] = [-g * a + b + g * c for a, b, c in zip(xs, xd, yd)]
    return y


def reverb(x, rate, spread=0):
    """A small Schroeder reverb: four parallel combs, then two allpasses (a cosy room)."""
    k = rate / 44100.0
    # Soften what goes into the reverb so the tail is warm, not hissy.
    soft = [0.0] * len(x)
    lp = 0.0
    for i, v in enumerate(x):
        lp += 0.35 * (v - lp)
        soft[i] = lp
    wet = [0.0] * len(x)
    for d in (1116, 1188, 1277, 1356):
        c = comb(soft, int((d + spread) * k), 0.80)
        wet = [a + b for a, b in zip(wet, c)]
    for d in (556, 441):
        wet = allpass(wet, int((d + spread) * k), 0.5)
    return [w * 0.25 for w in wet]


# ------------------------------------------------------------------ the music

# "Lantern Waltz" (original). G major, 3/4. Four 8-bar phrases (A A' B A''), played
# twice: the second time a glockenspiel doubles the tune an octave up and the bells
# shake a little more. Each bar: (chord, [(midi note, beats), ...]).
G4, A4, B4 = 67, 69, 71
C5, D5, E5, F5, Fs5, G5, A5, B5 = 72, 74, 76, 77, 78, 79, 81, 83
C6, D6 = 84, 86
Eb5, Gs5, Ds5 = 75, 80, 75

CHORDS = {  # bass root, then the chord's notes (in the octave below the tune)
    "G": (43, [55, 59, 62]), "Em": (40, [55, 59, 64]), "C": (36, [55, 60, 64]),
    "D": (38, [54, 57, 62]), "Am": (45, [57, 60, 64]), "Cm": (36, [55, 60, 63]),
    "E7": (40, [56, 59, 62]), "D7": (38, [54, 57, 60]), "B7": (47, [54, 57, 63]),
    "G7": (43, [53, 59, 62]),
}

TUNE = [
    # A
    ("G", [(D5, 1), (G5, 1), (B5, 1)]), ("Em", [(A5, 2), (G5, 1)]),
    ("C", [(E5, 1), (G5, 1), (E5, 1)]), ("D", [(D5, 3)]),
    ("G", [(D5, 1), (G5, 1), (B5, 1)]), ("Em", [(B5, 1), (A5, 1), (G5, 1)]),
    ("Am", [(E5, 1), (A5, 1), (G5, 1)]), ("D", [(Fs5, 3)]),
    # A'
    ("G", [(D5, 1), (G5, 1), (B5, 1)]), ("Em", [(A5, 2), (G5, 1)]),
    ("C", [(E5, 1), (G5, 1), (C6, 1)]), ("D", [(B5, 2), (A5, 1)]),
    ("Em", [(G5, 1), (B5, 1), (E5, 1)]), ("C", [(E5, 1), (G5, 1), (A5, 1)]),
    ("D", [(A5, 2), (Fs5, 1)]), ("G", [(G5, 3)]),
    # B (the minor chord in bar 2 gives it that wistful, wintry warmth)
    ("C", [(E5, 2), (G5, 1)]), ("Cm", [(Eb5, 2), (G5, 1)]),
    ("G", [(D5, 1), (B4, 1), (D5, 1)]), ("E7", [(E5, 1), (Gs5, 1), (B5, 1)]),
    ("Am", [(C6, 2), (B5, 1)]), ("D", [(A5, 1), (Fs5, 1), (D5, 1)]),
    ("G", [(G5, 1), (B5, 1), (D6, 1)]), ("D7", [(C6, 2), (A5, 1)]),
    # A''
    ("G", [(B5, 2), (G5, 1)]), ("B7", [(A5, 1), (Fs5, 1), (Ds5, 1)]),
    ("Em", [(E5, 2), (G5, 1)]), ("G7", [(F5, 1), (G5, 1), (B5, 1)]),
    ("C", [(C6, 2), (E5, 1)]), ("Cm", [(Eb5, 1), (G5, 1), (C6, 1)]),
    ("D", [(B5, 1), (A5, 1), (Fs5, 1)]), ("G", [(G5, 3)]),
]

BPM = 132.0


def make_music(path_without_ext):
    rate = MUSIC_RATE
    beat = 60.0 / BPM
    bars = TUNE + TUNE
    loop_len = int(len(bars) * 3 * beat * rate)
    tail = int(4.0 * rate)
    left = [0.0] * (loop_len + tail)
    right = [0.0] * (loop_len + tail)
    rnd = random.Random(2026)
    cache = {}

    def cached(kind, note, make):
        key = (kind, note)
        if key not in cache:
            cache[key] = make()
        return cache[key]

    def put(sample, t, gain, pan):
        """pan: -1 left ... +1 right (equal-power)."""
        at = int(t * rate)
        a = (pan + 1.0) * math.pi / 4.0
        mix_into(left, sample, at, gain * math.cos(a))
        mix_into(right, sample, at, gain * math.sin(a))

    for b, (chord, melody) in enumerate(bars):
        second_time = b >= len(TUNE)
        t0 = b * 3 * beat
        root, voicing = CHORDS[chord]
        # Strings: the whole chord, swelling under each bar.
        pad = cached("pad", chord, lambda: strings([midi_hz(n) for n in voicing], 3 * beat + 0.5, rate))
        put(pad, t0, 0.035, 0.0)
        # Plucked bass on beat 1 ("oom"), harp chord on beats 2 and 3 ("pah-pah").
        bass = cached("bass", root, lambda: pluck(midi_hz(root), 1.4, rate, brightness=0.2, decay=0.995, seed=root))
        put(bass, t0, 0.55, -0.1)
        for k in (1, 2):
            jitter = rnd.uniform(-0.006, 0.006)
            for j, n in enumerate(voicing):
                harp = cached("harp", n, lambda n=n: pluck(midi_hz(n), 0.9, rate, brightness=0.45, decay=0.993, seed=n))
                put(harp, t0 + k * beat + jitter + 0.008 * j, 0.11, 0.25)
        # Sleigh bells on every beat, accent on beat 1; a longer shake every 4th bar.
        for k in range(3):
            shake = 3 if (k == 0 and b % 4 == 3) or (second_time and k == 2 and b % 2 == 1) else 1
            bell = jingle(rate, 0.16 + 0.04 * shake, seed=rnd.randint(0, 9999), shake=shake)
            put(bell, t0 + k * beat + rnd.uniform(-0.004, 0.004), 0.10 if k == 0 else 0.06, rnd.uniform(-0.6, 0.6))
        # The tune on music box; the second time round, glockenspiel an octave up too.
        t = t0
        for note, beats in melody:
            mb = cached("box", note, lambda note=note: music_box(midi_hz(note), rate, 1.4 + 0.3 * beats))
            put(mb, t, 0.42, -0.15)
            if second_time:
                gl = cached("glock", note, lambda note=note: glockenspiel(midi_hz(note + 12), rate))
                put(gl, t + 0.004, 0.12, 0.35)
            t += beats * beat

    # Wrap the ringing tail round to the start, so the loop joins without a seam.
    for ch in (left, right):
        for i in range(tail):
            ch[i] += ch[loop_len + i]
        del ch[loop_len:]
    # Reverb, worked out on (end of the loop + the loop) so it is already ringing at the join.
    out = []
    pre = int(3.0 * rate)
    for ch, spread in ((left, 0), (right, 23)):
        warm = ch[-pre:] + ch
        wet = reverb(warm, rate, spread)[pre:]
        out.append([d + w for d, w in zip(ch, wet)])
    out = [dc_block(ch, rate, 35.0) for ch in out]
    peak = max(1e-9, max(abs(x) for ch in out for x in ch))
    out = [[math.tanh(1.1 * x * 0.8 / peak) / math.tanh(1.1) for x in ch] for ch in out]

    wav_path = path_without_ext + ".wav"
    write_wav(wav_path, out, rate)
    ogg_path = path_without_ext + ".ogg"
    ffmpeg = shutil.which("ffmpeg")
    if ffmpeg:
        subprocess.run([ffmpeg, "-y", "-loglevel", "error", "-i", wav_path, "-c:a", "libvorbis", "-q:a", "4",
                        ogg_path], check=True)
        # macOS can't play OGG, so the Mac version of the game plays an AAC (.m4a) copy.
        subprocess.run([ffmpeg, "-y", "-loglevel", "error", "-i", wav_path, "-c:a", "aac", "-b:a", "128k",
                        path_without_ext + ".m4a"], check=True)
        os.remove(wav_path)
        return ogg_path
    return wav_path  # no ffmpeg: the game plays music.wav instead (bigger, same sound)


# ------------------------------------------------------------------ the sound effects

def make_sfx(sound_dir):
    r = SFX_RATE
    G5_, B5_, D6_, G6_, B6_, D7_ = (midi_hz(n) for n in (79, 83, 86, 91, 95, 98))

    def save(name, samples, peak=0.8):
        write_wav(os.path.join(sound_dir, name), [normalise(samples, peak)], r)

    # Jump: a light, soft hop upwards.
    jump = glide(midi_hz(74), midi_hz(81), 0.13, r, partials=((1, 1.0), (2, 0.15)), decay=4.0)
    save("jump.wav", jump, 0.45)
    # Land: a soft knock on wooden planks.
    save("land.wav", noise_tock(r, 0.12, 170.0, seed=2), 0.5)
    # Collect a spark of light: a twinkly three-bell arpeggio (G, B, D) with a sleigh bell.
    out = [0.0] * int(0.9 * r)
    for i, f in enumerate((G6_, B6_, D7_)):
        mix_into(out, chime(f, r, 0.8), int(i * 0.05 * r), 0.6)
    mix_into(out, jingle(r, 0.2, seed=11), 0, 0.25)
    save("collect.wav", out, 0.6)
    # Bounce pad: a springy "boing" that wobbles upwards, with a bell on top.
    out = glide(150.0, 520.0, 0.42, r, wobble=0.12, wobble_hz=16.0, partials=((1, 1.0), (2, 0.3), (3, 0.1)), decay=2.5)
    mix_into(out, chime(D6_, r, 0.5), int(0.03 * r), 0.25)
    save("bounce.wav", out, 0.7)
    # Fall: a gentle cartoon slide down, then a soft cloud "poof".
    out = glide(midi_hz(83), midi_hz(60), 0.55, r, wobble=0.03, wobble_hz=7.0, partials=((1, 1.0),), decay=1.2)
    out += [0.0] * int(0.3 * r)
    rnd = random.Random(9)
    lp, g = 0.0, 0.5
    fade = math.exp(-1.0 / (0.08 * r))
    for i in range(int(0.5 * r), len(out)):
        lp += 0.08 * (rnd.uniform(-1.0, 1.0) - lp)
        out[i] += g * lp * 3.0
        g *= fade
    save("fall.wav", out, 0.6)
    # All the light gathered (the lighthouse can be lit): a rising music-box arpeggio.
    out = [0.0] * int(1.6 * r)
    for i, n in enumerate((67, 71, 74, 79, 83)):
        mix_into(out, music_box(midi_hz(n), r, 1.0), int(i * 0.09 * r), 0.5)
    save("portal.wav", out, 0.7)
    # Lighthouse relit: a little fanfare on bells and music box, with a sleigh-bell shake.
    out = [0.0] * int(2.6 * r)
    for i, (n, d) in enumerate(((67, 0.0), (71, 0.13), (74, 0.26), (79, 0.39), (83, 0.62), (86, 0.75))):
        mix_into(out, chime(midi_hz(n + 12), r, 1.6), int(d * r), 0.45)
        mix_into(out, music_box(midi_hz(n), r, 1.4), int(d * r), 0.4)
    mix_into(out, chime(midi_hz(91), r, 1.8), int(0.75 * r), 0.35)
    mix_into(out, jingle(r, 0.4, seed=21, shake=4), 0, 0.3)
    mix_into(out, jingle(r, 0.4, seed=22, shake=4), int(0.62 * r), 0.3)
    save("win.wav", out, 0.8)
    # Wind ambience: softer and lower than before, so the music sits on top.
    save("wind_loop.wav", wind(r), 0.35)
    # A spare lantern: two bright chimes up a fourth.
    out = [0.0] * int(1.2 * r)
    mix_into(out, chime(D6_, r, 0.9), 0, 0.5)
    mix_into(out, chime(G6_, r, 1.0), int(0.12 * r), 0.55)
    mix_into(out, jingle(r, 0.2, seed=31), int(0.12 * r), 0.2)
    save("extra_life.wav", out, 0.7)
    # A wobbly crate tumbling: a creak, then wooden knocks.
    out = glide(95.0, 70.0, 0.25, r, wobble=0.25, wobble_hz=30.0, partials=((1, 0.5), (2, 0.3), (3, 0.2)), decay=2.0)
    out += [0.0] * int(0.35 * r)
    for i, (t, p) in enumerate(((0.22, 150.0), (0.34, 120.0), (0.43, 135.0))):
        mix_into(out, noise_tock(r, 0.12, p, seed=40 + i, body=0.9), int(t * r), 0.8 - 0.15 * i)
    save("crumble.wav", out, 0.6)
    # Game over ("goodnight"): a slow, gentle lullaby phrase on music box, ending home on G.
    out = [0.0] * int(3.2 * r)
    for i, n in enumerate((83, 81, 79, 74, 76, 79)):
        mix_into(out, music_box(midi_hz(n), r, 1.6), int(i * 0.38 * r), 0.5)
    mix_into(out, chime(midi_hz(67), r, 1.6), int(2.0 * r), 0.25)
    save("game_over.wav", out, 0.6)


def wind(rate, length=6.0, seed=7):
    """Soft wind: low-passed noise that swells and fades, looping cleanly."""
    rnd = random.Random(seed)
    n = int(length * rate)
    out = [0.0] * n
    lp1 = lp2 = 0.0
    for i in range(n):
        lp1 += 0.02 * (rnd.uniform(-1.0, 1.0) - lp1)
        lp2 += 0.02 * (lp1 - lp2)
        swell = 0.6 + 0.4 * math.sin(2.0 * math.pi * i / n) * math.sin(4.0 * math.pi * i / n + 1.0)
        out[i] = lp2 * swell
    fade = int(0.3 * rate)  # crossfade the ends so it loops without a click
    for i in range(fade):
        w = i / fade
        out[i] = out[i] * w + out[n - fade + i] * (1.0 - w)
    return out[: n - fade]


def make_audio(sound_dir):
    os.makedirs(sound_dir, exist_ok=True)
    make_sfx(sound_dir)
    return make_music(os.path.join(sound_dir, "music"))


if __name__ == "__main__":
    here = os.path.dirname(os.path.abspath(__file__))
    print("wrote", make_audio(os.path.join(here, "..", "assets", "sounds")))
