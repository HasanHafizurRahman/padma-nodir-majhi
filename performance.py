"""Phase 6C: The River Remains — 44.0 s Personalized Bhatiyali Score.
Procedural synthesis only (no samples, external instruments, or MIDI).
Emotional arc:
  0.00-3.00 s  Opening: lonely plucked strings + fisherman's imperfect humming start immediately.
  3.00-5.22 s  Fishing: humming follows the work rhythm with breath pauses.
  5.22-8.55 s  Release: delicate flute completes his melody through the hesitation pause & splash.
  8.55-10.50 s Storm warning: humming stops MID-PHRASE at 9.425 s; instruments carry it quietly.
 10.50-31.00 s Storm & struggle: deep bowed strings, low plucks, tense sustain on the wet rope.
 31.00-35.00 s Disappearance hold: TOTAL MUSICAL SILENCE (4.00 s — river & final breath only).
 35.00-41.00 s Moonlit aftermath: opening melody returns very quietly — humming permanently MISSING.
 41.00-44.00 s Three knocks & cut to black: musical silence so wood and river stand alone.
"""
import numpy as np, scipy.signal as s, os
from pathlib import Path
from scipy.io import wavfile as wav

os.chdir(Path(__file__).resolve().parent)
D = Path('audio/score')
D.mkdir(exist_ok=True, parents=True)
sr = 48000
DUR = 44
N = DUR * sr
tau = np.pi * 2
R = np.random.default_rng(604421)
r = R.uniform

def grid(d): return np.arange(round(sr * d)) / sr
def env(t, a, b):
    x = np.clip((t - a) / (b - a), 0, 1)
    return x * x * (3 - 2 * x)
def shape(t, keys): return np.interp(t, *np.array(keys).T)
def pitch(m): return 440. * np.exp2((m - 69.) / 12)
def lpf(x, hz): return s.sosfilt(s.butter(2, hz, fs=sr, output='sos'), x)
def hpf(x, hz): return s.sosfilt(s.butter(2, hz, fs=sr, btype='high', output='sos'), x)
def noise(t, l, h):
    x = s.sosfilt(s.butter(2, [l, h], btype='bandpass', fs=sr, output='sos'), R.normal(size=t.size))
    return x / max(x.std(), 1e-8)
def drift(t, f):
    t0 = np.arange(int(t[-1] * f) + 3) / f
    return np.interp(t, t0, R.normal(size=t0.size))
def decay(t, a, d): return (1 - np.exp(-t / a)) * np.exp(-t / d)
def phase(f): return tau / sr * np.cumsum(f)
def peak(x): return max(np.max(abs(x)), 1e-12)
def volume(x): return np.sqrt(np.mean(x * x) + 1e-20)
def motion(t, points):
    d = t * 0
    pressure = t * 0
    last = 0
    for a, b, c in points:
        z = env(t, a, b)
        d += (c - last) * z
        pressure += np.sin(np.pi * z) * min(1, abs(c - last) * .55)
        last = c
    return d, pressure

def blank(): return np.zeros((2, N), dtype='f')
picks, openw, flutes, hums, strings, halo = (blank() for _ in range(6))

def put(bus, at, x, p=0):
    i = round(at * sr)
    j = min(N, i + len(x))
    a = max(0, i)
    if j > a:
        bus[:, a:j] += np.sqrt(np.array([[1 - p], [1 + p]])) * x[(a - i):(j - i)]

def timbre(x, peaks):
    z = x.copy()
    for f, q, g in peaks:
        z += g * s.lfilter(*s.iirpeak(f, q, fs=sr), x)
    return z

body = [(211, 4.3, .58), (318, 7, .53), (437, 6.3, .26), (572, 11, .66),
        (785, 11, .84), (1075, 8, .48), (1603, 14, .68), (2753, 6, .43), (4390, 4, .29)]

