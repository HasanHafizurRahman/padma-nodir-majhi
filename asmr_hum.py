"""Phase 6C ASMR V3: Intimate, deeply human, emotional Bhatiyali bare humming & organic night ambience.
Zero musical instruments (no plucked strings, flute, bowed strings, or synth pads).

V3 acoustic upgrades over V2 for genuine flesh-and-blood warmth:
  1. Breath-pressure-coupled time-varying Rosenberg/LF glottal source (tighter warm core on
     emotional swells, soft airy open quotient on vulnerable fading tails).
  2. Real 3D closed-lip /m/ vocal-tract acoustics: nasal murmur pole + oral-cavity antiresonance
     (gentle notch at ~720 Hz!) + smooth blend toward warm sighing /oo/ at emotional peaks.
  3. Subtle period-2 vocal-fry / throat-catch kiss on the softest dying sigh tails (D3 = 147 Hz).
  4. Authentic Bhatiyali phrasing: gentle kan grace-note brushes, tender hesitation voice-flip
     above the basket (6.75 s), slow irregular breathing vibrato, and delicate soft-knee warmth.
  5. Flows continuously across the full 44.0 s film with emotional volume swells and drops.
"""
import numpy as np
from scipy import signal as sig

sr = 48000
DUR = 44
N = DUR * sr
tau = np.pi * 2

def _grid(d): return np.arange(round(d * sr)) / sr
def _env(t, a, b):
    x = np.clip((t - a) / (b - a), 0, 1)
    return x * x * (3 - 2 * x)
def _shape(t, pts): return np.interp(t, *np.asarray(pts).T)
def _pitch(m): return 440. * np.exp2((m - 69.) / 12.)
def _phase(f): return tau / sr * np.cumsum(f)
def _bp(x, lo, hi, order=2):
    return sig.sosfilt(sig.butter(order, [lo, hi], btype='bandpass', fs=sr, output='sos'), x)
def _lp(x, hz, order=2):
    return sig.sosfilt(sig.butter(order, hz, btype='lowpass', fs=sr, output='sos'), x)
def _hp(x, hz, order=2):
    return sig.sosfilt(sig.butter(order, hz, btype='highpass', fs=sr, output='sos'), x)
def _pink(rng, n):
    w = rng.normal(size=n)
    b = np.array([0.049922035, -0.095993537, 0.050612699, -0.004408786])
    a = np.array([1.0, -2.494956002, 2.017265875, -0.522189400])
    y = sig.lfilter(b, a, w)
    return y / max(y.std(), 1e-8)
def _drift(rng, t, f):
    t0 = np.arange(int(t[-1] * f) + 4) / f
    raw = np.interp(t, t0, rng.normal(size=t0.size))
    return _lp(raw, max(1.1, f * .62), order=2)
def _resonator(x, hz, bw):
    r = np.exp(-np.pi * bw / sr)
    theta = tau * hz / sr
    return sig.lfilter([1.0 - r], [1.0, -2.0 * r * np.cos(theta), r * r], x)
def _notch(x, hz, q=3.0):
    """Gentle oral-cavity antiresonance (nasal zero) that makes /m/ humming sound human & hollow."""
    b, a = sig.iirnotch(hz, q, fs=sr)
    return sig.lfilter(b, a, x)
def _put(bus, at, x, pan=0.0):
    i = round(at * sr)
    j = min(N, i + len(x))
    a = max(0, i)
    if j > a:
        bus[:, a:j] += np.sqrt(np.array([[1 - pan], [1 + pan]])) * x[(a - i):(j - i)]

def _dynamic_glottal(ph, oq_curve, tp_frac=0.69):
    """Time-varying Rosenberg/LF soft glottal flow driven continuously by breath pressure."""
    u = (ph / tau) % 1.0
    tp = np.clip(oq_curve * tp_frac, 0.15, 0.72)
    tc = np.clip(oq_curve, 0.55, 0.88)
    g = np.zeros_like(u)
    m1 = u < tp
    g[m1] = 0.5 * (1.0 - np.cos(np.pi * u[m1] / tp[m1]))
    m2 = (u >= tp) & (u < tc)
    w2 = (u[m2] - tp[m2]) / np.maximum(tc[m2] - tp[m2], 1e-4)
    g[m2] = np.cos(0.5 * np.pi * w2) ** 1.55
    dg = np.diff(g, prepend=g[0]) * (sr / 185.0)
    dg = _lp(dg, 1720.0, order=2)
    # Subtle period-2 cycle index for gentle throat-catch/fry kiss on dying soft phrases
    cyc = np.floor(ph / tau).astype(np.int64) & 1
    return dg, g, cyc

