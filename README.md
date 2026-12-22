# নদী রয়ে যায়  |  The River Remains

## Phase 5 · Two Knocks · দুই টোকা

At night a wooden net float knocks twice against a dingi. The fisherman reaches down to stop it. When the boat rolls, he reaches for the same float in the dark. At dawn the two knocks return. His fate stays open.

This is a 50-second animated film about a fisherman on the Meghna. It has 1,200 frames at 24 fps, with independently composed 1920 × 1080 and 1080 × 1920 camera paths. Both share the same clock and sound. Each version has a scored mix and a music-free mix. All picture, music, voice textures and effects are procedural.

## Phase 6 · Emotional Direction (44 s Single-Night Cut)

Phase 6 rebuilds the pacing, disappearance choreography, lighting continuity, wildlife motion, and personalized Bhatiyali soundtrack across 44.0 seconds (1,056 frames at 24 fps) — removing dawn completely so the entire film stays inside one dark indigo night.

| Screen time | Picture | Sound |
| --- | --- | --- |
| 00:00–00:03.00 | Tight elevated tracking on a struggling moonlit glint beside the bow net. Two knocks on the float; his hand steadies it. | Lonely plucked strings & the fisherman's imperfect Bhatiyali humming begin immediately; two wooden knocks (`f17`, `f26`). |
| 00:03.00–00:04.08 | Net hauled clear; droplets catch lantern light. | Humming follows the rhythm of his work with a breath pause. |
| 00:04.08–00:10.50 | Catch, **hesitation pause above the basket**, gentle release of the amber-tailed fish (`00:08.00`), brief return turn toward his hand, then shoal scatters as his gamcha whips in the first gust. | Delicate bamboo flute completes his melody through the release; paired drips (`00:08.00`); **humming cuts off mid-phrase at `00:09.425`**. |
| 00:10.50–00:16.00 | Kalbaishakhi storm wall looms; lightning behind the rain. | Deep bowed strings & lower unfinished plucked call — no humming returns. |
| 00:16.00–00:25.75 | Fighting the broad channel; oar strokes and brief control; paddle slips free (`00:24.375`). | Strained low flute, timber creaks, thunder; music drops away as the grip slips. |
| 00:25.75–00:29.00 | White water, capsize, lantern extinguished (`00:28.17`), plunge (`00:28.375`). | Hull groan, heavy plunge displacement & tumbling bubbles. |
| 00:29.00–00:31.00 | Resurfaces, **grips the wet rope** (line snaps taut), desperate breath, wave lifts hull (`00:30.38`), fingers open and disappear (`00:31.00`). | Taut rope creak, ragged inhalation, wave roar, final choked gasp. |
| 00:31.00–00:35.00 | **4.00 s held overhead composition** on empty churning water as two swells roll through (`f744–839`). | **Total musical silence** — river & passing swells only. |
| 00:35.00–00:41.00 | **No dawn:** match-cut moonlit inverted keel, retreating storm clouds, silver moonlight, low circling terns, irregular fish pods, and the **amber-tailed fish returning to wait beneath the floating rope**. | Opening plucked melody returns very quietly — **the fisherman's humming is permanently missing**. |
| 00:41.00–00:44.00 | Opening-echo close-up on the bobbing float: *Knock (`f998`). Knock (`f1007`). Pause. **Third knock (`f1034`).*** Hard cut to black (`f1044` / `00:43.50`). | Three hollow wet-timber knocks; musical silence; the **river continues flowing** past the black cut. |

Phase 6 deliverables live in `delivery/The_River_Remains_6C_{Landscape,Portrait}{,_ASMR}.mp4`, with the isolated 44 s score in `audio/Two_Knocks_6C.wav` and 24-bit lossless 48 kHz FLAC print masters + synchronized stems (2,112,000 samples each) in `listening/`. The `_ASMR` edition uses **zero musical instruments** — centered on an interactive airy human lip-whistle & far-bank river-bird call-and-response (`listening/whistle_asmr.flac`, synthesized by `asmr_hum.py`) supported by a whisper-soft human hum shadow (`listening/hum_asmr.flac`), storm wind-whistles, rhythmic port/starboard hull-lap pulses, tight deep sub-river swell, antiphonal stereo night crickets and bank frogs, wooden plank creaks and deck raindrop ticks, kerosene lantern flutter and wet extinguish hiss, tern wing swooshes, oar effort breaths, and crystalline moonlit keel drips.

---

## The fisherman and the river (Phase 5 notes)

The fisherman balances on the balls of his feet and draws the net over the gunwale. He keeps the first fish. Watch his wrists as he cups the smaller one and sends it back to the river. Its amber tail makes it possible to recognise it at dawn. The camera stays outside the dingi throughout.

During the roll he loses his footing. His body carries on moving as the boat tilts away. The hands enter the river first, followed by his head, hips and feet. In the next shot he turns, tries to lift his face above the swell and stretches towards the float.

