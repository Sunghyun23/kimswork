# Crate Dice manual

Version 0.3.0 · public preview · manufacturer kim

Local development0.5.8 adds individual Dice controls (not yet in the public0.3.0 download). On MAIN, each small die changes that pad's sample only. On PATTERN, each lane's die regenerates its full1/2/4-bar rhythm and replaces its manual edits, preserving Enabled, Division, Density, Roll Amount and Length. Other lanes and sound assignments stay intact. Locked targets show a disabled gray die; sample and rhythm locks remain independent. Bottom Roll Kit/Roll Pattern still operate globally. Actual MPC XL captures and verification are recorded in the project's validation.json.

Crate Dice builds playable drum kits from WAV folders already on your MPC drives. It includes no sample library. The actual-device screenshots show a personal test library, which is not part of the download.

## Install and open

Requires MPC standalone OS **3.10.1 or later**, **Enable Enhancements** and **External Plugin Support**. Unzip the release and copy `kim - VST - Crate Dice` into a drive’s `VST2 Plugins` folder. Restart the MPC app, create a Plugin track and select **kim → Crate Dice**. MAIN is the plugin’s only bottom tab; browsers have BACK or X controls.

Before upgrading, back up your existing plugin folder. **Preserve its Content/Kits, Content/Exports and personal configuration.** Merge the new program files rather than deleting your saved kits. The public ZIP contains both ARM32 and ARM64 binaries. Only MPC XL OS 3.10.1.12 has been used for remote UI checks.

## First kit

1. Press **+ FOLDER**. Choose a storage device, then open the folder containing your drum samples.
2. Press **USE THIS FOLDER**. Use the header’s **UP FOLDER** to go to the parent directory. Crate Dice scans that folder and its subfolders without changing the source files.
3. Return to MAIN and press **ROLL KIT**. Unlocked pads receive eligible samples for their roles.
4. Touch a pad to select it. Press **PLAY** to audition it. The sample arrows step through eligible alternatives; **CHOOSE** opens a list.
5. Lock the samples you like, then roll again. Save the resulting kit or export it as XPM.

![Actual MPC main page](/images/crate-dice-main-0.3.0.webp)

### Reading the pad grid

The bottom row is pads 1–4; the top row is 13–16, following MPC’s physical layout.

| Pads | Default roles |
|---|---|
| 1–4 | Kick, Snare, Closed Hat, Open Hat |
| 5–8 | Clap, Snap, Hat 2, Snare 2 |
| 9–12 | Perc 1–4 |
| 13–16 | FX, Texture, Sub, Crash |

Color identifies a drum family. Screen colors do not change physical MPC pad LEDs. A small waveform indicates the loaded file’s shape. **No sample** means that pad has no assigned file; a folder may legitimately have no candidate for a particular role.

The large padlock is separate from pad selection. Cyan closed means locked; an open lock allows Roll Kit to change that sample. **UNLOCK ALL** opens all sixteen. Locks protect randomization, not manual editing. Level, Tune and Decay are retained when rolling. Percussion avoids repeated files where possible. A role with no eligible candidate retains its previous assignment.

## Folders, classification and manual choices

**LIBRARY** and **SOURCE FOLDERS** open the same source manager. Add up to 32 roots, switch sources ON/OFF, rescan or remove a root. Removing a root does not delete its files. Rescan discovers library changes; choose a sample again to reload its audio.

Classification checks the filename first, then nearby folder names within the selected root. Kick, snare, clap, snap, open/closed hat, percussion, tom, crash, ride, FX, texture and sub names are recognized. Short aliases such as `bd` and `sd` must be separate tokens. An ambiguous hat is not guessed as open or closed. Loops are excluded from random kit generation. This is name/path classification, not acoustic analysis.

**SOURCE** restricts the selected pad to one source or **ALL ACTIVE SOURCES**. **ROLE** changes that pad’s role. **CHOOSE → MATCH ROLE** shows matching candidates; **ALL WAVS** allows manual assignment from other indexed files. Use PREV/NEXT to browse long lists. X or touching outside a sidebar returns to MAIN.

![Actual sample sidebar](/images/crate-dice-samples-0.3.0.webp)

