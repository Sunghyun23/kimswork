# Crate Dice manual

Version 0.5.8 · public preview · manufacturer kim

Build playable drum kits from WAV folders on your MPC, generate and edit rhythms, then export a sound kit as XPM and a performance as MIDI. No sample library is included. The screenshots below are actual MPC XL captures of a personal test library, which is not part of the download.

## Install or upgrade

Requires MPC standalone OS **3.10.1 or later**, **Enable Enhancements** and **External Plugin Support** under Preferences → Enhancements (Beta). Unzip the release and copy `kim - VST - Crate Dice` into a drive’s `VST2 Plugins` folder. Restart the MPC app or unload and reload the plugin. Create a Plugin track and select **kim → Crate Dice**. MAIN opens first; PATTERN is the second bottom tab.

Before upgrading, back up the existing plugin folder. Merge the new program files while **preserving Content/Kits, Content/Exports, source configuration and personal sample dependencies**. Do not delete the old folder with its saved data. Both ARM32 and ARM64 binaries are included; actual remote screen checks were performed on MPC XL OS 3.10.1.12.

## Make your first kit

1. Press **+ FOLDER**, choose a drive and open a drum-sample folder. **UP FOLDER** returns to its parent.
2. Press **USE THIS FOLDER** to index the folder and subfolders. Source files remain unchanged.
3. Press **ROLL KIT** to assign matching sounds to unlocked pads.
4. Touch a pad to select it, then use **PLAY**, sample arrows or **CHOOSE**. Playing a physical MIDI pad also selects its corresponding sound and pattern lane.
5. Lock favorite samples. Use the small die beside a lock to change just one sound, or **ROLL KIT** to change all unlocked sounds.
6. Save a named kit or export XPM. Open **PATTERN** to generate and edit a rhythm.

![Actual Crate Dice 0.5.8 MAIN on MPC XL](/images/crate-dice-main-0.5.8.webp)

The bottom row is pads 1–4; the top row is 13–16. Default roles are Kick/Snare/Closed Hat/Open Hat, Clap/Snap/Hat 2/Snare 2, Perc 1–4, and FX/Texture/Sub/Crash. Family colors do not control physical pad LEDs. Waveform bars describe assigned audio; incoming MIDI flashes a pad’s outline. A missing role can legitimately show **No sample**.

## Folders and sample classification

**LIBRARY** or **SOURCE FOLDERS** manages up to 32 source roots. Enable, disable, rescan or remove roots; removal never deletes original files. Classification checks filenames, then nearby folder names within the selected root. Recognized roles include kick, snare, clap, snap, open/closed hat, percussion, tom, crash, ride, FX, texture and sub. Short aliases such as `bd` and `sd` must be separate tokens. Ambiguous hats are not guessed as open or closed. Loops are excluded from random kit generation. This is name/path classification, not acoustic analysis.

The selected pad’s **SOURCE** restricts it to one source or **ALL ACTIVE SOURCES**; **ROLE** changes its drum family. **CHOOSE → MATCH ROLE** lists matching candidates; **ALL WAVS** permits manual selection from other indexed files. Lists use PREV/NEXT pages. X or outside touch closes a sidebar. Empty rows and unused Q-Link guides are hidden.

Limits: 50,000 indexed WAVs, recursion depth 24 and 4,096 browser entries. Overlapping roots are deduplicated; symlinks are not followed. Playback supports mono/stereo WAV, 8–192 kHz, at most 16 MiB and 16 seconds per file, with a 128 MiB decoded-kit budget.

## Sound Dice and sample locks

The large closed cyan lock protects a sample from randomization; the open lock allows changes. **UNLOCK ALL** opens all 16 sample locks. Manual sample choices remain possible while locked.

- **Individual sample die:** changes that pad’s sample only, respecting role and active-source restrictions. It does not automatically audition; use PLAY or a physical pad.
- **ROLL KIT:** changes every unlocked sample. It never regenerates rhythms.

Both preserve Level, Tune, Decay and Repeat settings. Percussion assignments avoid duplicate files where possible. If there is no different eligible sample, the existing assignment stays; this does not mean the lock is stuck. A locked individual die is gray and inactive.

## Sound controls and Note Repeat

MAIN Q-Link A is **Sample / Level / Tune / Decay**. Level ranges from −60 to +6 dB, Tune from −24 to +24 semitones and Decay from 5 to 16,000 ms. Default level is −6 dB. MAIN Q-Link B exposes **Repeat Rate** only; groove controls live on PATTERN.