Phase 5 keeps the 4C cut, color treatment and two sound mixes. The animated fisherman, fish and their movements have been rebuilt. Times in this table refer to the full-speed film.

| Screen time | Picture | Sound |
| --- | --- | --- |
| 00:00–00:05.50 | A moving glint leads to the float. A hand steadies it. | Open strings, two knocks, then an A–F♯–E–D call. |
| 00:05.50–00:15.875 | The net comes up. A small fish leaves his hand. | A breathy flute, wet twine and paired drips. |
| 00:15.875–00:25 | He turns from the net to face the storm. | The tune drops in register, and a bow follows the oar strokes. |
| 00:25–00:29 | The boat floods. The paddle slips. | Music falls away just before the grip gives out. |
| 00:29–00:34.50 | The camera holds through the roll, the fall and the loss of the lantern. | A low rush of water takes away the high frequencies. |
| 00:34.50–00:37.25 | From above, his hand and the float almost meet. | One inhalation and another wave. |
| 00:37.25–00:39 | A cut on the keel brings in first light. | Rain breaks into drips. Humming returns. |
| 00:39–00:50 | The lens rises in a single shot from the horizon to terns, a fish leaping beside the float and a shoal turning around the empty boat. | The first three notes return. The last two taps sound in the space left by the missing D. |

The luminous spiral and amber tail are deliberate visual motifs. A sampled wave field drives the hull. The character animation uses timed poses, rotations, joint constraints, gravity and local water heights. This is a stylized animation. It approximates how a body moves through water.

## Half-speed comparison

The optional silent study follows five moments in enlarged crops of the two landscape cuts. The previous cut is on top. Each source frame plays twice. To rebuild it, first render this film. Supply the earlier 4C landscape film separately and use an FFmpeg build with drawtext. The labels use DM Sans and Playfair Display when available, with system font fallbacks.

```sh
python3 compare.py /path/to/The_River_Remains_4C_Landscape.mp4
```

## Listen and edit

- audio/Two_Knocks_4C.wav is the isolated score on the film clock, 24-bit PCM stereo at 48 kHz. Keep the rests, especially from 27.59 seconds to first light and after 44.734 seconds.
- listening/master.flac and listening/ambience.flac are the lossless print masters. Play just one of them to hear a mix.
- The other eight FLAC files are synchronized stereo stems, including automation, before mastering. Import them at time zero at 48 kHz. Mute the two print masters and the independent score WAV before editing the stems. The music stem includes the wordless humming. The human stem carries cloth and breath. The remaining stems contain wind, water, rain, thunder, insects and birds, and wood and rope.
- Each file has 2,400,000 stereo sample frames. One picture frame is 2,000 samples. cues.csv gives note, picture and sound timings, including the four contacts at frames 17, 26, 1079 and 1088. The image fades during frames 1176–1199. The last cue at 1200 is the exclusive end.

## Rebuild

The project runs offline on Linux. The production environment used g++ with C++17, libcairo.so.2, libfftw3f.so.3, Bash, Python 3, NumPy 2.3.5, SciPy 1.17.0, FFmpeg with libx264 and AAC, and ffprobe. The C interfaces are declared locally. Allow several gigabytes of free memory and disk. In a fresh directory, extract the ZIP and run

```sh
sha256sum -c --quiet SHA256SUMS
bash rebuild.sh 4
```

The argument sets the number of parallel picture jobs. The build refreshes camera tracks, cue sheets and continuity measurements, renders both views, restores the lossless sound masters, grades each composition, exports four MP4s in delivery/ and decodes the results for verification. The exports are H.264 High, BT.709, yuv420p, with fast start and stereo AAC at 48 kHz. Render and export scripts overwrite matching local outputs. Use a new directory to keep previous builds.

To synthesize all sound during a full build, use `RESCORE=1 bash rebuild.sh 4`. For sound alone, run

```sh
bash remix.sh
bash pack_stems.sh
```

The second command creates listening copies and checks decoded samples against the WAVs. After a full sound rebuild, edit performance.py to change the music. Then run

```sh
python3 performance.py
REMIX=1 python3 mix.py
bash pack_stems.sh
```

For changes to contact sounds or detailed physical mix automation, use `python3 mix.py` without REMIX. For a new export from existing graded camera prints and WAVs run `bash export.sh` and `python3 check.py`.

## Changing the picture

edit.py maps source frames to screen frames. It writes ranges.h and edit.csv. All ranges use zero-based inclusive starts and exclusive ends. clock.h defines a 1,320-frame rehearsal timeline with jumps in simulated world time between setups. The final edit keeps 1,200 of those positions and re-renders the choreography. The last two cue ranges share a continuous camera and river clock. shots.py writes numbered files to renders/. Their second number is the source frame. Delete affected segments before a new build because complete segments are reused. A quick ungraded rehearsal of the last camera move can be rendered with