Limits: 50,000 indexed WAVs; maximum recursion depth 24. Symlinks are not followed; overlapping roots are deduplicated. Browser listings are capped at 4,096 entries. Unsupported or unreadable files cannot be played.

## Sound controls and Q-Link

| Group | 1 | 2 | 3 | 4 |
|---|---|---|---|---|
| A | Sample / Item | Level | Tune | Decay |
| B | Repeat Rate | Swing | Accent | Humanize |

A edits the selected pad. Level is −60 to +6 dB, Tune −24 to +24 semitones, Decay 5–16,000 ms. The initial level is −6 dB. PLAY auditions one one-shot, independently of Repeat. Selecting a pad selects its controls; the grid itself is a selection surface.

In lists, A1 moves the cursor and OPEN SELECTED opens it. The other sound controls are inactive so browsing does not alter a sound. Save/export forms use A1/A2 for name position/character; the onscreen keyboard is also available. Overlay pages hide the main Q-Link guide bounds. Physical Q-Link rotation remains unverified; the routing and touchscreen knob values are checked separately.

### MIDI pad notes

LIBRARY offers **C MAJOR** (default) and **CHROMATIC**. These map incoming MIDI notes, not hardware pad identity. Match the MPC’s Pad Perform notes to the plugin’s layout if the selected sound differs from the physical pad you play.

C Major starts at MIDI 24 (A1 / C0) and uses `24,26,28,29,31,33,35,36,38,40,41,43,45,47,48,50`. Chromatic uses 36–51. Velocity controls strike level. Open/closed hats share the default choke group. Note-off allows a normal one-shot tail to finish.

## Note Repeat

Enable **REPEAT**, then hold a MIDI pad. The first hit sounds immediately; subsequent hits follow the host BPM. Releasing the pad stops future strikes while the last sample tail may finish. Turning Repeat on alone is silent, including after project recall.

Rate has 15 choices: 1/4, 1/8, 1/16, 1/32 and 1/64, each straight, **T** (triplet) or **DOT** (dotted). T is two-thirds of the straight interval; DOT is one and a half times it.

- **Swing** shifts alternating strikes while keeping each pair’s total length.
- **Accent** blends toward a strong / weak / medium / weak velocity cycle.
- **Humanize** adds bounded timing and velocity changes without accumulating drift.

Changing the note layout, reset and MIDI CC120/123 clear held repeats. Repeat settings are global host-project parameters; they are not saved in sound-kit `.cdkit` or XPM exports. The plugin produces audio and cannot send generated Repeat MIDI into the MPC sequencer. Physical held-pad acceptance is still pending.

## Save and load kits

**SAVE KIT** opens a name keyboard. **REFERENCE WAVS** stores paths to the original files. **INCLUDE WAVS** copies dependencies into a portable kit folder with relative paths. Portable kits are larger but can move with their samples. A reference kit needs the original drive and paths available.

SAVE KIT updates the same named target only after a second confirmation press. Previous portable directories are preserved under `Content/Kits/.History/`. **SAVE AS NEW** uses an unused name. LOAD KIT browses `.cdkit` files; open a portable kit folder and choose `Kit.cdkit`.

![Actual kit save page](/images/crate-dice-save-0.3.0.webp)

Kits contain pad samples, roles, locks, sound settings and source roots. In the 0.3.2 device candidate, loading a named kit preserves an existing randomization library and its ON/OFF states; collected WAVs supply playback without replacing that library. When no library exists, the kit sources provide an initial fallback. Full host project recall still restores the project’s saved library. They do not store browser cursors, open dialogs or temporary audition. Older version-1 kits remain readable. The host’s top PRESET list contains only **Startup Kit**; use Crate Dice’s own LOAD/SAVE for named sound kits.

## Export a native MPC drum program

Press **EXPORT XPM**, name the kit and optionally choose **OUTPUT FOLDER**. Press **EXPORT XPM + WAV**. The default destination is the plugin’s `Content/Exports` folder. Each export creates a new directory, adding a number if necessary, without replacing an existing export.

The directory contains a native `.xpm` drum program and its WAV files together in the same directory. Move the whole directory together. Exported samples are PCM24 WAV; Decay and short edge fades are printed into the audio. Level, Tune and choke are stored as native program settings. Repeat is not exported. Only the first 16 pads are populated in a 128-instrument program. Existing XPM import into Crate Dice is not implemented.