Each pad stores its own Repeat switch and rate. Select it, enable **REPEAT**, then hold its MIDI pad: the first strike is immediate and subsequent strikes follow host BPM. Release stops future strikes; the last sample tail may finish. Enabling Repeat alone is silent. **PLAY** is a one-shot audition. Rates are 1/4, 1/8, 1/16, 1/32 and 1/64, each straight, T (triplet, two-thirds of the interval) or DOT (one and a half times the interval).

In a browser, the first Q-Link moves the item cursor; other sound controls are inactive. Save/export forms use the first two controls for name position and character. Touch knobs and proxies were checked; physical Q-Link rotation and held-pad Repeat remain separate acceptance items.

### MIDI notes

LIBRARY offers **C MAJOR** (default) and **CHROMATIC**. These are MIDI-note mappings, not direct physical pad identifiers. C Major starts at MIDI 24 and uses `24,26,28,29,31,33,35,36,38,40,41,43,45,47,48,50`. Chromatic uses 36–51. Match the MPC’s Pad Perform notes if physical pad order differs. Velocity controls hit level. Open/closed hats share the default choke group. MIDI note-off lets normal one-shot tails finish. Changing layouts, reset or MIDI CC120/123 clears held repeats.

## Generate a pattern

PATTERN uses the currently loaded kit. New projects use **16 PAD** mode. Press **ROLL PATTERN** to generate a rhythm: the primary loaded Kick and Snare stay active, one available hat/ride timekeeper is chosen, then zero to two supporting accents. Locked ON/OFF states are respected. Missing samples and Rule Off do not sound.

Kick keeps the downbeat with varied syncopation; Snare anchors beats 2 and 4 with quieter ghosts. Other roles use separate timing windows to avoid generated onset collisions. Kick/Snare may overlap supporting instruments. Sample tails and deliberate manual edits can overlap.

Use **PREVIEW** for local playback at the plugin BPM. **FOLLOW HOST** takes priority and follows MPC transport. Playback repeats the current phrase; it does not regenerate each pass. A footer status reports the active-lane count. Global Dice retains manually chosen divisions, density, roll amount and lengths; it replaces unlocked lanes’ generated seeds and manual overrides and may change which unlocked instruments are active.

![Actual Crate Dice 0.5.8 PATTERN on MPC XL](/images/crate-dice-pattern-0.5.8.webp)

### Individual rhythm Dice and locks

The die beside a lane lock regenerates **only that lane’s complete 1/2/4-bar phrase**, replacing its manual step edits. It preserves Enabled (including OFF), Division, Density, Roll Amount, Length, all other lanes and every sample assignment. It does not automatically activate an OFF lane. A small or fixed anchor rule can produce the same visible positions with different velocities.

Rhythm locks are independent of MAIN sample locks. They preserve generated seeds, manual steps and captured timing windows during Dice. A locked die is gray and inactive. Global Swing/Accent/Humanize are shared and still affect locked lanes. Manual edits remain available.

### Lane length and density

Each lane has its own **1 BAR / 2 BARS / 4 BARS** dropdown. Short phrases repeat exactly at their local period through the longest active, loaded, non-Off lane. Disabled or missing lanes do not extend the cycle. **VIEW BAR 1–4** changes the editing window only; editing bar 3 of a one-bar lane edits that lane’s sole bar.

For all non-Kick/Snare roles, C LANE offers **Division / Density / Roll Amount / Length**. Division supports straight, dotted and triplet grids. Density selects a proportion of available grid points within the lane’s private timing windows; 100% does not mean every unconstrained step. Roll Amount adds short subdivisions at eligible hits; the rule limits complexity. There is **no automatic BPM density compensation**. Set finer divisions and higher density yourself at slower tempos. Kick/Snare use Rule and Length; unused auxiliary controls are hidden.

Legacy **4 PART** mode uses the first loaded Kick, Snare, Hat and Perc matching its four rules. Mode changes do not change samples. Individual Dice has a persistent lane seed override; global Dice clears unlocked overrides. Unsupported or secondary lanes do not become playable merely by rolling them in 4 PART.

## Edit the step grid

The screen shows four lanes × 16 steps. **PADS 1–4 / 5–8 / 9–12 / 13–16** selects the visible group. Touch a lane title, use D MORE → Select Pad, or play a physical MIDI pad to select a lane without drawing a note. There is no hardware-pad step-entry mode.

Tap an empty cell to add a note. Tap an existing note to select it; tap the selected note again to erase it. Amber outlines show selection and bar height indicates velocity. Adding a note enables that lane and selects 16 PAD mode.