def pick(at, key, d, level, pan=-.08, turn=(), vib=.027, hard=.65, openstring=False, brush=False):
    t = grid(d)
    master, slide = motion(t, turn)
    pickAt = r(.136, .235) if not openstring else r(.19, .298)
    warm = env(t, .24, .57)
    w = tau * (r(4.42, 5.77) * t + .069 * np.sin(9 * t) + .019 * drift(t, 9))
    bend = master + vib * warm * np.sin(w + r(-1, 1)) * (1 - .86 * slide) + .008 * drift(t, 12)
    bend += .093 * hard * np.exp(-t * 26) + .027 * np.exp(-t * 4) - .018 * env(t, .6, 1.93)
    freq = pitch(key + bend)
    k = phase(freq)
    B = r(.000012, .000034) * (1 if openstring else 1.29)
    u = r(.66, 1.08)
    gain = 1.22 if openstring else 1
    sig = np.zeros_like(t)
    for j in range(1, min(53, int(15600 / freq.max()))):
        life = gain * (1.12 / (1 + .44 * (j - 1) ** .86) + .019)
        length = min(len(t), int((life * 6 + .04) * sr))
        a = t[:length]
        strength = (np.sin(j * pickAt * np.pi) / np.sin(pickAt * np.pi)) / (j ** (1.26 - .31 * hard))
        strength *= r(.79, 1.17) * np.exp(-(.033 + .068 * (1 - hard)) * (j - 1))
        h = j * np.sqrt(1 + B * (j * j - 1))
        phi = k[:length] * h
        attack = env(a, 0, (.0016 + .0016 * u) / (j ** .25))
        stretch = .71 + .39 * np.exp(-a / .13)
        angle = r(-.23, .23) + .5
        e = attack * np.exp(-a / life) * (1 - .31 * slide[:length] * (j > 2))
        u1 = np.sin(phi + angle)
        u2 = np.sin(phi * (1. + r(.00057, .0018)) + .37 + angle)
        sig[:length] += strength * e * ((.71 * stretch) * u1 + .32 * u2)
    nail = noise(t, 1050, 7820) * decay(t, .00017, .0041) * (.14 + .23 * hard)
    bridge = noise(t, 487, 2309) * decay(t, .00023, .013) * (.138 + .11 * hard)
    dry = sig + bridge + nail + noise(t, 1707, 4981) * slide * .0091 * np.exp(-t * 2.4)
    y = timbre(dry, body)
    y = lpf(y, 5290. + hard * 4430)
    y *= env(t, d, d - min(.28, d * .31))
    y *= level / (volume(y[:int(.142 * sr)]) + 1e-6)
    dest = openw if openstring else picks
    put(dest, at, y, pan)
    if brush:
        put(dest, at + .0091, .21 * np.interp(t * r(.997, .999), t, y) * env(t, d, d - .07), pan * .33 + .25)
    if not openstring:
        for m in (50, 57, 62, 69, 74):
            hz = pitch(m)
            tl = grid(min(2.15, d + .67))
            interval = abs((key - m + 6) % 12 - 6)
            v = (.032 + .067 * np.exp(-interval * 1.52)) * np.sin(tau * hz * tl + 1.2) * decay(tl, .038, .73)
            put(halo, at + .011, level * v * env(tl, tl[-1], tl[-1] - .33), r(-.6, .6))

def base(at, key, d, vol, pan=.34, hard=.41):
    pick(at, key, d, vol, pan, (), .009, hard, True, True)

def chord(at, pitches, vol, d=2, delta=.08, pan=.36):
    for i, m in enumerate(pitches):
        base(at + delta * i + r(.001, .016), m, d * (1 - i * .076), vol * (1 - .149 * i), pan - .109 * i, r(.21, .64))