![Actual XPM export page](/images/crate-dice-export-0.3.0.webp)

Exporting does not give you redistribution rights to commercial source samples. Keep personal kits private when their source license requires it.

## Verification and remaining limits

0.3.0 passes native, ARM32 and ARM64 builds, SDK validation, host simulation (19 pass / 0 warnings / 0 failures), UBSan core/sampler/workspace checks and Repeat scheduling/audio fixtures. Remote touchscreen checks on MPC XL OS 3.10.1.12 cover recursive indexing, assignments, lock/unlock, sample arrows/list, sound knobs, Repeat settings, source management, named portable save/load and XPM creation. A repaired export was loaded by the native MPC browser: its sample pool contained all 14 assigned files without missing-sample markers. An actual Remote Screen audio recording contains the kick/snare/hat auditions. Installed runtime files were read back and compared by SHA-256.

Physical Q-Link rotation, physical held-pad Repeat, native MPC project recall, physical performance of the exported XPM and worst-case hardware CPU are not certified by those checks. The first release remains a public preview. No commercial samples, personal kit manifests or device credentials are bundled.

WAV playback supports mono/stereo files, 8–192 kHz, at most 16 MiB and 16 seconds per file, with a 128 MiB decoded kit budget. Missing/unsupported files can leave pads unavailable. UI and file work runs on a worker; audio callbacks perform no file access, allocation or locks.

## 0.4.0 candidate: pad repeat and pattern player

Select a pad on MAIN and enable its REPEAT, then hold that physical pad. Repeat rate is independent per pad, edited with MAIN Q-Link B1. Incoming MIDI and sounding pad hits flash their screen outlines.

PATTERN is a separate bottom tab. Its generator borrows Groove Dice's musical kick motifs, snare beats2/4, hat accents and supporting percussion. It plays the current loaded kit. Q-Link A adjusts the four part rules; B adjusts Hat Division/Swing/Accent/Humanize; C1 adjusts Preview BPM. PREVIEW uses the local tempo; FOLLOW HOST takes priority and follows MPC. ROLL PATTERN regenerates rhythm only, while MAIN ROLL KIT replaces unlocked samples only.

EXPORT MIDI writes a one-bar type0 MIDI file to `Content/Exports`, preserving pad note mapping, velocities and groove timing. Import it into an MPC sequence track using Crate Dice. Existing exports are retained with unique names. XPM remains the sound-kit export; MIDI is the separate performance export. This candidate is not yet a public release; physical held-pad/Q-Link/record-count-in acceptance is listed separately from automated tests.

## 0.4.1 candidate: full16-pad patterns

PATTERN now has **4 PART / 16 PAD**. Choose16 PAD, select any of the4×4 pad cards, turn ENABLED on, then choose its rule/division. The right panel shows that pad's16-step overview. Mini cards summarize pairs of16th steps into8 blocks.

In16 PAD, Q-Link A controls Rule, Enabled, Pattern Lock and Select Pad; B controls selected-pad Division, Swing, Accent and Humanize; C1 controls Preview BPM. The pad's current MAIN Role determines musical placement. Open hats, claps, toms, cymbals and FX are available alongside kick/snare/hats/percussion. Missing samples do not play. Only1/2/3/9 start enabled; enable additional pads as needed.

Card locks protect each pad's rhythm from ROLL PATTERN, independently of MAIN sample locks. Shared Swing/Accent/Humanize still apply. Switching modes preserves their settings; it does not roll or change samples. EXPORT MIDI includes every active available pad with the current mapping, velocities and timing. Pattern settings recall with the MPC project.

## 0.4.2 candidate: independent pattern lengths

Select a pad and choose **PAD LENGTH: 1 BAR / 2 BARS / 4 BARS** in PATTERN. Lengths belong to individual pads and are retained by Roll Pattern and project recall. A two/four-bar phrase uses deterministic bar variations; shorter lanes repeat exactly at their own period. The longest enabled, loaded, non-Off lane sets the overall cycle and MIDI export length. Disabled or missing lanes do not extend it. Four-part mode uses the first loaded matching pad for each role and its length; select that pad on MAIN to edit its length.