| PATTERN bank | 1 | 2 | 3 | 4 |
|---|---|---|---|---|
| A STEP | Velocity 1–127 | Nudge ±50 ms | Chance 0–100% | Ratchet 1/2/3/4/6/8x |
| B GROOVE | Rule: Off/Sparse/Groove/Busy | Swing | Accent | Humanize |
| C LANE, auxiliary | Division | Density | Roll Amount | Length |
| D MORE | BPM | Mode | Enabled | Select Pad |

Touch a knob or turn its Q-Link to show its bank. Swing shifts alternating attacks without drifting the phrase; Accent shapes a strong/weak/medium/weak cycle; Humanize adds bounded timing and velocity variation. Chance is deterministic within a cycle and changes between cycles; all ratchets in a cell share its probability decision. Explicit step edits take precedence over generated hits in that sixteenth cell.

**COPY** captures the selected lane’s visible bar, **PASTE** writes it into the selected lane/bar and **CLEAR BAR** mutes that bar. Copying generated subdivisions maps them to supported step ratchets; it is a grid copy, not an arbitrary-resolution event copy.

## Save and recall

**SAVE KIT** stores sound assignments, roles, locks, sound settings, per-pad Repeat and source roots. It does not store the pattern, browser position, open dialogs or temporary audition. **REFERENCE WAVS** keeps original paths; **INCLUDE WAVS** copies dependencies into a portable folder using relative paths. Keep all portable files together.

Saving over an existing named target requires a second confirmation. Previous portable folders are retained in `Content/Kits/.History/`. **SAVE AS NEW** uses an unused name. **LOAD KIT** opens `.cdkit` or portable `Kit.cdkit`. An existing registered randomization library and source ON/OFF states are preserved; collected kit files remain playback dependencies rather than replacing that pool. If no library exists, kit sources supply an initial fallback. Older kits remain readable.

The MPC header PRESET contains only **Startup Kit**. Use the plugin’s LOAD/SAVE for sound kits. Save the **MPC project or host preset** to retain the full pattern, edits, lane controls, sources and playback state. Automated parameter/state tests pass; native MPC project recall is not yet certified.

## Export XPM and MIDI

**EXPORT XPM** saves a native sound program and copied WAV dependencies in a new directory, using a unique name rather than overwriting an export. WAV files must remain beside the XPM. Exported audio is PCM24 with Decay and short edge fades printed in; Level, Tune and choke remain native program settings. Only the first 16 instruments are populated. Repeat and pattern events are not embedded in XPM. XPM import into Crate Dice is not supported.

**EXPORT MIDI** writes a standard type-0 file at 960 PPQ into `Content/Exports`, covering the active cycle (1/2/4 bars). It repeats shorter lanes, uses current pad notes, velocities and timing, bakes a cycle’s probability decisions, and writes paired note-offs and an end-of-track event. Import it into an MPC sequence using Crate Dice or the corresponding exported kit. Note mapping must match the destination. Generated notes are exported to a file; the plugin cannot send live generated MIDI into MPC tracks. Export names are unique.

Exporting samples does not grant new redistribution rights. Personal commercial kits remain subject to their source license.

## Verification and limits

0.5.8 passes native/ARM32/ARM64 builds, SDK validation, automated core/sampler/workspace, repeat, pattern, MIDI, manual-edit, low-stack and idle-notification regressions. Host simulation reports **18 PASS / 1 WARN / 0 FAIL**: its known warning is non-parameter kit-state normalization on re-save; all 2,212 parameters restore.

Actual 0.5.8 MPC XL touchscreen checks cover individual sound/rhythm Dice, independent locks, gray disabled buttons, lane pages and preservation of unrelated sounds/rhythms. All 504 installed files matched SHA-256 readback; 69 personal Content files were preserved. Earlier actual checks cover portable kits, sample audition and native XPM resolution. The owner confirmed physical-pad selection; hardware UI latency has not been measured. A 0.5.7 actual USB-audio unload/load recording was silent; startup silence regressions still pass in 0.5.8.

Physical Q-Link rotation, held-pad Note Repeat, native MPC project recall, physical exported-XPM performance and worst-case hardware CPU remain uncertified. The original Internal Error had no available device crash trace; a reproduced limited-stack failure was fixed and remote tests did not reproduce that error. Other MPC models were not tested. This release remains a **public preview**.

Source code is MIT. Space Grotesk typography is SIL OFL 1.1; the official shared SDK is separately MIT. User libraries retain their own licenses. No personal samples, kit manifests, QA logs or device credentials are bundled.