```sh
python3 edit.py
bash build.sh
./river 1 360 1056 1320 | ffmpeg -y -f rawvideo -pixel_format bgra -video_size 360x640 -framerate 24 -i - -c:v libx264 -pix_fmt yuv420p return.mp4
```

The tool takes format (0 for landscape, 1 for portrait), width, first source frame and end. For still samples, replace the last two arguments with `list 0 517 905 978 1199` and send the raw BGRA frames to a compatible viewer or encoder. After any change in duration, revise the music, sound automation and checks to fit the new clock.

## Project map

- main.cpp, stage.h, aerial.h and weather.h drive the camera, the drifting dingi and the weather. tracks.cpp exports both projections in cameras.csv. Positions are in metres with +Y up and +Z downrange. The image origin is top left. Horizon and moon coordinates can lie outside the gate.
- tide.h combines 53 m, 41 m, 29 m and 3.53 m fields seeded with 94631, 37493, 15433 and 4428. weather.h adds crossing waves and surges on a 1024 × 1024 grid and derives slope and foam from those heights. water.h and squallWater.h shade the surface. Noise uses seed 18847. sky.h and bank.h include seeds 87134 and 42762 with shot offsets.
- stage.h samples fourteen weighted positions under the hull. The wave field, weight shifts and timed impacts influence pitch, roll and heave. craft.h, flight.h, spindrift.h and wash.h coordinate the figure, equipment, rain, reach and impact spray.
- cast.h draws depth-tested surfaces with normal-based lighting. figure.h builds the face, hair, beard, hands, rolled sleeves, checked lungi and gamcha. joints.h solves the arms and legs. action.h coordinates the hands, net and catch. scales.h bends the fish through the spine and shades the gills, scales, fins and tail.
- momentum.h controls the paddle grip, loss of support and the tumble away from the hull. survivor.h stages the swim and attempted grab. bank.h samples the faster movements at subframe times for motion blur.
- return.h, life.h, light.h, daylight.h, morning.h and estuary.h handle the released fish, dawn light, terns and returning shoal. The amber-tailed fish follows a short ballistic path over the surface at dawn. The final shoal uses seed 774733.
- print.cpp uses local luminance, a fixed shadow curve, highlight roll-off, and separate color balances for moonlight, squall and sun. The portrait and landscape prints preserve their original compositions. print.sh creates the graded masters in prints/.
- performance.py generates the plucked lead, open strings, coupled resonances, bowed voices, flute and humming. Seed 411251 controls performance variation. The Bhatiyali-inspired melody is original.
- sound.py, squall.py, breath.py and restem.sh prepare the location sound layers with seeds 932713, 694331 and 961553. Their earlier music is excluded. current.py extends these layers using archived motion.csv and slaps.csv timing data in simulated time. acoustic.py uses seed 362437.
- arrangement.py reconstructs the longer physical beds including cut handles. mix.py edits the seven physical buses, adds contact sounds with seed 146819, balances the new score and masters the mixes. It saves eight 24-bit WAV stems in audio/stems/. The six musical sections are available as NumPy arrays in audio/score/ after synthesis. Other small seeds are local to the respective functions.

## Verification

- `bash lens.sh >gate.txt` runs survey.cpp and writes blocking.csv for both cameras. gate.txt lists format number, cue index, and left, right, top and bottom clearances in pixels for the two hull endpoints. The swimmer columns track the head during the fall and reach. Hand and float columns are active during the reach. A pair of −1 values means inactive.
- `python3 measure.py` checks camera continuity and writes continuity.json. Hand distances are measured between projected palm and float centres. The local water height range spans a 6.50 × 7.82 m area at a single instant. The largest sampled difference near the capsize is about 2.22 m.
- stations.h records the joint, paddle, float and fish positions in performance.csv during the same survey. Run `python3 mechanics.py` to check fixed bone lengths, paddle contact, fish framing, the closest reach and the order of water entry. See mechanics.json for both sets of measurements. These checks use the original frame times, before motion blur.
- check.py decodes each export, checks timing and sound, compares picture samples across sound versions and compares decoded audio across orientations. See checks.json for the results. Numerical and codec differences across machines may change a rebuild slightly.

## Credits

Original code, animation and musical performance for this production. The supplied 66-second reference informed pacing, staging and the relationship between water and music. No footage or sound was copied from it. The original production used a photograph of a Tista fisherman at Panjarbhanga by Mohammad Rakibul Hasan for FAO as a reference for scale and posture. The river dispersion and slope approach draws on gokayfem's shader-art-coding, with its MIT notice in LICENSE-shader-art.txt. The FFT implementation here uses its own spectral formulation. No external runtime binaries are included. FFTW, Cairo, NumPy, SciPy and FFmpeg remain under their respective licenses.