def _river_space(rng, x):
    """Close, warm boat-side presence blended with mono-compatible darkened Meghna water reflection."""
    tail = 2.8
    t = _grid(tail)
    out = x.copy()
    # Coherent shared core reflection + subtle gentle stereo shimmer so headphones feel spacious
    # while phone mono playback preserves full vocal warmth (no phase cancellation).
    mono_src = 0.5 * (x[0] + x[1])
    base_ir = _bp(rng.normal(size=t.size), 115, 1420, order=2) * np.exp(-t * 5.4 / tail)
    base_ir += .68 * _bp(rng.normal(size=t.size), 125, 620, order=2) * np.exp(-t * 3.5 / tail)
    base_ir *= _env(t, 0.060, 0.16) * _env(t, tail, tail - .35)
    base_ir /= max(np.linalg.norm(base_ir), 1e-8)
    for d, g in [(0.088, .42), (0.205, .26), (0.39, .15), (0.64, .07)]:
        idx = round(d * sr)
        if 0 <= idx < len(base_ir): base_ir[idx] += g
    shared = sig.oaconvolve(mono_src, base_ir, mode='full')[:N] * 0.28
    for ch in (0, 1):
        side_ir = _bp(rng.normal(size=t.size), 180, 1280, order=2) * np.exp(-t * 6.0 / tail)
        side_ir *= _env(t, 0.072, 0.19) * _env(t, tail, tail - .35)
        side_ir /= max(np.linalg.norm(side_ir), 1e-8)
        out[ch] += shared + sig.oaconvolve(x[ch], side_ir, mode='full')[:N] * 0.10
    return out

def _breath(rng, bus, at, dur=0.36, amp=0.0085, pan=0.02, kind='in'):
    """Soft, human, close-mic breath intake or trembling sigh exhale."""
    t = _grid(dur)
    if kind == 'in':
        a = (np.sin(np.pi * np.clip(t / dur, 0, 1)) ** 1.55) * (0.78 + 0.22 * _env(t, 0, dur * .65))
        f1, f2 = 430, 1280
    else:
        a = _env(t, 0, dur * .18) * _env(t, dur, dur * .35)
        f1, f2 = 340, 960
    a *= np.clip(1.0 + .16 * _drift(rng, t, 8.5), 0.55, 1.35)
    p = _pink(rng, t.size)
    x = _resonator(p, f1, 260) * .72 + _resonator(p, f2, 420) * .28
    x = _lp(_hp(x, 190), 2350)
    x = x / max(x.std(), 1e-6) * a * amp
    _put(bus, at, x, pan)