def flute(at, key, d, amp, glide, amplitude, pan=.19):
    t = grid(d)
    b, tr = motion(t, glide)
    m = shape(t, amplitude)
    m = m * env(t, 0, .081) * env(t, d, d - .16)
    air = np.sqrt(np.maximum(0, m))
    jitter = drift(t, 82) * .013 + drift(t, 17) * .019 + drift(t, 5) * .022
    w = tau * (4.61 * t + .108 * np.sin(4 * t) + .024 * drift(t, 5))
    vib = .094 * np.sin(w + 2) * env(t, .27, .89) * (1 - .47 * tr)
    hz = pitch(key + b + jitter + vib - .328 * np.exp(-t * 19) - .234 * (1 - m) * env(t, d - .29, d))
    ph = phase(hz)
    am = m * (1 + .042 * np.sin(w) + .026 * drift(t, 15))
    f = np.sin(ph) + (.109 + .36 * m) * np.sin(2 * ph + .89) + (.018 + .18 * m * m) * np.sin(3 * ph + .32) + .062 * m * np.sin(4 * ph + .59) + .025 * np.sin(5 * ph)
    tone = noise(t, 764, 4648) * (.062 + .043 * np.cos(ph * .996)) + .043 * noise(t, 3320, 7417)
    edge = noise(t, 550, 1500) * (.132 * decay(t, .024, .139) + .046 * tr * air)
    x = amp * (am * f + 1.29 * tone * air + 1.13 * edge) * env(t, d, d - .041)
    put(flutes, at, x, pan)
    h = grid(.22)
    put(flutes, at - .17, noise(h, 920, 4331) * amp * .045 * np.sin(np.pi * h / .22) ** 2, pan)

def hum(at, key, d, amp, glide, levels, pan=.08, cut_tail=False):
    # Intimate, slightly imperfect Bhatiyali boatman hum: nasal murmur, subtle pitch wander,
    # natural flat onset and breath texture. cut_tail=True cuts mid-phrase before danger.
    t = grid(d)
    bend, tr = motion(t, glide)
    tail = env(t, d, d - (.065 if cut_tail else .245))
    a = shape(t, levels) * env(t, 0, .145) * tail
    vibr = np.sin(tau * (5.05 * t + .09 * np.sin(3.9 * t)) + .22 * drift(t, 11)) * .118 * env(t, .28, .85)
    imperfection = .052 * drift(t, 4.5) + .018 * drift(t, 14) - .21 * np.exp(-t * 17)
    freq = pitch(key + bend + vibr * (1 - .62 * tr) + imperfection - .022 * t)
    ph = phase(freq)
    v = env(t, .16, .88) * env(t, d - .35, max(.05, d - .95)) * (.67 - .22 * np.sin(3.6 * t))
    voice = t * 0
    for j in range(1, 20):
        nu = freq * j
        f0 = (1.32 - .56 * v) * np.exp(-((nu - 266) / 169) ** 2)
        f1 = (.14 + .80 * v) * np.exp(-((nu - 448 - 144 * v) / 146) ** 2)
        f2 = (.095 + .27 * v) * np.exp(-((nu - 1055 - 86 * v) / 225) ** 2)
        f3 = .074 * np.exp(-((nu - 2410) / 357) ** 2)
        val = (.228 + .88 * f0 + f1 + f2 + f3) / j ** .83
        voice += val * np.sin(ph * j + .48 * np.sin(1.23 * j) + .09 * j)
    voice += .048 * noise(t, 380, 1950) + .011 * noise(t, 1900, 6100)
    voice *= a * (1 + .035 * drift(t, 20) + .036 * np.sin(29 * t))
    put(hums, at, voice * amp, pan)