**VIEW BAR 1–4** displays one bar at a time in the eight-block mini cards and selected-pad sixteen-step detail. It is a view control, not a regeneration or playback command; unavailable pages clamp to the last active bar. MIDI repeats short lanes through the full cycle and writes end-of-track at 3840/7680/15360 ticks (960PPQ). Existing915 parameter IDs remain unchanged;18 new parameters append to933.

## 0.5.0 candidate: touch step sequencer

The approved space-style concept is `design/sequencer/approved-pattern-concept.png`. PATTERN displays four lanes × sixteen touch steps, with PADS1–4/5–8/9–12/13–16 pages and per-lane1/2/4-bar dropdowns and rhythm locks. MAIN and physical MIDI pads still play drums; there is no pad-command/step-entry mode and no physical LED claim. New projects use16 PAD generation; D MORE retains legacy4 PART mode.

Tap an empty cell to add a note. Tap an existing note to select it; tap the already-selected note to erase it. Amber outlines show selection; bar height shows velocity. VIEW BAR changes the editing window only. Short phrases repeat their own local bars: editing BAR3 of a1-bar lane edits its sole bar. The playback cursor is shown only on the displayed global bar. Missing/disabled/Off lanes do not sound or extend the cycle; adding a step enables that lane and selects16 PAD mode.

Q-Link banks match the bottom editor:

| Bank | Controls1–4 |
|---|---|
| A STEP | Velocity1–127, Nudge−50…+50ms, Chance0–100% in2% increments, Ratchet1/2/3/4/6/8x |
| B GROOVE | Selected division, Swing, Accent, Humanize |
| C LANE | Rule, selected length, Enabled, selected pad |
| D MORE | Preview BPM,4 PART/16 PAD mode, Preview, Follow Host |

Turning a control shows its edit bank. Rhythm locks preserve both generated seeds and manual steps during Roll Pattern; unlocked enabled lanes return to newly generated rhythms. Lengths and sample assignments stay intact. Global Swing/Accent/Humanize also affect edited steps, while explicit step overrides take precedence over generated events in that16th cell. STEP values are nominal before global groove. Probability is deterministic per cycle and changes between cycles; all ratchets of a cell share its probability decision.

COPY captures the selected lane's visible16-cell bar (velocity/nudge/chance/ratchet), PASTE writes it to the selected lane/bar, and CLEAR BAR mutes only that lane/bar. Generated subdivisions are represented by the nearest supported ratchet count; this is a step-grid copy rather than an arbitrary-resolution event copy. EXPORT MIDI bakes one cycle's probability decisions, retains velocities and nudges, and ends short gates before the next same-note attack. MIDI goes to a file; no live MIDI output to MPC tracks.

Host projects and host presets preserve edited patterns. SAVE KIT continues to save sound assignments/settings only. Existing933 parameter IDs/order remain unchanged;1180 append to2113 total, including1024 compact hidden step overrides.0=generated,1=erased,2+=packed edits. Generation and editing use preallocated separate worker/audio buffers; no audio-thread allocation or I/O. Host chunk I/O quiesces pending worker edits before snapshots/restores.

Candidate status: builds and automated acceptance are recorded in validation.json. Actual0.5.0 touchscreen, physical Q-Link and audio acceptance must be recorded separately; a runtime layout composition is not a device screenshot. No new public release or website update is implied.

## 0.5.1 candidate: less rigid generated rhythms

The owner replaces the former repeating-hat/fixed-percussion template with a more open random rhythm. Kick always keeps the downbeat but shuffles a broad pool of syncopated sixteenth positions, staying clear of the strong snare attacks. Sparse uses2 hits, Groove3–4 and Busy5–6. Snare retains beats2/4 and softer ghost notes.

Every other role (including Clap/Snap/Open Hat/Ride/Crash/FX/Sub/Texture) uses randomized rests, velocity and occasional short bursts. Division limits hat base-hit density and guides burst complexity; it no longer implies a continuously filled grid. Auxiliary lanes receive disjoint shuffled sixteenth-cell windows, with at least0.03beat between adjacent lanes' allowed attacks. Swing/humanization/bursts stay inside these windows. Kick and snare are permitted to sound with an auxiliary lane. This separates generated note onsets, not the natural tails of samples; existing choke groups remain responsible for tail cutoffs.