def _soul_hum(rng, bus, at, key, dur, amp, glide, levels, pan=0.03,
              softness=0.25, fry_tail=0.10, kan=None, voice_flip=None,
              cut_tail=False, inhale_lead=0.32, exhale_tail=0.0):
    """V3 deeply expressive, vulnerable Bhatiyali male humming phrase."""
    if inhale_lead > 0:
        _breath(rng, bus, at - inhale_lead, dur=inhale_lead + .06, amp=amp * .145, pan=pan, kind='in')
    t = _grid(dur)
    # 1. Rounded asymmetric Bhatiyali meend bends
    bend = np.zeros_like(t)
    slide_amt = np.zeros_like(t)
    last = 0.0
    for a0, b0, c0 in glide:
        z = _env(t, a0, b0)
        z = z * (0.82 + 0.18 * np.sin(0.5 * np.pi * z))
        bend += (c0 - last) * z
        slide_amt += np.sin(np.pi * z) * min(1.0, abs(c0 - last) * .45)
        last = c0
    # 2. Optional subtle kan (grace-note brush from just above before settling)
    if kan is not None:
        kt, kst = kan
        bend += kst * np.exp(-((t - kt) / 0.055) ** 2)
    # 3. Optional tender voice-flip / emotional breath catch (e.g., pausing above the basket)
    flip_env = np.zeros_like(t)
    if voice_flip is not None:
        flip_env = np.exp(-((t - voice_flip) / 0.095) ** 2)
        bend += 0.24 * flip_env

    # 4. Irregular breathing vibrato + human pitch drift + lazy flat scoop + sighing end droop
    vib_rate = 4.45 + 0.65 * _drift(rng, t, 1.3)
    vib_depth = (0.090 + 0.060 * softness) * _env(t, 0.36, 1.08) * (1.0 - 0.60 * slide_amt)
    vib_depth *= np.clip(0.84 + 0.48 * _drift(rng, t, 1.6), 0.18, 1.38)
    vib = np.sin(_phase(vib_rate) + rng.uniform(0, tau)) * vib_depth
    jitter = 0.042 * _drift(rng, t, 19.0) + 0.058 * _drift(rng, t, 3.1) + 0.026 * _drift(rng, t, 1.1)
    scoop = -0.28 * np.exp(-t * 9.5)
    sigh_drop = 0.0 if cut_tail else -0.20 * _env(t, max(.15, dur - .62), dur)
    freq = _pitch(key + bend + vib + jitter + scoop + sigh_drop)
    ph = _phase(freq)

    # 5. Dynamic breath-coupled envelope & time-varying open quotient (tighter core on swells,
    #    airier whisper on vulnerable beginnings/endings & during emotional voice-flip)
    tail_env = _env(t, dur, dur - (.042 if cut_tail else .40))
    dyn = _shape(t, levels) * _env(t, 0, .22) * tail_env
    dyn *= np.clip(1.0 + 0.052 * _drift(rng, t, 4.2), 0.78, 1.22)
    dyn *= (1.0 - 0.34 * flip_env)
    oq_curve = 0.83 - 0.13 * np.clip(dyn, 0.0, 1.0) + 0.05 * softness + 0.06 * flip_env
    dg, gflow, cyc = _dynamic_glottal(ph, oq_curve, tp_frac=0.69)

    # 6. Shimmer + delicate throat-catch (period-2 vocal fry kiss ONLY on dying soft low tails!)
    shimmer = np.clip(1.0 + 0.058 * _drift(rng, t, 15.0) + 0.032 * _drift(rng, t, 2.8), 0.74, 1.24)
    fry_zone = 0.0 if cut_tail else _env(t, max(.2, dur - .68), max(.35, dur - .12))
    fry_mod = 1.0 - fry_tail * fry_zone * (cyc * 2 - 1) * 0.55

    # 7. Glottal-modulated pink aspiration (real breath lives INSIDE the voice!)
    asp = _bp(_pink(rng, t.size), 260, 1750, order=2)
    asp /= max(asp.std(), 1e-6)
    asp_amt = (0.14 + 0.11 * softness + 0.24 * flip_env + 0.12 * (1.0 - np.clip(dyn, 0.0, 1.0)))
    src = dg * shimmer * fry_mod + asp * asp_amt * (0.26 + 0.74 * np.clip(gflow, 0.0, 1.0))

    # 8. 3D closed-lip /m/ vocal tract WITH oral-cavity nasal zero (~720 Hz notch) blended into warm /oo/
    m_raw = (1.42 * _resonator(src, 242, 84)
             + 0.44 * _resonator(src, 495, 128)
             + 0.18 * _resonator(src, 980, 185))
    m_tract = 0.62 * _notch(m_raw, 720.0, q=2.8) + 0.38 * m_raw
    oo_tract = (1.26 * _resonator(src, 310, 78)
                + 0.58 * _resonator(src, 680, 118)
                + 0.11 * _resonator(src, 1120, 200))
    bloom = np.clip(dyn * (0.30 + 0.48 * softness + 0.25 * flip_env), 0.0, 0.78)
    voice = m_tract * (1.0 - bloom) + oo_tract * bloom

    # 9. Close-mic chest proximity warmth + very gentle analog soft-knee saturation + silky roll-off
    chest = _resonator(src, 168, 105) * 0.52
    voice = _lp(voice + chest, 1240.0 + 190.0 * softness, order=3)
    voice = _hp(voice, 78.0, order=2)
    voice = voice / max(float(np.sqrt(np.mean(voice * voice))), 1e-6)
    voice = np.tanh(voice * 1.18) / np.tanh(1.18)
    _put(bus, at, voice * dyn * amp, pan)

    if exhale_tail > 0 and not cut_tail:
        _breath(rng, bus, at + dur - 0.14, dur=exhale_tail, amp=amp * .10, pan=pan, kind='out')

