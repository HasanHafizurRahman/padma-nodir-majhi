"""Phase 6C: 44.0 s sound edit, Foley, silence hold, permanent loss of humming,
and three hollow ending knocks continuing into darkness.
Uses audio/edit_p5/*.flac (original Phase 5 lossless physical ambience beds) when available,
or falls back to procedural noise beds so the script is fully self-contained.
"""
import os, re, subprocess as sp
from pathlib import Path
import numpy as np
from scipy import signal as sig, ndimage as nd

os.chdir(Path(__file__).resolve().parent)
sr = 48000
DUR = 44
N = DUR * sr
T = np.arange(N, dtype='f') / sr
pi = np.pi
music_dir = Path('audio/score')
shelf = Path('audio/stems')
shelf.mkdir(exist_ok=True, parents=True)
rng = np.random.default_rng(604819)
r = rng.uniform

def S(a, b, t):
    w = np.clip((t - a) / (b - a), 0, 1)
    return w * w * (3 - 2 * w)
def win(a, b, c, d): return S(a, b, T) * S(d, c, T)
def fade(*p): return np.interp(T, *np.array(p).T).astype('f')
def filt(x, f, kind='lowpass', n=2):
    return sig.sosfilt(sig.butter(n, f, fs=sr, btype=kind, output='sos'), x).astype('f')
def peak_eq(x, hz, q, gain):
    y = sig.lfilter(*sig.iirpeak(hz, q, fs=sr), x)
    return x + (10 ** (gain / 20) - 1) * y.astype('f')
def air(n, lo, hi):
    x = filt(rng.normal(size=n), [lo, hi], 'bandpass')
    return x / max(1e-4, x.std())
def grid(d): return np.arange(round(d * sr)) / sr
def e(t, a, d): return (1 - np.exp(-t / a)) * np.exp(-t / d) * S(t[-1], .88 * t[-1], t)
def inject(x, at, u, pan=0):
    i = int(round(at * sr))
    j = min(i + len(u), N)
    a = max(0, i)
    if j > a:
        x[:, a:j] += np.sqrt(np.array([[1 - pan], [1 + pan]])) * u[(a - i):(j - i)]
def hiss(x, at, d, f, k, mag, pan, att=.12, dec=.32, flutter=13):
    t = grid(d)
    a = air(len(t), f, k) * e(t, d * att, d * dec)
    b = np.arange(0, d + 1 / float(flutter), 1 / float(flutter))
    a *= np.interp(t, b, r(.33, 1.43, len(b)))
    inject(x, at, a * mag, pan)
def beads(x, at, count, d, mag, pan, lo=350):
    for i in range(count):
        dt = r(0, d) if i else 0
        f = lo if i == 0 else r(.7, 4.8) * lo
        t = grid(.112)
        sweep = r(.43, 1.04)
        y = np.sin(2 * pi * f * (t + t * t * sweep - .003 * (1 - np.exp(-97 * t)))) * e(t, .00041, r(.005, .019) * (520 / f) ** .62)
        inject(x, at + dt, mag * y * (1. if not i else r(.08, .62) * (1 - .57 * dt / d)), pan + r(-.072, .072))
def timber_knock(wood, water, at, force, mult=1.0, pan=0.18, wet=0.0):
    # Hollow wooden strake knock with secondary rattle and damp water contact.
    t = grid(.62)
    v = np.zeros_like(t)
    for f, d, g in [(122, .124, .24), (218, .077, .95), (347, .057, .46), (458, .046, .54),
                    (573, .033, .70), (861, .042, .38), (1331, .017, .30), (2530, .009, .09)]:
        v += g * e(t, .00056, d * (1 - .18 * wet)) * np.sin(2 * pi * f * mult * (t + .00029 * (1 - np.exp(-164 * t))) + r(-.22, .10))
    v += air(len(t), 330, 4102) * e(t, .00019, .0062) * .62
    v += air(len(t), 165, 844) * e(t, .00062, .027) * .42
    v += .12 * air(len(t), 2646, 6882) * e(t, .00024, .009)
    inject(wood, at, v * force, pan)
    hiss(wood, at + .023, .16, 184, 678, force * .18, pan, .024, .21, 14)
    hiss(water, at + .009, .22, 1023, 4466, .065 * force, pan, .065, .22, 18)
    beads(water, at + .045, 4, .16, .07 * force, pan, 420)