Cell ownership depends on active available roles, not Dice seeds, so rolling other lanes cannot change a locked lane. Independently short phrases still repeat exactly through1/2/4bar cycles.4 PART retains the same policy and captures its global seed when a lane is locked. Roll changes generated rhythm only when requested; playback itself does not regenerate positions. Manual step overrides remain authoritative and may intentionally overlap other lanes; the generator does not silently delete user edits. No new parameters or UI changes;2113 IDs remain intact.

## 0.5.2 candidate: explicit division, density and roll amount

Owner rejects automatic BPM density compensation. Every generated auxiliary role (all roles except Kick/Snare; Loop samples remain excluded) now uses its own user-selected **Division / Density / Roll Amount / Length**. C LANE maps these four controls. B GROOVE maps Rule/Swing/Accent/Humanize. D MORE maps Preview BPM/Mode/Enabled/Select Pad; Preview and Follow Host remain footer buttons. Kick/Snare use B RULE plus C LENGTH; unused auxiliary controls are hidden for anchor roles and their C guides are suppressed. The four edit-bank choice values are now declared consistently, fixing the former three-choice/four-bank mismatch.

Division defines straight/T/DOT candidate grid points for every auxiliary role. Density0% selects none and100% selects all available private points; intermediate values select a seeded subset. Available points are constrained by other active auxiliary lanes' private timing windows, so their actual count can be smaller than an unconstrained grid. Roll Amount0% adds no rolls;100% adds a short subdivision at every eligible selected point. Rule limits roll complexity. Swing/humanization/rolls stay inside the same private window. Natural sample tails can overlap; kick/snare can coincide with auxiliaries. Explicit manual step edits remain authoritative.

Roll Pattern preserves all user divisions, densities, roll amounts, lengths and locks. Tempo changes only playback speed; no implicit subdivision/density change. Users can set slow64BPM hats to1/32 with higher density/roll while keeping kick/snare slow.1/2/4-bar periods, manual editing, MIDI and sample selection are retained. Existing2113 IDs remain unchanged;32 lane settings,2 selected proxies and1 read-only role flag append to2148 total. Host project/preset state preserves these settings.

### 0.5.3 — select a drum without drawing a note

While viewing PATTERN, play a drum pad to select its lane. The visible four-lane page follows automatically. Alternatively, touch the lane name at the left or use D MORE → SELECT PAD. Selection alone never creates or erases a note. Incoming MIDI uses the existing Notes/C Major mapping; generated preview and Note Repeat attacks do not steal selection. The selected title is highlighted.

This candidate also moves temporary pattern storage out of the audio thread stack and reuses the rendered pattern until a relevant setting, bank or BPM changes. The limited-stack regression is fixed; actual MPC crash recurrence still needs confirmation.

### 0.5.5 — physical-pad display synchronization

A real A1/A2 trace confirmed correct MIDI mapping and internal selection, but the MPC screen retained an old cached value. The plugin now requests host idle callbacks and delivers selection, details and activity changes on the host UI side. This retains Notes/C Major mapping and never edits pattern notes merely by selecting a pad. See validation.json for actual hardware acceptance, separate from simulated MIDI/UI checks.

### 0.5.7 — silent loading and restrained instrument Dice

Loading a plugin/project is not an audition gesture. Duplicate host initialization writes no longer select/play the first kick. PLAY and explicit sample selection still audition. Physical MIDI selection is delivered through subscribed host UI idle; same-page changes update only selected controls and repeated hits on the same pad reuse the view.

In16 PAD, Roll Pattern keeps the primary loaded Kick/Snare and randomly selects one available hat/ride timekeeper plus0–2 accents. Perc/Tom and small accents are weighted above FX/crashes/additional snares. Locked ON/OFF states, seeds, manual steps and captured timing windows remain unchanged. Missing samples/Rule Off are excluded. New-project hats use1/8,85%density and20%Roll Amount; percussion45%density; upper FX-family lanes1/4 and25%density. Dice preserves existing manual control values. Generated short rolls remain; MAIN Note Repeat is the separate held-pad feature. The footer shows the active count. Roll Kit remains sample-only.

Locked lanes retain private windows when other active instruments change; grid-compatible free cells are allocated first. The first2,148 parameter IDs are unchanged and16 lock-window IDs append to2,164. Device and audio verification are recorded in validation.json; actual hardware latency milliseconds were not measured.