def _effort_breath(rng, bus, at, dur=0.44, amp=0.013, pan=0.05):
    t = _grid(dur)
    a = np.sin(np.pi * np.clip(t / dur, 0, 1)) ** 1.35 * _env(t, dur, dur * .42)
    n = _lp(_bp(_pink(rng, t.size), 210, 1250), 1450)
    n /= max(n.std(), 1e-6)
    f = _pitch(48.0 - 2.4 * (t / dur) + .14 * _drift(rng, t, 10))
    dg, _, _ = _dynamic_glottal(_phase(f), np.full_like(t, 0.78))
    chest = _lp(_resonator(dg, 230, 120), 620) * .12 * _env(t, 0, .06) * _env(t, dur, dur * .45)
    _put(bus, at, (n * .88 + chest) * a * amp, pan)

def _hull_lap_heartbeat(rng, bus, start, end):
    """Very soft, rhythmic water-against-hull cradle pacing his calm opening hum (zero instruments)."""
    at = start
    while at < end - 0.6:
        d = rng.uniform(0.68, 0.92)
        t = _grid(d)
        env_l = np.sin(np.pi * np.clip(t / d, 0, 1)) ** 1.8 * _env(np.array([at]), end, end - 1.5)[0]
        w = _bp(_pink(rng, t.size), 72, 260, order=2)
        w /= max(w.std(), 1e-6)
        _put(bus, at, w * env_l * rng.uniform(.0055, .0085), rng.uniform(-.22, .22))
        at += rng.uniform(1.05, 1.38)

def _night_wind_sigh(rng, bus, at, dur, center_hz, amp, p0=-.35, p1=.35):
    """Pure nocturnal river wind gently drifting across the stereo sky (A -> F# -> E ghost contour)."""
    t = _grid(dur)
    raw = _pink(rng, t.size)
    w1 = _bp(raw, center_hz * .82, center_hz * 1.22, order=2)
    w2 = _bp(raw, center_hz * 1.38, center_hz * 1.72, order=2) * .22
    y = w1 / max(w1.std(), 1e-6) + w2 / max(w2.std(), 1e-6)
    sway = .70 + .30 * np.sin(tau * (.23 + rng.uniform(.04, .11)) * t + rng.uniform(0, 6))
    env_w = _env(t, 0, dur * .36) * _env(t, dur, dur * .48) * sway * amp
    pan_curve = np.linspace(p0, p1, t.size)
    i = round(at * sr)
    j = min(N, i + len(y))
    a = max(0, i)
    if j > a:
        sl = slice(a - i, j - i)
        bus[0, a:j] += y[sl] * env_w[sl] * np.sqrt(1.0 - pan_curve[sl])
        bus[1, a:j] += y[sl] * env_w[sl] * np.sqrt(1.0 + pan_curve[sl])

def _cricket_bed(rng, bus, start, end):
    pos = start
    for _ in range(15):
        f = rng.uniform(3550, 4750)
        pan = rng.uniform(-0.82, 0.82)
        t0 = pos + rng.uniform(0.0, 0.9)
        while t0 < end - 0.3:
            d = rng.uniform(0.18, 0.42)
            t = _grid(d)
            pulse = np.maximum(0.0, np.sin(tau * rng.uniform(19, 25) * t)) ** 1.9
            tone = np.sin(_phase(np.full_like(t, f * (1.0 + .005 * np.sin(t * 125))))) * pulse
            fade_edge = _env(t, 0, .04) * _env(t, d, d - .07) * _env(np.array([t0]), end, end - 1.8)[0]
            _put(bus, t0, tone * fade_edge * rng.uniform(.0010, .0022), pan)
            t0 += d + rng.uniform(0.32, 1.25)
        pos += rng.uniform(0.1, 0.4)
    for at, pan in [(1.62, -.58), (4.92, .52), (7.18, -.46)]:
        d = 0.28; t = _grid(d)
        mod = (1.0 + .68 * np.sin(tau * 28 * t)) * _env(t, 0, .03) * _env(t, d, d - .12)
        ph = tau * (520 * t - 145 * t * t)
        _put(bus, at, (np.sin(ph) + .42 * np.sin(1.94 * ph)) * mod * .0022, pan)