def bow(at, key, d, amp, levels, turn=(), p=0, parts=3):
    t = grid(d)
    b, tr = motion(t, turn)
    a = shape(t, levels) * env(t, 0, .24) * env(t, d, d - .45)
    for j in range(parts):
        w = tau * (r(4.4, 5.2) * t + .089 * np.sin(t * 3.91 + j) + r(.18, .88))
        hz = pitch(key + b + (j - .5 * (parts - 1)) * .039 + .014 * drift(t, 7) + .036 * drift(t, 2) + .059 * np.sin(w) * env(t, 0, .73))
        u = phase(hz)
        col = a * (1 + .12 * np.sin(r(1.23, 3.1) * t + j) + .041 * drift(t, 14))
        q = 0 * t
        for h in range(1, 23):
            pos = r(-1, 1)
            amp1 = (1.05 + .17 * np.cos(.69 * h + 2.7 * t * .93 + pos)) * (.11 + .73 * col) * r(.64, 1.22) / h ** 1.32
            q += np.sin(h * u + r(-1, 1) + .31 * pos * np.sin(t * 1.14 + h)) * amp1
        q += .021 * noise(t, 189, 998) + .018 * noise(t, 842, 3961)
        q = timbre(q, [(127, 4, .25), (244, 7, .44), (486, 5, .19), (825, 4, .26)])
        put(strings, at + r(0., .031), q * amp * col / np.sqrt(parts), p + r(-.34, .34))

def room(x, d, gain, pre, shine):
    t = grid(d)
    out = x.copy()
    src = x * .76 + x[::-1] * .24
    for ch in (0, 1):
        h = (noise(t, 139, shine) * np.exp(-t * 7 / d) + .63 * noise(t, 162, 1084) * np.exp(-t * 5 / d)) * env(t, pre, pre + .094) * env(t, d, d - .21)
        h /= np.linalg.norm(h)
        for delay, g in [(pre + .009, .67), (pre + .083, .459), (pre + .161, .325), (pre + .288, .231), (pre + .443, .126)]:
            h[round((delay + r(-.006, .006)) * sr)] += g
        out[ch] += s.oaconvolve(src[ch], h, mode='full')[:N] * gain
    return out

