"""Phase 6C ASMR V6: Interactive airy whistle & river-bird call-and-response edition
(zero musical instruments; soft understated human humming tucked warmly underneath).

Features:
  - Lead voice (whistle_asmr):
      * Authentic human lip-whistle with pitch-tracking turbulent air-jet breath noise,
        gentle onset air-puffs, smooth folk portamento & kan grace-note flicks, delayed
        natural vibrato, subtle dynamic 2nd/3rd harmonic sheen, and open-water + opposite-bank
        echoes. Anchored in the sweet melancholic 440-988 Hz register (no shrill sine beeps!).
      * Interactive far-bank river-bird (koel/tern-style) call-and-response answering his
        whistle phrases during calm opening & fishing, searching twice across empty churning
        water during the 4 s hold (31-35 s), and sharing a haunting moonlit duet (35-41 s).
      * Natural wind-whistle gusts that interrupt his phrase at 9.42 s and carry an eerie
        echoing breath across the storm and rogue wave while drowning realism silences him.
  - Supporting hum shadow (hum_asmr): soft, warm, non-competing Bhatiyali chest murmur
    adding intimacy underneath the whistle without overpowering it.
  - Living 3D Meghna soundstage (org_amb): tight deep river swell, rhythmic port/starboard
    hull-laps, sparkling surface ripples, antiphonal night crickets, bank frog duet, wooden
    plank creaks & deck raindrop ticks, kerosene lantern flutter + wet extinguish hiss (28.17 s),
    tern wing swooshes, oar effort breaths, and crystalline moonlit keel drips.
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
    lo = max(20.0, float(lo))
    hi = min(sr * 0.46, max(lo + 40.0, float(hi)))
    return sig.sosfilt(sig.butter(order, [lo, hi], btype='bandpass', fs=sr, output='sos'), x)
def _lp(x, hz, order=2):
    return sig.sosfilt(sig.butter(order, min(sr * 0.46, hz), btype='lowpass', fs=sr, output='sos'), x)
def _hp(x, hz, order=2):
    return sig.sosfilt(sig.butter(order, hz, btype='highpass', fs=sr, output='sos'), x)
def _peak_eq(x, hz, q, db):
    b, a = sig.iirpeak(hz, q, fs=sr)
    y = sig.lfilter(b, a, x)
    return x + (10.0 ** (db / 20.0) - 1.0) * y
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
def _notch(x, hz, q=2.4):
    b, a = sig.iirnotch(hz, q, fs=sr)
    return sig.lfilter(b, a, x)
def _put(bus, at, x, pan=0.0):
    i = round(at * sr)
    j = min(N, i + len(x))
    a = max(0, i)
    if j > a:
        p = np.clip(pan, -0.98, 0.98)
        bus[:, a:j] += np.sqrt(np.array([[1 - p], [1 + p]])) * x[(a - i):(j - i)]
def _put_pan_curve(bus, at, x, p0, p1):
    i = round(at * sr)
    j = min(N, i + len(x))
    a = max(0, i)
    if j > a:
        sl = slice(a - i, j - i)
        pc = np.clip(np.linspace(p0, p1, len(x)), -0.98, 0.98)[sl]
        bus[0, a:j] += x[sl] * np.sqrt(1.0 - pc)
        bus[1, a:j] += x[sl] * np.sqrt(1.0 + pc)

def _dynamic_glottal(ph, oq_curve, tp_frac=0.65):
    u = (ph / tau) % 1.0
    tp = np.clip(oq_curve * tp_frac, 0.16, 0.72)
    tc = np.clip(oq_curve, 0.56, 0.88)
    g = np.zeros_like(u)
    m1 = u < tp
    g[m1] = 0.5 * (1.0 - np.cos(np.pi * u[m1] / tp[m1]))
    m2 = (u >= tp) & (u < tc)
    w2 = (u[m2] - tp[m2]) / np.maximum(tc[m2] - tp[m2], 1e-4)
    g[m2] = np.cos(0.5 * np.pi * w2) ** 1.38
    dg = np.diff(g, prepend=g[0]) * (sr / 185.0)
    dg = _lp(dg, 2600.0, order=2)
    cyc = np.floor(ph / tau).astype(np.int64) & 1
    return dg, g, cyc

def _river_space(rng, x, wet_shared=0.30, wet_side=0.32, tail=3.1):
    """Mono-compatible open-water + distant bank reflection space.
    Antisymmetric side reflections add wide 3D river bloom with zero mono coloration."""
    t = _grid(tail)
    out = x.copy()
    mono_src = 0.5 * (x[0] + x[1])
    base_ir = _bp(rng.normal(size=t.size), 240, 2200, order=2) * np.exp(-t * 4.6 / tail)
    base_ir += .55 * _bp(rng.normal(size=t.size), 280, 920, order=2) * np.exp(-t * 3.2 / tail)
    base_ir *= _env(t, 0.044, 0.12) * _env(t, tail, tail - .34)
    base_ir /= max(np.linalg.norm(base_ir), 1e-8)
    for d, g in [(0.078, .34), (0.185, .24), (0.37, .16), (0.64, .09)]:
        idx = round(d * sr)
        if 0 <= idx < len(base_ir): base_ir[idx] += g
    shared = sig.oaconvolve(mono_src, base_ir, mode='full')[:N] * wet_shared
    side_diff = []
    for ch in (0, 1):
        si = _bp(rng.normal(size=t.size), 340, 3200, order=2) * np.exp(-t * 4.7 / tail)
        si *= _env(t, 0.032 + ch * 0.009, 0.14) * _env(t, tail, tail - .32)
        si /= max(np.linalg.norm(si), 1e-8)
        side_diff.append(sig.oaconvolve(mono_src, si, mode='full')[:N])
    pure_side = 0.5 * (side_diff[0] - side_diff[1]) * wet_side
    out[0] += shared + pure_side
    out[1] += shared - pure_side
    return out

def _breath(rng, bus, at, dur=0.32, amp=0.008, pan=0.02, kind='in'):
    t = _grid(dur)
    if kind == 'in':
        a = (np.sin(np.pi * np.clip(t / dur, 0, 1)) ** 1.5) * (0.78 + 0.22 * _env(t, 0, dur * .65))
        f1, f2 = 620, 2100
    else:
        a = _env(t, 0, dur * .18) * _env(t, dur, dur * .35)
        f1, f2 = 460, 1650
    a *= np.clip(1.0 + .15 * _drift(rng, t, 8.0), 0.55, 1.32)
    p = _pink(rng, t.size)
    x = _resonator(p, f1, 340) * .62 + _resonator(p, f2, 680) * .38
    x = _lp(_hp(x, 260), 4600)
    x = x / max(x.std(), 1e-6) * a * amp
    _put(bus, at, x, pan)

def _human_whistle(rng, bus, at, key, dur, amp, glide, levels, pan=0.04,
                   breathiness=0.22, kan=None, vib_amt=0.095, vib_rate=5.0,
                   inhale_lead=0.22, echo=0.28, echo_delay=0.38, echo_pan=-0.64,
                   cut_drop=False, mist=False):
    """Authentic, velvety human lip-whistle (NOT a sine beep!).
    Combines curved air-column pitch, tracked lip-edge turbulence noise, onset air puff,
    tiny natural harmonic warmth, and soft opposite-bank river echo."""
    if inhale_lead > 0 and not mist:
        _breath(rng, bus, at - inhale_lead, dur=inhale_lead + .04, amp=amp * .18, pan=pan, kind='in')

    t = _grid(dur)
    bend = np.zeros_like(t)
    slide_amt = np.zeros_like(t)
    last = 0.0
    for a0, b0, c0 in glide:
        z = _env(t, a0, b0)
        z = z * (0.78 + 0.22 * np.sin(0.5 * np.pi * z))
        bend += (c0 - last) * z
        slide_amt += np.sin(np.pi * z) * min(1.0, abs(c0 - last) * .45)
        last = c0
    if kan is not None:
        kt, kst = kan
        bend += kst * np.exp(-((t - kt) / 0.052) ** 2)
    # Gust steals his note at 9.42 s: pitch dips breathily flat as it dissolves!
    if cut_drop:
        bend -= 1.35 * _env(t, dur * 0.52, dur)

    vr = vib_rate + 0.55 * _drift(rng, t, 1.3)
    vd = vib_amt * _env(t, 0.26, 0.92) * (1.0 - 0.55 * slide_amt)
    vd *= np.clip(0.82 + 0.44 * _drift(rng, t, 1.6), 0.20, 1.32)
    vib = np.sin(_phase(vr) + rng.uniform(0, tau)) * vd
    drift_p = 0.036 * _drift(rng, t, 14.0) + 0.048 * _drift(rng, t, 2.7) + 0.022 * _drift(rng, t, 0.9)
    scoop = (-0.28 if not mist else -0.14) * np.exp(-t * 10.5)
    sigh_end = -0.22 * _env(t, max(.12, dur - .42), dur)
    midi_c = key + bend + vib + drift_p + scoop + sigh_end
    freq = _pitch(midi_c)
    ph = _phase(freq)

    dyn = _shape(t, levels) * _env(t, 0, .09 if not mist else .28) * _env(t, dur, dur - (.28 if not mist else .45))
    dyn *= np.clip(1.0 + 0.055 * _drift(rng, t, 4.5), 0.78, 1.22)

    # Pure lip-cavity air tone + delicate dynamic 2nd/3rd harmonics (warm & silky, zero buzz)
    harm2 = (0.065 + 0.055 * np.clip(dyn, 0, 1)) * np.sin(2.0 * ph + 0.35)
    harm3 = 0.018 * np.sin(3.0 * ph + 0.9)
    tone = (np.sin(ph) + harm2 + harm3) * dyn

    # Pitch-tracking turbulent lip-jet noise (the unmistakable human magic!)
    # Synthesized via narrowband noise centered smoothly around mean note frequency + high lip chiffon.
    f_med = float(np.median(freq))
    raw_air = _pink(rng, t.size)
    jet_core = _bp(raw_air, f_med * 0.72, f_med * 1.48, order=2)
    jet_core /= max(jet_core.std(), 1e-6)
    jet_chiff = _bp(raw_air, min(1400.0, f_med * 1.65), min(4600.0, f_med * 4.2), order=2)
    jet_chiff /= max(jet_chiff.std(), 1e-6)

    # Breathiness surges gently on phrase attack (chiff!) and dying tail (sigh into air)
    onset_puff = 1.65 * np.exp(-t / 0.055)
    tail_air = 1.35 * _env(t, max(.1, dur - .48), dur)
    if cut_drop:
        tail_air += 2.2 * _env(t, dur * 0.45, dur)
    air_env = np.clip(dyn * 0.72 + 0.16 * _env(t, 0, .06) * _env(t, dur, dur - .24), 0.0, 1.2)
    air_mix = (jet_core * 0.80 + jet_chiff * 0.24) * air_env * (breathiness + 0.11 * (onset_puff + tail_air))

    # Subtle ring-modulated breath halo riding the exact instantaneous note pitch
    mod_air = _lp(_pink(rng, t.size), 145.0, order=2)
    mod_air /= max(mod_air.std(), 1e-6)
    halo = np.sin(ph) * mod_air * dyn * (0.14 + 0.18 * breathiness)

    y = tone * 0.76 + air_mix * 0.46 + halo * 0.26
    y = _hp(y, 260.0, order=2)
    y = _peak_eq(y, 2350.0, 0.85, -1.6)  # velvet smoothness: never shrill!
    y = _lp(y, 4400.0 if not mist else 2450.0, order=2)
    y = y / max(float(np.sqrt(np.mean(y * y))), 1e-6) * dyn * amp

    if mist:
        # Drifting ghost/memory whistle floating across moonlit water
        _put_pan_curve(bus, at, y, pan - 0.18, pan + 0.22)
    else:
        _put(bus, at, y, pan)

    # Interactive far-bank Meghna river echo returning softly from the opposite shore!
    if echo > 0:
        ey = _lp(y, 1780.0, order=2) * echo
        _put(bus, at + echo_delay, ey, echo_pan)
        if echo > 0.24:
            # Second very faint distant ripple reflection back across the channel
            _put(bus, at + echo_delay * 1.92, _lp(ey, 1320.0, order=2) * 0.34, -echo_pan * 0.7)

def _river_bird_call(rng, bus, at, notes, p0, p1, gain=0.042, echo=0.40, echo_delay=0.38):
    """Expressive airy river-bird (koel/nightjar-inspired) phrase answering the boatman across the water.
    `notes`: list of (offset_s, midi_start, midi_end, dur_s, peak_scale)."""
    for off, m0, m1, d, sc in notes:
        t = _grid(d)
        u = _env(t, 0.0, d)
        # Slightly curved liquid syrynx glide + tiny lively tremble
        m = m0 + (m1 - m0) * (u * (0.72 + 0.28 * np.sin(0.5 * np.pi * u)))
        m += 0.08 * np.sin(tau * 6.2 * t) * _env(t, d * 0.22, d * 0.65)
        ph = _phase(_pitch(m))
        tone = np.sin(ph) + 0.14 * np.sin(2.0 * ph + 0.45) + 0.03 * np.sin(3.0 * ph)
        f_mid = float(np.median(_pitch(m)))
        b = _bp(_pink(rng, t.size), f_mid * 0.78, f_mid * 1.65, order=2)
        b /= max(b.std(), 1e-6)
        e = _env(t, 0.0, min(0.11, d * 0.28)) * _env(t, d, d * 0.42)
        sig_b = (tone * 0.80 + b * 0.28) * e
        sig_b = _peak_eq(sig_b, 2400.0, 0.9, -1.8)
        sig_b /= max(float(np.sqrt(np.mean(sig_b * sig_b))), 1e-6)
        sig_b *= e * gain * sc
        _put_pan_curve(bus, at + off, sig_b, p0, p1)
        if echo > 0:
            _put_pan_curve(bus, at + off + echo_delay, _lp(sig_b, 1820.0, order=2) * echo, -p0 * 0.85, -p1 * 0.85)

def _wind_whistle_sweep(rng, bus, at, dur, f0, f1, amp, p0, p1):
    """Natural eerie night-wind whistle sweeping across bamboo gunwales & reeds during the storm."""
    t = _grid(dur)
    f = np.linspace(f0, f1, t.size) + 28.0 * np.sin(tau * 0.42 * t + rng.uniform(0, 6))
    # Narrow evolving resonant breath tracked via two blended bandpass sweeps
    raw = _pink(rng, t.size)
    seg_n = 4
    y = np.zeros_like(t)
    w = np.linspace(0, 1, t.size)
    for k in range(seg_n):
        c = k / (seg_n - 1)
        fc = f0 + (f1 - f0) * c
        wt = np.maximum(0.0, 1.0 - abs(w - c) * (seg_n - 1))
        bk = _bp(raw, fc * 0.88, fc * 1.14, order=3)
        bk /= max(bk.std(), 1e-6)
        y += bk * wt
    # Delicate tonal air sheen so it whispers like a living gust answering the melody
    y += np.sin(_phase(f)) * _lp(_pink(rng, t.size), 95.0) * 0.14
    sway = 0.68 + 0.32 * np.sin(tau * 0.31 * t + rng.uniform(0, 6))
    e = _env(t, 0.0, dur * 0.30) * _env(t, dur, dur * 0.42) * sway * amp
    _put_pan_curve(bus, at, y * e, p0, p1)

def _soft_hum_shadow(rng, bus, at, key, dur, amp, glide, levels, pan=0.0):
    """Whisper-soft warm chest hum tucked beneath the whistle (non-competing intimacy!)."""
    t = _grid(dur)
    bend = np.zeros_like(t)
    last = 0.0
    for a0, b0, c0 in glide:
        bend += (c0 - last) * _env(t, a0, b0)
        last = c0
    vib = np.sin(_phase(np.full_like(t, 4.6)) + rng.uniform(0, tau)) * 0.06 * _env(t, 0.4, 1.1)
    freq = _pitch(key + bend + vib + 0.03 * _drift(rng, t, 3.0))
    dyn = _shape(t, levels) * _env(t, 0, .24) * _env(t, dur, dur - .38)
    dg, gf, _ = _dynamic_glottal(_phase(freq), np.full_like(t, 0.78))
    asp = _bp(_pink(rng, t.size), 420, 2200, order=2)
    asp /= max(asp.std(), 1e-6)
    src = dg * 0.86 + asp * 0.14 * (0.3 + 0.7 * np.clip(gf, 0, 1))
    v = 0.85 * _resonator(src, 270, 130) + 1.35 * _resonator(src, 420, 165) + 0.38 * _resonator(src, 680, 210)
    v = _lp(_hp(v, 115, order=2), 1450, order=2)
    v /= max(float(np.sqrt(np.mean(v * v))), 1e-6)
    _put(bus, at, v * dyn * amp, pan)

def _river_hull_pulse(rng, bus):
    t = np.arange(N, dtype='f') / sr
    # Lean cinema deep river swell (42-92 Hz)
    storm_lift = 0.85 + 1.18 * _env(t, 10.5, 29.0) * (1.0 - 0.72 * _env(t, 30.9, 34.5))
    for lo, hi, amp, rate, ph0 in [(42, 86, 0.0066, 0.17, 0.4), (52, 98, 0.0048, 0.13, 2.2)]:
        raw = _bp(_pink(rng, N), lo, hi, order=2)
        raw /= max(raw.std(), 1e-6)
        sw = 0.65 + 0.35 * np.sin(tau * rate * t + ph0)
        e_s = _env(t, 0, .4) * _env(t, DUR, DUR - .22) * storm_lift * sw * amp
        pc = np.sin(tau * (rate * .65) * t + ph0) * 0.32
        bus[0] += raw * e_s * np.sqrt(1.0 - pc)
        bus[1] += raw * e_s * np.sqrt(1.0 + pc)

    # Rhythmic alternating port/starboard wooden dingi hull-laps
    cur = 0.38; side = -1
    while cur < DUR - 0.45:
        in_storm = 11.0 <= cur <= 30.2
        in_hold = 30.9 <= cur <= 35.2
        in_moon = cur > 35.2
        d = rng.uniform(0.65, 1.05) if in_storm else rng.uniform(0.95, 1.48)
        tt = _grid(d)
        raw = _pink(rng, tt.size)
        lap = _bp(raw, 160, 480, order=2); lap /= max(lap.std(), 1e-6)
        edge = _bp(raw, 520, 1450, order=2); edge /= max(edge.std(), 1e-6)
        el = (1.0 - np.exp(-tt / (0.14 if in_storm else 0.24))) * np.exp(-tt / (d * 0.34)) * _env(tt, d, d * .65)
        gain = 0.0110 if in_storm else (0.0044 if in_hold else (0.0054 if in_moon else 0.0072))
        _put(bus, cur, (lap * 0.78 + edge * 0.32) * el * gain * rng.uniform(0.82, 1.18), side * rng.uniform(0.48, 0.80))
        side *= -1
        cur += rng.uniform(0.82, 1.32) if in_storm else (rng.uniform(1.85, 2.65) if in_hold else rng.uniform(1.42, 2.18))

    # Wide shimmering surface water ripples
    quiet_calm = 1.0 - 0.55 * _env(t, 30.8, 32.0) * (1.0 - 0.45 * _env(t, 35.0, 38.0))
    for p, lo, hi, amp in [(-0.88, 950, 5800, 0.0029), (0.88, 1200, 6800, 0.0027)]:
        hi_w = _bp(_pink(rng, N), lo, hi, order=2); hi_w /= max(hi_w.std(), 1e-6)
        mod = np.clip(0.58 + 0.46 * _drift(rng, t, 2.0), 0.16, 1.35)
        _put(bus, 0.0, hi_w * _env(t, 0, .35) * _env(t, DUR, DUR - .18) * quiet_calm * mod * amp, p)

def _lantern_life(rng, bus):
    end_t = 28.17
    t = _grid(end_t)
    fl = _bp(_pink(rng, t.size), 1150, 4400, order=2); fl /= max(fl.std(), 1e-6)
    flick = np.clip(0.5 + 0.55 * _drift(rng, t, 7.2), 0.08, 1.4)
    fade_env = _env(t, 0, .35) * (1.0 - 0.72 * _env(t, 10.5, 22.0)) * _env(t, end_t, end_t - .08)
    _put(bus, 0.0, fl * flick * fade_env * 0.0022, 0.22)
    for _ in range(30):
        at = rng.uniform(0.15, 22.5); d = rng.uniform(0.006, 0.017); tt = _grid(d)
        pop = _bp(rng.normal(size=tt.size), 2200, 6800) * np.exp(-tt / 0.003); pop /= max(pop.std(), 1e-6)
        _put(bus, at, pop * rng.uniform(0.0018, 0.0038), rng.uniform(0.12, 0.34))
    th = _grid(0.45)
    sizz = _bp(rng.normal(size=th.size), 1400, 7600) * (1 - np.exp(-th / 0.007)) * np.exp(-th / 0.095)
    sizz /= max(sizz.std(), 1e-6)
    _put(bus, 28.16, sizz * 0.016, 0.16)

def _wood_deck_life(rng, bus):
    for at, pan, f0, d, g in [
        (1.58, 0.28, 225, 0.36, 0.0092), (3.32, -0.22, 260, 0.42, 0.0102),
        (6.28, 0.20, 210, 0.40, 0.0080), (11.85, -0.35, 195, 0.55, 0.0095),
        (29.46, 0.18, 240, 0.45, 0.0108),
    ]:
        t = _grid(d)
        fr = f0 * (1.0 + 0.09 * _env(t, 0, d) + 0.015 * np.sin(tau * 18 * t))
        ph = _phase(fr)
        pulse = (0.45 + 0.55 * np.sin(tau * 15.0 * t) ** 2) * _env(t, 0, .06) * _env(t, d, d * .35)
        y = (np.sin(ph) + 0.45 * np.sin(ph * 1.92) + 0.20 * _bp(_pink(rng, t.size), 340, 980)) * pulse
        _put(bus, at, y * g, pan)
    for _ in range(95):
        at = rng.uniform(11.5, 28.0); tt = _grid(0.045); f = rng.uniform(420, 1650)
        tick = (np.sin(tau * f * tt) + 0.35 * np.sin(tau * f * 2.1 * tt)) * (1 - np.exp(-tt / .0004)) * np.exp(-tt / .007)
        g = rng.uniform(0.0022, 0.0056) * (0.65 + 0.65 * _env(np.array([at]), 11.5, 20.5)[0])
        _put(bus, at, tick * g, rng.uniform(-0.88, 0.88))

def _lush_night_chorus(rng, bus):
    for (start, end, gain) in [(0.0, 9.6, 1.0), (35.4, 43.6, 0.68)]:
        n_v = 28 if start == 0.0 else 18
        for k in range(n_v):
            is_left = (k % 2 == 0)
            f = rng.uniform(3300, 4450) if is_left else rng.uniform(4550, 6000)
            pan = rng.uniform(-0.92, -0.35) if is_left else rng.uniform(0.35, 0.92)
            t0 = start + rng.uniform(0.0, 0.85) + (0.0 if is_left else 0.18)
            while t0 < end - 0.25:
                d = rng.uniform(0.16, 0.42); tt = _grid(d)
                pulse = np.maximum(0.0, np.sin(tau * rng.uniform(18, 27) * tt)) ** 1.75
                tone = np.sin(_phase(np.full_like(tt, f * (1.0 + .0045 * np.sin(tt * 120))))) * pulse
                sec_e = _env(np.array([t0]), start, start + .6)[0] * _env(np.array([t0]), end, end - 1.4)[0]
                fe = _env(tt, 0, .032) * _env(tt, d, d - .07) * sec_e
                _put(bus, t0, tone * fe * rng.uniform(0.0014, 0.0030) * gain, pan)
                t0 += d + rng.uniform(0.24, 0.88)
        dur = end - start; tb = _grid(dur)
        reed = _bp(_pink(rng, tb.size), 1150, 4600, order=2); reed /= max(reed.std(), 1e-6)
        sw = 0.55 + 0.45 * np.sin(tau * 0.26 * tb + rng.uniform(0, 6))
        eb = _env(tb, 0, .85) * _env(tb, dur, dur - 1.4) * sw * 0.0024 * gain
        _put_pan_curve(bus, start, reed * eb, -0.82 if start == 0.0 else 0.72, 0.78 if start == 0.0 else -0.72)

    for at, pan, f0 in [
        (0.55, -.74, 465), (1.72, .68, 520), (3.48, -.66, 445), (5.08, .70, 505),
        (7.12, -.58, 475), (8.45, .64, 535), (36.95, -.72, 460), (38.70, .66, 515),
    ]:
        d = 0.30; tt = _grid(d)
        mod = (1.0 + .68 * np.sin(tau * 26 * tt)) * _env(tt, 0, .035) * _env(tt, d, d - .13)
        ph = tau * (f0 * tt - 125 * tt * tt)
        _put(bus, at, (np.sin(ph) + .46 * np.sin(1.94 * ph)) * mod * .0050, pan)

def _tern_wings(rng, bus):
    for at, p0, p1, g in [(36.85, -.82, .25, 0.0058), (38.15, .78, -.32, 0.0054), (39.35, -.68, .58, 0.0048)]:
        for k in range(3):
            d = 0.24; tt = _grid(d)
            sw = _bp(_pink(rng, tt.size), 180, 920, order=2); sw /= max(sw.std(), 1e-6)
            e_w = np.sin(np.pi * np.clip(tt / d, 0, 1)) ** 1.7
            _put_pan_curve(bus, at + k * 0.28, sw * e_w * g, p0 + k * .08 * (p1 - p0), p0 + (k + 1) * .28 * (p1 - p0))

def _effort_breath(rng, bus, at, dur=0.44, amp=0.015, pan=0.05):
    t = _grid(dur)
    a = np.sin(np.pi * np.clip(t / dur, 0, 1)) ** 1.3 * _env(t, dur, dur * .42)
    n = _lp(_bp(_pink(rng, t.size), 280, 1750), 2400); n /= max(n.std(), 1e-6)
    f = _pitch(48.5 - 2.0 * (t / dur) + .12 * _drift(rng, t, 9))
    dg, _, _ = _dynamic_glottal(_phase(f), np.full_like(t, 0.78))
    chest = _lp(_resonator(dg, 260, 130), 780) * .16 * _env(t, 0, .06) * _env(t, dur, dur * .45)
    _put(bus, at, (n * .84 + chest) * a * amp, pan)

def _sparkle_drip(rng, bus, at, base_hz, pan=0.0, gain=0.012):
    t = _grid(.115)
    ph = tau * base_hz * (t + t * t * rng.uniform(.46, .92) - .0025 * (1 - np.exp(-95 * t)))
    y = (np.sin(ph) + .16 * np.sin(2.04 * ph)) * (1 - np.exp(-t / .00035)) * np.exp(-t / .024) * _env(t, .115, .078)
    _put(bus, at, y * gain, pan)

def _night_wind_sigh(rng, bus, at, dur, center_hz, amp, p0=-.65, p1=.65):
    t = _grid(dur); raw = _pink(rng, t.size)
    w1 = _bp(raw, center_hz * .82, center_hz * 1.24, order=2)
    w2 = _bp(raw, center_hz * 1.65, center_hz * 2.35, order=2) * .28
    y = w1 / max(w1.std(), 1e-6) + w2 / max(w2.std(), 1e-6)
    sway = .68 + .32 * np.sin(tau * (.24 + rng.uniform(.04, .10)) * t + rng.uniform(0, 6))
    _put_pan_curve(bus, at, y * _env(t, 0, dur * .34) * _env(t, dur, dur * .48) * sway * amp, p0, p1)

def build_asmr_layers():
    rng = np.random.default_rng(609966)
    whistle_bus = np.zeros((2, N), 'f')
    hum_bus = np.zeros((2, N), 'f')
    org_bus = np.zeros((2, N), 'f')

    # --- ACT I: INTERACTIVE BOATMAN WHISTLE & FAR-BANK BIRD CALL-AND-RESPONSE ---
    # 1. Opening (0.20-2.38 s): gentle Bhatiyali whistle A4(69)->F#4(66)->E4(64)->D4(62) cradling Knock 1 & 2
    _human_whistle(rng, whistle_bus, 0.20, 76, 2.24, 0.044,
                   [(.10, .46, -0.02), (.82, 1.32, -2.98), (1.46, 1.84, -4.98), (1.90, 2.18, -7.00)],
                   [(0, 0), (.24, .76), (.48, .22), (.86, .28), (1.28, .92), (1.76, .66), (2.24, 0)],
                   pan=0.04, breathiness=0.22, kan=(1.10, 0.62), inhale_lead=0.16,
                   echo=0.30, echo_delay=0.40, echo_pan=-0.68)
    # Right-bank bird softly answers his opening whistle! (2.36 s)
    _river_bird_call(rng, whistle_bus, 2.36, [(0.0, 76, 78, 0.36, 0.85), (0.40, 74, 71, 0.44, 0.68)],
                     0.78, 0.56, gain=0.032, echo=0.38, echo_delay=0.36)

    # 2. Net haul & fishing (3.20-5.15 s): cheerful playful whistle riff <-> left-bank bird echo
    _human_whistle(rng, whistle_bus, 3.22, 74, 0.94, 0.042,
                   [(.08, .34, 1.98), (.46, .84, 4.02)],
                   [(0, 0), (.24, .82), (.62, .74), (.94, 0)],
                   pan=0.05, breathiness=0.18, inhale_lead=0.18, echo=0.26, echo_delay=0.36, echo_pan=0.66)
    _river_bird_call(rng, whistle_bus, 4.18, [(0.0, 78, 79, 0.34, 0.90), (0.38, 76, 74, 0.48, 0.72)],
                     -0.78, -0.52, gain=0.034, echo=0.40, echo_delay=0.38)

    # 3. Basket hesitation & releasing the amber fish (5.40-8.28 s) — EMOTIONAL PEAK!
    _human_whistle(rng, whistle_bus, 5.40, 76, 2.86, 0.056,
                   [(.08, .36, 2.00), (.56, .98, 5.02), (1.16, 1.54, 7.00),
                    (1.74, 2.12, 4.98), (2.20, 2.52, 2.00), (2.56, 2.82, -1.98)],
                   [(0, 0), (.32, .78), (.82, .96), (1.30, 1.00), (1.68, .72),
                    (2.08, .82), (2.46, .34), (2.66, .52), (2.86, 0)],
                   pan=0.04, breathiness=0.24, kan=(1.12, 0.65), vib_amt=0.11, inhale_lead=0.24,
                   echo=0.34, echo_delay=0.42, echo_pan=-0.68)
    # Right after the fish splashes free (8.00 s), a tender bird answers his kindness! (8.24 s)
    _river_bird_call(rng, whistle_bus, 8.24, [(0.0, 78, 74, 0.56, 0.95)],
                     -0.76, -0.38, gain=0.036, echo=0.44, echo_delay=0.40)

    # 4. Interrupted mid-phrase by the Kalbaishakhi gust (8.92-9.82 s)!
    _human_whistle(rng, whistle_bus, 8.92, 76, 0.92, 0.038,
                   [(.08, .36, 2.02), (.42, .68, 4.00)],
                   [(0, 0), (.24, .82), (.58, .74), (.92, 0)],
                   pan=0.02, breathiness=0.32, inhale_lead=0.18, cut_drop=True, echo=0.18, echo_pan=0.72)

    # --- ACT II: STORM WIND-WHISTLES, STUBBORN FRAGMENTS & DROWNING REALISM ---
    _wind_whistle_sweep(rng, whistle_bus, 9.40, 2.65, 620, 310, 0.022, -0.78, 0.68)
    _wind_whistle_sweep(rng, whistle_bus, 12.20, 3.10, 380, 720, 0.018, 0.80, -0.62)
    # Short hushed defiant whistles answering thunder & squall
    _human_whistle(rng, whistle_bus, 11.45, 74, 1.55, 0.030,
                   [(.10, .48, 2.00), (.82, 1.32, -.02)],
                   [(0, 0), (.36, .74), (.96, .60), (1.55, 0)],
                   pan=-0.04, breathiness=0.38, inhale_lead=0.20, echo=0.22, echo_pan=0.70)
    _human_whistle(rng, whistle_bus, 14.08, 74, 1.72, 0.032,
                   [(.12, .56, -.02), (.88, 1.48, -2.02)],
                   [(0, 0), (.42, .72), (1.06, .56), (1.72, 0)],
                   pan=0.04, breathiness=0.36, inhale_lead=0.20, echo=0.22, echo_pan=-0.70)

    _wind_whistle_sweep(rng, whistle_bus, 15.80, 3.60, 560, 330, 0.020, -0.82, 0.74)
    _human_whistle(rng, whistle_bus, 16.82, 76, 1.85, 0.036,
                   [(.08, .44, 2.00), (.78, 1.32, 4.98), (1.42, 1.78, 2.02)],
                   [(0, 0), (.38, .82), (.98, .94), (1.52, .58), (1.85, 0)],
                   pan=-0.04, breathiness=0.30, kan=(0.76, 0.48), inhale_lead=0.22, echo=0.22, echo_pan=0.72)
    _wind_whistle_sweep(rng, whistle_bus, 19.80, 3.30, 340, 640, 0.020, 0.78, -0.78)
    _human_whistle(rng, whistle_bus, 19.52, 78, 1.68, 0.035,
                   [(.10, .48, 2.98), (.88, 1.44, -.02)],
                   [(0, 0), (.36, .84), (1.02, .62), (1.68, 0)],
                   pan=0.04, breathiness=0.34, inhale_lead=0.20, echo=0.20, echo_pan=-0.70)
    _human_whistle(rng, whistle_bus, 22.58, 76, 1.62, 0.030,
                   [(.12, .56, -.02), (.92, 1.44, -2.02)],
                   [(0, 0), (.38, .78), (1.02, .48), (1.62, 0)],
                   pan=-0.02, breathiness=0.40, inhale_lead=0.18, echo=0.18, echo_pan=0.68)

    # Fragile pre-capsize whistle fades before the lantern dies (28.17 s) & plunge (28.375 s)
    _human_whistle(rng, whistle_bus, 25.92, 74, 2.15, 0.028,
                   [(.14, .68, 1.98), (1.08, 1.72, -.02), (1.76, 2.08, -2.04)],
                   [(0, 0), (.46, .74), (1.16, .48), (1.74, .56), (2.15, 0)],
                   pan=0.02, breathiness=0.48, cut_drop=True, inhale_lead=0.18, echo=0.22, echo_pan=-0.72)
    # Storm wind-whistle cries overhead during capsize, rope snap & massive rogue wave (28.3-31.0 s)
    _wind_whistle_sweep(rng, whistle_bus, 28.18, 2.95, 760, 290, 0.026, 0.72, -0.78)

    # --- ACT III: 4.0 s EMPTY-WATER HOLD (31.0-35.0 s) — BIRDS SEARCH FOR HIM, NOBODY ANSWERS ---
    _river_bird_call(rng, whistle_bus, 31.48, [(0.0, 74, 79, 0.52, 0.90), (0.62, 78, 76, 0.44, 0.72)],
                     -0.78, -0.45, gain=0.032, echo=0.44, echo_delay=0.44)
    _river_bird_call(rng, whistle_bus, 33.24, [(0.0, 74, 71, 0.58, 0.80)],
                     0.78, 0.44, gain=0.028, echo=0.42, echo_delay=0.42)

    # --- ACT IV: MOONLIT AFTERMATH DUET (35.0-41.0 s) — GOOSEBUMPS CALL-AND-RESPONSE ---
    # 1. Left-bank bird calls softly (35.24 s)
    _river_bird_call(rng, whistle_bus, 35.24, [(0.0, 76, 78, 0.42, 0.86), (0.48, 78, 74, 0.52, 0.82)],
                     -0.80, -0.36, gain=0.038, echo=0.42, echo_delay=0.42)
    # 2. Silky distant mist-memory whistle answers tenderly over silver water (36.32 s)
    _human_whistle(rng, whistle_bus, 36.32, 81, 1.56, 0.036,
                   [(.14, .48, -3.02), (.68, 1.08, -5.00), (1.16, 1.48, -7.02)],
                   [(0, 0), (.38, .86), (.96, .72), (1.56, 0)],
                   pan=-0.10, breathiness=0.40, vib_amt=0.08, mist=True,
                   echo=0.38, echo_delay=0.44, echo_pan=0.72)
    # 3. Right-bank bird replies right as the amber fish arrives beneath the rope (37.88 s)!
    _river_bird_call(rng, whistle_bus, 37.88, [(0.0, 76, 78, 0.38, 0.90), (0.44, 78, 74, 0.54, 0.78)],
                     0.80, 0.30, gain=0.040, echo=0.44, echo_delay=0.40)
    # 4. Mist-memory whistle lingers with aching longing (38.94 s)
    _human_whistle(rng, whistle_bus, 38.94, 78, 1.48, 0.034,
                   [(.12, .48, -2.02), (.72, 1.18, -4.02)],
                   [(0, 0), (.36, .82), (.92, .68), (1.48, 0)],
                   pan=0.12, breathiness=0.42, vib_amt=0.08, mist=True,
                   echo=0.40, echo_delay=0.44, echo_pan=-0.72)
    # 5. Final tiny far-left bird echo closing the moonlit sky (40.16 s)
    _river_bird_call(rng, whistle_bus, 40.16, [(0.0, 74, 76, 0.34, 0.72), (0.38, 76, 74, 0.42, 0.62)],
                     -0.84, -0.55, gain=0.028, echo=0.36, echo_delay=0.42)

    # --- ACT V: THREE HOLLOW KNOCKS & UNFINISHED QUESTION (41.0-44.0 s) ---
    # Knock (41.58 s). Knock (41.96 s). Pause... fragile rising mist-whistle question... Third Knock (43.08 s)!
    _human_whistle(rng, whistle_bus, 42.20, 74, 0.84, 0.026,
                   [(.14, .68, 2.02)],
                   [(0, 0), (.32, .80), (.66, .48), (.84, 0)],
                   pan=0.00, breathiness=0.52, vib_amt=0.06, mist=True,
                   echo=0.36, echo_delay=0.44, echo_pan=-0.68)

    whistle_bus = _river_space(rng, whistle_bus, wet_shared=0.30, wet_side=0.36, tail=3.1)
    whistle_bus = _lp(_hp(whistle_bus, 240, order=2), 4800, order=2).astype('f')
    t = np.arange(N, dtype='f') / sr
    whistle_bus = (whistle_bus * _env(t, 0.0, 0.04) * _env(t, DUR, DUR - 0.14)).astype('f')

    # --- SOFT SUPPORTING HUM SHADOW (deliberately quiet & warm underneath, never competing!) ---
    for at, key, d, amp, gl, lv in [
        (0.24, 50, 2.35, 0.014, [(.2, 1.0, 0), (1.3, 2.1, -2)], [(0, 0), (.7, .8), (1.7, .6), (2.35, 0)]),
        (5.48, 50, 2.85, 0.018, [(.2, 1.0, 2), (1.4, 2.4, 0)], [(0, 0), (.8, .9), (2.0, .7), (2.85, 0)]),
        (16.80, 50, 2.60, 0.012, [(.2, 1.0, 2), (1.5, 2.3, 0)], [(0, 0), (.7, .8), (1.9, .6), (2.60, 0)]),
        (36.30, 50, 3.85, 0.014, [(.3, 1.4, -2), (2.1, 3.2, -5)], [(0, 0), (.9, .8), (2.6, .6), (3.85, 0)]),
    ]:
        _soft_hum_shadow(rng, hum_bus, at, key, d, amp, gl, lv, pan=0.0)
    hum_bus = _river_space(rng, hum_bus, wet_shared=0.22, wet_side=0.18, tail=2.4)
    hum_bus = (hum_bus * _env(t, 0.0, 0.04) * _env(t, DUR, DUR - 0.14)).astype('f')

    # --- LIVING 3D MEGHNA SOUNDSCAPE (Zero Instruments!) ---
    _river_hull_pulse(rng, org_bus)
    _lantern_life(rng, org_bus)
    _wood_deck_life(rng, org_bus)
    _lush_night_chorus(rng, org_bus)
    _tern_wings(rng, org_bus)

    _breath(rng, org_bus, 1.82, dur=0.28, amp=0.0062, pan=0.16, kind='out')
    _breath(rng, org_bus, 6.80, dur=0.34, amp=0.0056, pan=0.06, kind='out')
    for at in np.linspace(3.15, 5.15, 22):
        _sparkle_drip(rng, org_bus, float(at + rng.uniform(-.04, .04)), float(rng.uniform(860, 2200)),
                      pan=float(rng.uniform(-.52, .58)), gain=float(rng.uniform(.0055, .0115)))
    for at, hz, p in [(8.03, 1240, .36), (8.16, 1680, .44), (8.31, 980, .28)]:
        _sparkle_drip(rng, org_bus, at, hz, pan=p, gain=0.014)
    for at, pan in [(16.52, -.12), (19.24, .14), (21.84, -.10), (23.12, .12)]:
        _effort_breath(rng, org_bus, at, dur=0.44, amp=0.015, pan=pan)
    _night_wind_sigh(rng, org_bus, 35.3, 2.55, 360.0, 0.0058, p0=-.80, p1=.30)
    _night_wind_sigh(rng, org_bus, 37.2, 2.25, 310.0, 0.0052, p0=.76, p1=-.32)
    _night_wind_sigh(rng, org_bus, 38.8, 2.15, 270.0, 0.0046, p0=-.58, p1=.58)
    for at, hz, p in [(35.42, 1120, -.52), (35.95, 840, .48), (36.82, 1340, -.30),
                      (37.90, 920, .38), (38.86, 1180, .24), (39.80, 760, -.42), (40.62, 1020, .32)]:
        _sparkle_drip(rng, org_bus, at, hz, pan=p, gain=0.0115)

    org_bus = _hp(org_bus, 38, order=2).astype('f')
    return whistle_bus, hum_bus, org_bus

if __name__ == '__main__':
    w, h, o = build_asmr_layers()
    print('ASMR_V6_OK whistle_pk=', round(float(np.max(abs(w))), 4),
          'hum_pk=', round(float(np.max(abs(h))), 4), 'org_pk=', round(float(np.max(abs(o))), 4))