def _drip_cadence(rng, bus, at, base_hz, pan=0.0, gain=0.0075):
    t = _grid(.095)
    ph = tau * base_hz * (t + t * t * rng.uniform(.42, .85) - .0025 * (1 - np.exp(-90 * t)))
    y = np.sin(ph) * (1 - np.exp(-t / .0004)) * np.exp(-t / .018) * _env(t, .095, .07)
    _put(bus, at, y * gain, pan)

def build_asmr_layers():
    """Returns (hum_voice_stereo, organic_ambience_stereo) as float32 (2, N) arrays."""
    rng = np.random.default_rng(609933)
    hum_bus = np.zeros((2, N), 'f')
    org_bus = np.zeros((2, N), 'f')

    # 1. Opening (0.36-2.94 s): lonely tender A3->F#3->E3->D3 with gentle kan touch & dying sigh catch
    _soul_hum(rng, hum_bus, 0.36, 57, 2.58, 0.058,
              [(.08, .44, .18), (.52, .96, -.04), (1.18, 1.58, -3.02),
               (1.78, 2.14, -5.00), (2.20, 2.52, -7.02)],
              [(0, 0), (.38, .80), (.84, .62), (1.28, .92), (1.84, .56), (2.24, .62), (2.58, 0)],
              pan=0.02, softness=0.30, fry_tail=0.14, kan=(0.48, 0.85), inhale_lead=0.32, exhale_tail=0.22)

    # 2. Fishing (3.18-5.18 s): soft intimate work rhythm with natural breathing pauses
    _soul_hum(rng, hum_bus, 3.18, 50, 0.96, 0.051,
              [(.08, .36, 1.98), (.48, .86, 4.02)],
              [(0, 0), (.28, .82), (.66, .70), (.96, 0)],
              pan=0.02, softness=0.20, fry_tail=0.08, inhale_lead=0.24)
    _soul_hum(rng, hum_bus, 4.38, 52, 0.80, 0.049,
              [(.08, .38, -.02), (.42, .76, -2.02)],
              [(0, 0), (.24, .76), (.54, .58), (.80, 0)],
              pan=0.03, softness=0.32, fry_tail=0.14, inhale_lead=0.22)

    # 3. Compassionate release (5.42-8.46 s): heart-touching peak!
    #    Warm E3->F#3->A3->B3 with a fragile voice-flip right as he pauses above the basket (6.75 s),
    #    then melting gently downward A3->F#3->E3->D3 through release (7.49 s) & paired drips (8.00 s).
    _soul_hum(rng, hum_bus, 5.42, 52, 3.04, 0.064,
              [(.06, .36, 2.00), (.60, 1.04, 5.02), (1.26, 1.62, 6.98),
               (1.80, 2.16, 4.98), (2.26, 2.62, 1.98), (2.68, 3.00, -2.00)],
              [(0, 0), (.34, .72), (.86, .92), (1.36, 1.00), (1.72, .72),
               (2.14, .84), (2.58, .58), (3.04, 0)],
              pan=0.02, softness=0.72, fry_tail=0.16, kan=(1.18, 0.65),
              voice_flip=1.33, inhale_lead=0.32, exhale_tail=0.26)

    # 4. Scatter & warning (8.55-10.55 s): worried dip in volume/pitch as the fish scatter (keeps flowing!).
    _soul_hum(rng, hum_bus, 8.62, 57, 1.92, 0.044,
              [(.06, .34, -.02), (.46, .95, -2.98), (1.15, 1.72, -5.02)],
              [(0, 0), (.24, .76), (.85, .52), (1.38, .66), (1.92, 0)],
              pan=0.03, softness=0.38, fry_tail=0.10, inhale_lead=0.20)

    # 5. Approaching Kalbaishakhi storm (10.75-15.85 s): tense, hushed lower chest murmur beneath wind/thunder.
    _soul_hum(rng, hum_bus, 10.78, 50, 2.38, 0.034,
              [(.12, .56, 1.96), (.85, 1.38, -.02), (1.65, 2.18, -1.02)],
              [(0, 0), (.45, .64), (1.20, .82), (1.85, .48), (2.38, 0)],
              pan=-0.02, softness=0.45, fry_tail=0.12, inhale_lead=0.28)
    _soul_hum(rng, hum_bus, 13.40, 50, 2.42, 0.036,
              [(.10, .48, -.04), (.72, 1.24, 1.98), (1.52, 2.18, -0.02)],
              [(0, 0), (.42, .58), (1.18, .88), (1.92, .46), (2.42, 0)],
              pan=0.02, softness=0.42, fry_tail=0.10, inhale_lead=0.26)

    # 6. Fighting the squall (16.05-25.60 s): swells gently with oar strokes, softens under thunder & lost paddle.
    _soul_hum(rng, hum_bus, 16.08, 52, 2.86, 0.044,
              [(.10, .52, 2.00), (.88, 1.44, 4.96), (1.76, 2.42, 2.02)],
              [(0, 0), (.44, .72), (1.10, .96), (1.92, .58), (2.45, .74), (2.86, 0)],
              pan=0.01, softness=0.35, fry_tail=0.08, kan=(0.82, 0.55), inhale_lead=0.26)
    _soul_hum(rng, hum_bus, 19.16, 54, 2.98, 0.048,
              [(.08, .44, 2.96), (.95, 1.56, -.02), (1.82, 2.54, -2.02)],
              [(0, 0), (.40, .86), (1.02, .52), (1.68, .92), (2.40, .48), (2.98, 0)],
              pan=-0.02, softness=0.40, fry_tail=0.10, inhale_lead=0.24)
    _soul_hum(rng, hum_bus, 22.36, 52, 3.16, 0.040,
              [(.12, .58, -0.02), (.96, 1.58, -2.00), (2.00, 2.82, -2.04)],
              [(0, 0), (.38, .82), (1.12, .48), (1.88, .66), (2.45, .36), (3.16, 0)],
              pan=0.02, softness=0.62, fry_tail=0.16, inhale_lead=0.24)

    # 7. Capsize & wet rope struggle (25.75-30.85 s): vulnerable, breathy whisper swaying around plunge & gasps.
    _soul_hum(rng, hum_bus, 25.80, 50, 2.48, 0.032,
              [(.10, .54, 1.98), (1.02, 1.72, -.02), (1.92, 2.38, -2.04)],
              [(0, 0), (.42, .72), (1.18, .44), (1.86, .58), (2.48, 0)],
              pan=-0.02, softness=0.72, fry_tail=0.18, inhale_lead=0.24)
    _soul_hum(rng, hum_bus, 28.56, 52, 2.26, 0.024,
              [(.14, .68, -.02), (1.12, 1.88, -2.02)],
              [(0, 0), (.48, .54), (1.05, .34), (1.62, .62), (2.26, 0)],
              pan=0.03, softness=0.86, fry_tail=0.16, inhale_lead=0.22)

    # 8. Empty-water hold (31.00-35.00 s): soft distant memory-hum rising and falling over the swells.
    _soul_hum(rng, hum_bus, 31.12, 57, 3.74, 0.026,
              [(.22, .94, -.04), (1.38, 2.18, -3.02), (2.48, 3.36, -5.02)],
              [(0, 0), (.68, .58), (1.58, .86), (2.42, .42), (3.12, .62), (3.74, 0)],
              pan=-0.03, softness=0.88, fry_tail=0.14, inhale_lead=0.30, exhale_tail=0.28)

    # 9. Moonlit aftermath (35.05-40.95 s): tender Bhatiyali melody gently swells back beside the returning fish.
    _soul_hum(rng, hum_bus, 35.10, 57, 2.94, 0.044,
              [(.12, .56, .16), (.72, 1.24, -.04), (1.52, 2.06, -3.02), (2.24, 2.78, -5.02)],
              [(0, 0), (.46, .68), (1.14, .94), (1.88, .56), (2.44, .70), (2.94, 0)],
              pan=0.02, softness=0.70, fry_tail=0.15, kan=(0.64, 0.62), inhale_lead=0.32)
    _soul_hum(rng, hum_bus, 38.22, 54, 2.72, 0.040,
              [(.10, .48, 1.98), (.78, 1.32, -.02), (1.62, 2.28, -2.02), (2.34, 2.66, -4.02)],
              [(0, 0), (.42, .82), (1.06, .60), (1.68, .88), (2.32, .46), (2.72, 0)],
              pan=-0.02, softness=0.78, fry_tail=0.18, inhale_lead=0.28)

    # 10. Three hollow knocks & darkness (41.05-44.00 s): hush gently around knocks (41.58, 41.97, 43.09 s),
    #     then float softly out across the black cut at 43.50 s.
    _soul_hum(rng, hum_bus, 41.12, 52, 2.82, 0.032,
              [(.14, .72, -.02), (1.28, 2.10, -2.02), (2.22, 2.76, -2.06)],
              [(0, 0), (.34, .62), (.68, .30), (1.18, .66), (1.92, .32), (2.48, .44), (2.82, 0)],
              pan=0.00, softness=0.88, fry_tail=0.20, inhale_lead=0.24)

    # Wide, velvety darkened Meghna reflection across the full 44.0 s film (soft EOF micro-fade only).
    hum_bus = _river_space(rng, hum_bus)
    hum_bus = _lp(_hp(hum_bus, 74, order=2), 1440, order=2).astype('f')
    t = np.arange(N, dtype='f') / sr
    hum_bus = (hum_bus * _env(t, 0.0, 0.04) * _env(t, DUR, DUR - 0.14)).astype('f')

    # 5. Organic non-instrumental musical ambience
    _hull_lap_heartbeat(rng, org_bus, 0.0, 9.0)
    _cricket_bed(rng, org_bus, 0.0, 9.2)
    # Soft palm/skin intimacy touching float (1.86 s) & cradling fish (6.84 s)
    _breath(rng, org_bus, 1.82, dur=0.28, amp=0.0045, pan=0.12, kind='out')
    _breath(rng, org_bus, 6.80, dur=0.34, amp=0.0040, pan=0.05, kind='out')
    for at, pan in [(16.52, -.08), (19.24, .10), (21.84, -.06), (23.12, .08)]:
        _effort_breath(rng, org_bus, at, dur=0.44, amp=0.012, pan=pan)
    # Sweeping nocturnal breeze sighs drifting left->right across the vast dark sky (no voice, no instrument!)
    _night_wind_sigh(rng, org_bus, 35.3, 2.55, 220.0, 0.0082, p0=-.58, p1=.18)
    _night_wind_sigh(rng, org_bus, 37.2, 2.25, 185.0, 0.0076, p0=.52, p1=-.20)
    _night_wind_sigh(rng, org_bus, 38.8, 2.15, 165.0, 0.0070, p0=-.40, p1=.38)
    for at, hz, p in [(35.85, 490, -.28), (36.75, 440, .24), (37.90, 392, -.18),
                      (38.86, 533, .16), (39.75, 415, -.22), (40.55, 370, .14)]:
        _drip_cadence(rng, org_bus, at, hz, pan=p, gain=0.0082)

    org_bus = _hp(org_bus, 35, order=2).astype('f')
    return hum_bus, org_bus

if __name__ == '__main__':
    h, o = build_asmr_layers()
    seg = h[0, round(.36 * sr):round(43.8 * sr)]
    f_ax = np.fft.rfftfreq(len(seg), 1 / sr)
    mag = np.abs(np.fft.rfft(seg))
    centroid = float(np.sum(f_ax * mag) / max(np.sum(mag), 1e-12))
    blocks = [round(20 * np.log10(max(1e-9, float(np.sqrt(np.mean(h[:, s*sr:min(N,(s+5)*sr)]**2))))), 1) for s in range(0, 44, 5)]
    print(f'HUM_V3_FULL centroid={centroid:.1f} Hz  peak={np.max(abs(h)):.4f}  5s_blocks_dBFS={blocks}')