def play():
    # --- 1. OPENING (0.00-3.00 s): Lonely plucked string & fisherman's humming begin immediately ---
    base(0.00, 50, 2.85, .028, -.18, .36)
    base(0.09, 57, 2.40, .017, .28, .30)
    pick(0.20, 69, 1.55, .042, -.12, [(.18, .40, 1.72), (.42, .72, -.02), (.88, 1.25, -1.04)], .036, .52, brush=True)
    # Soft imperfect humming immediately establishes the man's voice around knocks f17 (0.708 s) & f26 (1.083 s).
    hum(0.22, 57, 2.68, .034, [(.05, .36, .22), (.42, .85, -.04), (1.05, 1.48, -3.02), (1.72, 2.20, -4.96), (2.25, 2.66, -7.02)],
        [(0, 0), (.38, .82), (.86, .58), (1.28, .92), (1.88, .48), (2.32, .68), (2.68, 0)], .09)
    # Plucked continuation as his hand steadies the float (1.861 s) before the third knock.
    pick(1.861, 66, 1.32, .039, -.10, [(.16, .34, .82), (.38, .58, -.02)], .046, .50)
    pick(2.58, 64, 1.18, .034, -.11, [(.22, .48, -.18)], .052, .44)

    # --- 2. FISHING (3.00-5.22 s): Humming follows work rhythm with explicit breath pauses ---
    base(3.04, 50, 2.05, .019, -.26, .32)
    hum(3.12, 54, 1.02, .031, [(.08, .35, 1.95), (.44, .88, 4.92)],
        [(0, 0), (.24, .85), (.68, .72), (1.02, 0)], .06)  # pull 1 -> breath pause 4.14-4.42 s
    chord(4.18, [43, 50, 59], .014, 1.92, .085, .20)
    hum(4.42, 57, 0.88, .029, [(.06, .32, -.02), (.42, .78, -2.04)],
        [(0, 0), (.26, .78), (.60, .62), (.88, 0)], .08)  # lands first fish -> pauses as he sees amber tail

    # --- 3. FISH RELEASE (5.22-8.55 s): Delicate flute completes his melody ---
    chord(5.26, [45, 52, 57], .014, 2.55, .11, .22)
    flute(5.36, 64, 3.08, .054,
          [(.04, .22, 2.04), (.48, .86, 4.98), (1.12, 1.48, 7.02), (1.62, 1.95, 5.02),
           (2.08, 2.38, 2.04), (2.48, 2.86, .02), (2.88, 3.06, -1.96)],
          [(0, 0), (.28, .78), (.78, .98), (1.35, .86), (1.62, .56), (2.06, .92), (2.52, .68), (2.86, .38), (3.08, 0)], .15)
    pick(5.88, 69, 1.15, .026, -.12, [(.10, .24, 1.9)], .028, .42)
    pick(6.85, 66, 0.98, .030, -.10, [(.14, .28, .88), (.32, .52, -.04)], .048, .46)  # hesitation pause above basket
    pick(7.49, 62, 1.38, .036, -.11, [(.12, .30, .06)], .052, .38, brush=True)  # gentle release
    # Soft paired harmonics shimmer right as the amber fish enters water (8.00 s) & turns back.
    base(8.04, 74, .95, .0095, .36, .30)
    base(8.38, 81, .82, .0068, .18, .28)

    # --- 4. SCATTER & WARNING (8.55-10.50 s): Humming STOPS MID-PHRASE at 9.425 s ---
    hum(8.58, 57, 0.85, .031, [(.05, .28, -.02), (.36, .68, -2.02)],
        [(0, 0), (.20, .86), (.66, .82), (.85, 0)], .08, cut_tail=True)  # cut off abruptly mid-phrase!
    # Unfinished melody continues quietly through instruments only — NO more human humming in the entire film.
    pick(9.52, 64, 1.48, .028, -.16, [(.18, .52, -.20), (.62, .96, -1.96)], .052, .40)
    bow(9.55, 50, 4.90, .013, [(0, 0), (.55, .42), (1.8, .78), (3.4, .92), (4.85, .0)], p=-.22, parts=2)

    # --- 5. APPROACHING STORM (10.50-16.00 s): Deep bowed strings, lower anxious call ---
    bow(10.52, 38, 5.75, .028, [(0, 0), (.62, .46), (1.6, .88), (3.2, .74), (4.6, .95), (5.7, .25)],
        [(1.7, 3.8, -.28), (4.2, 5.6, -1.98)], -.08)
    bow(11.35, 45, 4.70, .015, [(0, 0), (1.2, .78), (2.9, .95), (4.6, .0)], [(1.1, 4.2, -.42)], .24, 2)
    pick(11.45, 57, 1.75, .036, -.16, [(.26, .74, 1.20), (.82, 1.38, -.16)], .075, .46)
    pick(13.05, 54, 1.62, .031, -.15, [(.22, .78, -.98)], .058, .60)
    base(14.35, 52, 1.72, .025, .20, .48)

    # --- 6. FIGHT & LOST PADDLE (16.00-25.75 s): Driving low strings, brief hope, dread ---
    bow(16.05, 36, 4.95, .026, [(0, 0), (.85, .90), (2.1, .52), (3.3, 1.0), (4.9, .18)], [(2.8, 4.6, -1.72)], .20)
    bow(16.45, 48, 4.55, .019, [(0, 0), (.80, .70), (2.0, .96), (3.2, .44), (4.4, .12)], [(2.1, 4.0, -2.02)], -.30)
    flute(16.75, 69, 2.95, .034, [(.05, .36, 2.86), (.72, 1.15, 1.90), (1.25, 1.78, -.16), (2.15, 2.80, -2.14)],
          [(0, 0), (.45, .74), (.92, .96), (1.58, .54), (2.18, .82), (2.92, 0)], -.18)
    pick(19.15, 57, 1.35, .033, -.22, [(.12, .48, -1.48)], .042, .70)
    bow(20.15, 34, 4.25, .037, [(0, 0), (.78, .82), (1.9, .96), (3.1, 1.0), (4.2, .04)], [(1.8, 3.9, -1.96)], -.04)
    pick(21.75, 57, 1.25, .032, -.24, [(.18, .52, -1.04)], .040, .64)
    pick(23.08, 53, 1.22, .031, -.26, [(.20, .62, -1.12)], .040, .60)
    # Brief drop just as the paddle slips free at 24.375 s.
    bow(25.25, 38, 5.55, .031, [(0, 0), (.75, .76), (1.9, .98), (3.1, .72), (4.25, .94), (5.2, .65), (5.52, 0)],
        [(1.4, 3.1, -2.25), (3.8, 5.3, -4.05)], .08)
    bow(26.95, 45, 3.85, .021, [(0, 0), (.65, .72), (2.15, .96), (3.15, .78), (3.82, 0)],
        [(1.6, 3.6, -2.5)], -.22, 2)

    # --- 7. DISAPPEARANCE HOLD (31.00-35.00 s): TOTAL MUSICAL SILENCE (enforced by hard gate below) ---

    # --- 8. MOONLIT AFTERMATH (35.00-41.00 s): Opening melody returns quietly — HUMMING PERMANENTLY MISSING ---
    bow(35.85, 45, 5.05, .0085, [(0, 0), (1.45, .86), (2.75, .56), (3.95, .82), (4.95, 0)], p=-.08, parts=2)
    pick(36.75, 69, 2.05, .024, -.14, [(.26, .52, 1.72), (.60, 1.08, -.02), (1.18, 1.65, -1.16)], .048, .36, brush=True)
    pick(38.18, 66, 1.82, .020, -.12, [(.24, .44, .78), (.46, .68, -.04)], .044, .38)
    pick(39.42, 64, 1.68, .018, -.09, [(.34, .74, -.14)], .040, .30)
    # Soft faint breath-only flute ghost above the E4 — NO answering D4, NO human humming.
    flute(39.55, 76, 1.42, .0065, [(.02, .22, -.02), (.56, 1.12, -.16)],
          [(0, 0), (.38, .62), (.78, .28), (1.18, .12), (1.42, 0)], .22)

    # --- 9. THREE KNOCKS & DARKNESS (41.00-44.00 s): TOTAL MUSICAL SILENCE ---
    groups = {
        'plucked_lead': (picks, 2.05, .24, .048, 4700),
        'open_strings': (openw, 2.30, .24, .022, 4120),
        'reed_air': (flutes, 2.25, .30, .068, 4780),
        'wordless': (hums, 3.05, .38, .072, 4180),
        'bowed': (strings, 2.10, .25, .044, 3150),
        'resonance': (halo, 2.75, .42, .062, 3900),
    }
    total = blank()
    t = grid(DUR)
    # Hard silence gates:
    #  - Total silence during 31.000-35.000 s (4.00 s empty-water hold!)
    #  - Total silence during 41.180-44.000 s (three knocks & cut to black!)
    gate_disappear = 1.0 - env(t, 30.65, 30.995) + env(t, 35.02, 35.85)
    gate_disappear = np.clip(gate_disappear, 0.0, 1.0)
    gate_end = env(t, 41.18, 40.75)
    gate = gate_disappear * gate_end
    # Ensure hums are STRICTLY zero everywhere after 9.46 s (humming permanently missing!).
    hum_gate = env(t, 9.46, 9.40)

    for name, (src, dur, mix_g, predelay, bright) in groups.items():
        a = room(src, dur, mix_g, predelay, bright)
        a = hpf(a, 32) * gate
        if name == 'wordless':
            a = a * hum_gate
        a = a.astype('f')
        np.save(D / (name + '.npy'), a)
        print(name, 'peak', round(float(peak(a)), 3), 'rms', round(float(volume(a)), 4), flush=True)
        total += a

    # Double-check hard silence guarantees.
    assert float(np.max(np.abs(total[:, round(31.01 * sr):round(34.99 * sr)]))) < 1e-6
    assert float(np.max(np.abs(total[:, round(41.20 * sr):]))) < 1e-6
    np.save('audio/orchestra.npy', total)
    wav.write('audio/demo.wav', sr, np.int16((total.T / max(.25, peak(total)) * .84) * 32767))
    print('SCORE_6C_OK duration=44.0s samples=', N, flush=True)

if __name__ == '__main__':
    play()