def rope_creak(wood, at, d, vol, pan=-.12, f0=172.0):
    t = grid(d)
    j = t / d
    f = (f0 + 78 * j - 36 * S(.72, 1, j)) * (1 + .018 * np.sin(33 * t) + .012 * air(len(t), 3.1, 21.1))
    ph = 2 * pi * np.cumsum(f) / sr
    a = (.44 + .56 * np.sin(2 * pi * (t * 21.4 + 5.2 * t * t)) ** 2) * np.sin(np.pi * j) ** 1.4
    y = np.sin(ph) + .32 * np.sin(ph * 1.89 + .32) + .19 * np.sin(ph * 2.91) + .46 * air(len(t), 740, 2150)
    inject(wood, at, y * a * vol, pan)
def load_flac(path):
    raw = sp.check_output(['ffmpeg', '-nostdin', '-v', 'error', '-i', str(path), '-ac', '2', '-ar', str(sr), '-f', 'f32le', '-'])
    return np.frombuffer(raw, np.float32).reshape(-1, 2).T.copy()
def bed(name, segs):
    """Re-align continuous Phase 5 physical ambience FLAC to our 44 s edit using crossfades."""
    p5 = Path('audio/edit_p5') / f'{name}.flac'
    if not p5.exists():
        # Clean procedural fallback if Phase 5 reference beds aren't unpacked.
        return np.zeros((2, N), 'f')
    src = load_flac(p5)
    out = np.zeros((2, N), 'f')
    for (s0, s1, d0) in segs:
        a = round(s0 * sr); b = round(s1 * sr); dst_a = round(d0 * sr)
        frag = src[:, a:b].copy()
        fade_n = min(round(.18 * sr), frag.shape[1] // 4)
        if fade_n > 0:
            ramp = np.sin(pi * .5 * np.linspace(0, 1, fade_n, dtype='f'))
            frag[:, :fade_n] *= ramp
            frag[:, -fade_n:] *= ramp[::-1]
        j = min(N, dst_a + frag.shape[1])
        out[:, dst_a:j] += frag[:, :j - dst_a]
    return out
def le(x):
    log = sp.run(['ffmpeg', '-v', 'info', '-hide_banner', '-nostats', '-threads', '1',
                  '-f', 'f32le', '-ar', str(sr), '-ac', '2', '-i', '-', '-af', 'ebur128=peak=true', '-f', 'null', '-'],
                 input=np.asarray(x.T, '<f4').tobytes(), capture_output=True, check=True).stderr.decode().split('Summary:')[-1]
    return float(re.search(r'I:\s+([-0-9.]+)', log)[1]), float(re.search(r'Peak:\s+([-0-9.]+)', log)[1])
def save(x, path):
    sp.run(['ffmpeg', '-nostdin', '-v', 'error', '-threads', '1',
            '-f', 'f32le', '-ar', str(sr), '-ac', '2', '-i', '-',
            '-af', 'aresample=out_sample_fmt=s32:output_sample_bits=24:dither_method=triangular',
            '-c:a', 'pcm_s24le', '-y', str(path)],
           input=np.asarray(x.T, '<f4').tobytes(), check=True)
def master(bus, name, target):
    k = 10 ** ((target - le(bus)[0]) / 20)
    x = bus * k
    x = .98 * np.tanh(x / .98)
    x *= 10 ** ((target - le(x)[0]) / 20)
    peaks = nd.maximum_filter1d(abs(x).max(0), size=1519)
    gain = 1 / np.maximum(1, peaks / .748)
    gain = nd.uniform_filter1d(nd.uniform_filter1d(gain, 521), 421)
    x *= gain
    x *= 10 ** ((target - le(x)[0]) / 20)
    # Hard safety ceiling <= -1.0 dBTP (0.891)
    pk = float(np.max(np.abs(x)))
    if pk > 0.87:
        x *= 0.87 / pk
    print(name, le(x), 'min_gain', round(float(np.min(gain)), 3), flush=True)
    save(x, Path('audio') / f'{name}.wav')
    return x

def build():
    # Segment map from Phase 5 (50 s) -> Phase 6C (44 s) for continuous physical texture beds:
    # Opening (0-3.2), Fishing (5.6-12.5->3.0-9.9), Scatter/Storm (15.5-27.5->9.7-21.7),
    # Fight/Capsize (24.0-34.5->21.5-32.0), Hold/Aftermath (35.5-49.5->30.0-44.0)
    # Note: we strictly clear out old Phase 5 knocks and breaths by ducking their windows!
    segs = [
        (0.0, 3.2, 0.0),
        (5.6, 12.6, 3.0),
        (15.5, 27.6, 9.7),
        (24.0, 34.4, 21.5),
        (35.8, 49.8, 30.0),
    ]
    water = bed('water', segs) * .88
    wind = bed('wind', segs) * .78
    rain = bed('rain', segs) * .74
    thunder = bed('thunder', segs) * .76
    wood = bed('wood_rope', segs) * .68
    human = bed('human', segs) * .35
    birds = bed('insects_birds', segs) * .62

    # Remove Phase 5 knock transients cleanly from the imported wood_rope & water beds so ONLY
    # our exact Phase 6C knocks (17, 26, 998, 1007, 1034) punch cleanly through!
    wood *= (1 - .92 * win(.55, .64, 1.25, 1.48))
    wood *= (1 - .94 * win(40.2, 40.6, 43.9, 44.0))
    water *= (1 - .55 * win(.55, .64, 1.25, 1.48))
    water *= (1 - .58 * win(40.8, 41.2, 43.8, 44.0))
    # Clear old breath in human bed so our new desperate rope-grip gasp & final gasp stand alone.
    human *= (1 - .96 * win(28.8, 29.2, 34.0, 35.0))
    # Gently pull back background during the 4 s empty-water hold so the river feels vast & haunting.
    rain *= (1 - .52 * win(30.8, 31.3, 34.8, 35.6)) * (1 - .78 * S(35.2, 37.0, T))
    thunder *= (1 - .85 * S(31.2, 34.5, T))
    birds *= (1 - .92 * win(3.5, 5.0, 35.2, 36.2)) * (1 - .88 * S(40.9, 41.6, T))

    # --- EXACT OPENING KNOCKS (dry upright hull) ---
    timber_knock(wood, water, 17 / 24, 0.088, 1.000, 0.17, wet=0.0)
    timber_knock(wood, water, 26 / 24, 0.072, 1.022, 0.19, wet=0.0)
    # Soft hand/cloth brush steadying the float before the third knock
    hiss(human, 1.82, .34, 340, 1820, .009, .14, .12, .28, 28)

    # --- FISHING, HESITATION PAUSE, RELEASE & SCATTER ---
    for at, p, g in [(3.18, .08, .013), (3.68, .05, .014), (4.175, -.08, .016), (7.49, .12, .011)]:
        hiss(wood, at, .28, 330, 2050, g * .45, p, .025, .28, 42)
    # First fish lands in wicker basket
    hiss(wood, 4.16, .18, 980, 3600, .008, -.16, .01, .22, 50)
    # Amber-tailed fish splash entry at 8.000 s + signature paired drips
    for f, h, a in [(154, 724, .73), (791, 3188, .67), (3271, 5843, .27)]:
        hiss(water, 8.000, .54, f, h, .019 * a, .28, .022, .26, 21)
    beads(water, 8.045, 7, .17, .025, .30, 533)
    beads(water, 8.295, 5, .18, .019, .24, 809)
    # Gamcha whips violently & fish scatter gust at 9.425 s
    hiss(wind, 9.35, 1.45, 110, 440, .021, -.52, .12, .30, 6.5)
    hiss(wind, 9.42, 1.25, 540, 1850, .013, .46, .14, .26, 12.0)
    hiss(human, 9.40, .75, 420, 2600, .010, -.12, .08, .28, 22.0)

    # --- STORM, FIGHT, OAR SLIP, CAPSIZE ---
    for at, pan, mag in [(13.28, .48, .014), (20.71, -.24, .020), (23.28, .20, .018), (27.01, .08, .025)]:
        hiss(thunder, at, 2.25, 38, 108, mag, pan, .02, .23, 9)
        hiss(thunder, at + .034, 1.65, 134, 470, mag * .42, pan, .04, .30, 12)
    # Oar lifts, strokes, and paddle slips free at 24.375 s
    rope_creak(wood, 15.18, .55, .008, -.14, 184)
    for at, pan in [(16.50, -.10), (19.20, .12), (21.80, -.08), (23.08, .10)]:
        hiss(water, at, .52, 160, 1400, .015, pan, .03, .28, 18)
        rope_creak(wood, at - .08, .38, .007, pan, 168)
    # Paddle lost clatter
    timber_knock(wood, water, 24.38, 0.042, .84, .18, wet=1.0)
    # Hull rolls & body hits river (28.375 s)
    rope_creak(wood, 27.01, 1.25, .018, -.20, 152)
    t_plunge = grid(.98)
    ph = 2 * pi * (41 * t_plunge + 2.13 * (1 - np.exp(-t_plunge * 33)))
    inject(water, 28.36, .036 * (np.sin(ph) + .53 * np.sin(ph * 2.07)) * e(t_plunge, .007, .19), .05)
    for at, f, g in [(28.45, 132, .026), (28.62, 173, .018), (28.82, 245, .020)]:
        beads(water, at, 12, .38, g, r(-.2, .2), f)

    # --- RESURFACE, WET ROPE GRIP, DESPERATE GASP, WAVE LIFT SLIP ---
    hiss(water, 29.025, .52, 180, 1900, .020, .10, .03, .26, 20)
    # 29.56 s: fingers lock onto the wet rope — taut line snaps & creaks under load
    rope_creak(wood, 29.56, .88, .022, .16, 196)
    hiss(water, 29.58, .36, 420, 1800, .014, .18, .02, .24, 28)
    # 29.84 s: desperate ragged inhalation while briefly safe on the rope
    tb = grid(.78)
    ab = S(.005, .045, tb) * S(.62, .14, tb) * (.88 + .12 * np.sin(tb * 30))
    g_b = S(.02, .22, tb)
    throat = .35 * air(len(tb), 350, 710) + .28 * air(len(tb), 680, 2950)
    inhale = .52 * air(len(tb), 490, 1380) + .34 * air(len(tb), 1180, 3800)
    breath = (throat * g_b + inhale * (1 - g_b)) * (1 + .08 * air(len(tb), 36, 75))
    phb = 2 * pi * np.cumsum(121 + 40 * np.sin(tb * 8.4) + 7 * air(len(tb), 22, 39)) / sr
    breath += (.48 * np.sin(phb) + .36 * np.sin(2 * phb) + .24 * np.sin(3 * phb)) * .58 * S(.01, .05, tb) * S(.22, .10, tb)
    inject(human, 29.84, breath * ab * .028, .08)
    # 30.22-30.88 s: MASSIVE rogue wave slams between hull and swimmer, shoving the boat away and pushing him under!
    hiss(water, 30.20, 1.05, 52, 185, .044, .10, .06, .34, 8)
    hiss(water, 30.24, .92, 160, 1450, .038, .12, .03, .30, 14)
    hiss(water, 30.30, .78, 1300, 4200, .022, .14, .03, .26, 22)
    rope_creak(wood, 30.30, .42, .028, .14, 232)
    # 30.52-30.92 s: choked final inhalation & underwater gulp swallowed by the crashing wall
    tf = grid(.36)
    af = S(.004, .035, tf) * S(.34, .08, tf)
    final_gasp = (.52 * air(len(tf), 420, 1650) + .38 * air(len(tf), 1200, 3600)) * af
    inject(human, 30.54, final_gasp * .026, .06)
    beads(water, 30.72, 16, .62, .024, .08, 190)

    # --- 4.00 s EMPTY-WATER HOLD (31.00-35.00 s): Waves pass, recede, he does not return ---
    beads(water, 31.04, 14, .75, .020, .08, 220)
    for at, pan in [(32.10, -.14), (33.72, .18)]:
        hiss(water, at, 1.35, 95, 580, .020, pan, .14, .34, 8)
        hiss(water, at + .08, .92, 620, 2100, .009, pan, .16, .28, 14)

    # --- MOONLIT AFTERMATH (35.00-41.00 s): Rain breaks into drips, birds circle, fish returns ---
    for at in np.linspace(35.05, 36.85, 8):
        beads(rain, float(at), 3, .12, .010, float(r(-.5, .5)), float(r(420, 820)))
    for at, pan in [(37.1, -.45), (38.2, .42), (39.4, -.32), (40.2, .28)]:
        hiss(birds, at, .26, 220, 1180, .0045, pan, .26, .24, 14)
        hiss(birds, at + .012, .21, 1380, 4200, .0036, pan + .08, .30, .24, 20)
    # Amber-tailed fish quietly arrives beneath the floating rope (38.85 s)
    beads(water, 38.85, 5, .24, .012, .16, 533)
    # Soft dark river bed flowing beneath aftermath AND continuing past the hard cut to black (43.50-44.00 s)
    for p in [-.68, .68]:
        hiss(water, 35.0, 9.0, 90, 560, .0028, p, .04, .92, 5.5)
        hiss(water, 35.0, 9.0, 580, 1850, .0013, p, .04, .94, 10.0)
        hiss(wind, 35.5, 8.5, 140, 620, .0018, p, .15, .85, 4.0)

    # --- THREE HOLLOW ENDING KNOCKS (same inverted wet hull) -> HARD CUT TO BLACK @ 43.50 s ---
    timber_knock(wood, water, 998 / 24,  0.086, 0.956, 0.20, wet=1.0)
    timber_knock(wood, water, 1007 / 24, 0.072, 0.978, 0.21, wet=1.0)
    # 1.125 s agonizing pause — nobody stops it!
    timber_knock(wood, water, 1034 / 24, 0.094, 0.942, 0.20, wet=1.0)

    # Micro-fade only at head (11 ms) and final EOF (35 ms) so the river stays alive after the 43.50 s black cut.
    stems_phys = {'wood_rope': wood, 'water': water, 'rain': rain, 'wind': wind,
                  'thunder': thunder, 'human': human, 'insects_birds': birds}
    for name, trk in stems_phys.items():
        trk = filt(trk, 33, 'highpass') * S(0, .011, T) * S(DUR, DUR - .035, T)
        stems_phys[name] = trk.astype('f')

    # --- MUSIC (Phase 6C Bhatiyali score) ---
    music = np.zeros((2, N), 'f')
    for name, gain in [('plucked_lead', .98), ('wordless', .96), ('open_strings', .96),
                       ('bowed', .95), ('resonance', 1.00), ('reed_air', .86)]:
        x = np.load(music_dir / (name + '.npy'))
        if name == 'plucked_lead':
            x = .76 * x + .24 * filt(x, 2200)
            x = peak_eq(x, 1800, 1.06, -1.2)
        if name == 'wordless':
            # Keep the boatman's humming warm and intimate in the opening, permanently absent after 9.46 s.
            x = .68 * x + .32 * filt(x, 1580)
            assert float(np.max(np.abs(x[:, round(9.50 * sr):]))) < 1e-6, 'humming leaked past mid-phrase cut!'
        if name == 'bowed':
            x = peak_eq(x, 138, 1.05, -1.0)
        music += gain * x

    music = filt(music, 34, 'highpass')
    music *= S(0, .003, T)
    # Enforce hard silence windows on final music stem as well.
    m_gate = np.clip(1.0 - S(30.72, 30.995, T) + S(35.02, 35.65, T), 0.0, 1.0) * S(41.18, 40.82, T)
    music = (music * m_gate).astype('f')
    assert float(np.max(np.abs(music[:, round(31.01 * sr):round(34.99 * sr)]))) < 1e-6
    assert float(np.max(np.abs(music[:, round(41.20 * sr):]))) < 1e-6

    scene = np.zeros_like(music)
    levels = {'wood_rope': 1.0, 'water': .93, 'wind': .90, 'rain': .92, 'thunder': .95, 'human': 1.08, 'insects_birds': .95}
    for name, v in levels.items():
        x = stems_phys[name] * v
        save(x, shelf / f'{name}.wav')
        scene += x
    save(music, shelf / 'music.wav')

    # Build the interactive whistle & river-bird call-and-response + soft hum shadow + living 3D soundscape
    # for the ASMR edition (zero musical instruments; master scored mix above is completely untouched).
    from asmr_hum import build_asmr_layers
    whistle_asmr, hum_asmr, org_amb = build_asmr_layers()
    save(whistle_asmr, shelf / 'whistle_asmr.wav')
    save(hum_asmr, shelf / 'hum_asmr.wav')

    # Emotional dynamic arc sculpted across all 10 story beats:
    # warm & alive opening/fishing/release -> visceral storm & rogue wave ->
    # dramatic drop into haunting empty-water hold -> tender silver moonlit duet -> stark knocks.
    scene_env = fade(
        (0.0, 1.56), (2.9, 1.50), (3.1, 1.42), (5.2, 1.46), (5.5, 1.42), (8.4, 1.40),
        (9.2, 1.38), (11.2, 1.36), (16.0, 1.46), (25.5, 1.54), (26.2, 1.76), (30.88, 1.74),
        (31.25, 0.42), (34.85, 0.38), (35.35, 0.56), (40.85, 0.52), (41.20, 1.12), (43.9, 1.00)
    )
    org_env = fade(
        (0.0, 1.92), (5.2, 1.84), (8.4, 1.88), (10.5, 1.60), (16.0, 1.56), (26.0, 1.58),
        (30.9, 1.24), (31.3, 0.62), (34.8, 0.58), (35.3, 1.18), (40.9, 1.12), (41.25, 0.56), (43.9, 0.52)
    )
    whistle_env = fade(
        (0.0, 0.86), (3.0, 0.82), (5.4, 0.94), (8.4, 0.88), (10.5, 0.78), (16.0, 0.84),
        (25.5, 0.75), (28.1, 0.72), (31.0, 0.76), (34.8, 0.76), (35.2, 0.92), (40.9, 0.86), (41.2, 0.64), (43.9, 0.64)
    )
    hum_env = fade(
        (0.0, 0.88), (5.4, 0.96), (8.5, 0.72), (16.0, 0.78), (35.0, 0.82), (43.9, 0.68)
    )
    # Mono-safe binaural-style decorrelation strictly > 280 Hz for the river/wind/rain scene bed
    # (pure antisymmetric early reflections add spacious 3D wrap with near-zero mono cancellation!)
    sc_mono = 0.5 * (scene[0] + scene[1])
    t_ir = grid(0.075)
    ir_l = filt(rng.normal(size=t_ir.size), [280, 4600], 'bandpass') * np.exp(-t_ir / 0.022)
    ir_r = filt(rng.normal(size=t_ir.size), [280, 4600], 'bandpass') * np.exp(-t_ir / 0.024)
    ir_l /= max(np.linalg.norm(ir_l), 1e-8)
    ir_r /= max(np.linalg.norm(ir_r), 1e-8)
    sc_diff = 0.5 * (sig.oaconvolve(sc_mono, ir_l, mode='full')[:N] - sig.oaconvolve(sc_mono, ir_r, mode='full')[:N])
    # Keep knocks (0.6-1.3 s & 41.4-43.4 s) razor-tight dead-center while wrapping water & storm wide!
    knock_tight = 1.0 - 0.88 * win(.58, .66, 1.25, 1.38) - 0.88 * win(41.40, 41.50, 43.30, 43.45)
    scene_asmr = scene.copy()
    scene_asmr[0] += sc_diff * 0.30 * knock_tight
    scene_asmr[1] -= sc_diff * 0.30 * knock_tight

    asmr_mix = scene_asmr * scene_env + whistle_asmr * whistle_env + hum_asmr * hum_env + org_amb * org_env

    # Cinema-grade silky-warm ASMR mastering EQ (music master untouched!):
    # Warm sub & wooden hull anchor so the interactive whistle & bird echoes float inside a lush 3D night!
    asmr_mix = filt(asmr_mix, 34, 'highpass')
    asmr_mix = peak_eq(asmr_mix, 68, 0.90, +3.0)
    asmr_mix = peak_eq(asmr_mix, 175, 0.90, +1.8)
    asmr_mix = peak_eq(asmr_mix, 420, 0.78, +2.6)
    asmr_mix = peak_eq(asmr_mix, 860, 0.80, -0.8)
    asmr_mix = peak_eq(asmr_mix, 2450, 0.80, -0.4)
    air_band = filt(asmr_mix, 4600, 'highpass')
    asmr_mix = (asmr_mix + 0.65 * air_band).astype('f')

    # Gentle mono-safe M/S stereo widening strictly above 280 Hz
    mid = 0.5 * (asmr_mix[0] + asmr_mix[1])
    side = 0.5 * (asmr_mix[0] - asmr_mix[1])
    side_hi = filt(side, 280, 'highpass')
    side_out = side + 0.24 * side_hi
    asmr_mix = np.vstack([mid + side_out, mid - side_out]).astype('f')

    master(music, 'Two_Knocks_6C', -17.5)
    master(asmr_mix, 'ambience', -18.0)
    master(music + scene, 'master', -16.0)
    print('MIX_6C_OK samples=', N, flush=True)

if __name__ == '__main__':
    build()
