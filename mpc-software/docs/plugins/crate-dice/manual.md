# Crate Dice manual

Version 0.7.1 · public preview · manufacturer kim

Build playable drum kits from WAV folders on your MPC, generate and edit rhythms, then export a sound kit as XPM a performance as MIDI or the complete processed pattern as WAV. No sample library is included. The screenshots below are actual MPC XL captures of a personal test library, which is not part of the download.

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

![Actual Crate Dice 0.6.6 MAIN on MPC XL; unchanged main layout](/images/crate-dice-main-0.6.6.webp)

The bottom row is pads 1–4; the top row is 13–16. Default roles are Kick/Snare/Closed Hat/Open Hat, Clap/Snap/Hat 2/Snare 2, Perc 1–4, and FX/Texture/Sub/Crash. Family colors do not control physical pad LEDs. Waveform bars describe assigned audio; incoming MIDI flashes a pad’s outline. A missing role can legitimately show **No sample**.

## Folders and sample classification

**LIBRARY** or **SOURCE FOLDERS** manages up to 32 source roots. Enable, disable, rescan or remove roots; removal never deletes original files. Classification checks filenames, then nearby folder names within the selected root. Recognized roles include kick, snare, clap, snap, open/closed hat, percussion, tom, crash, ride, FX, texture and sub. Short aliases such as `bd` and `sd` must be separate tokens. Ambiguous hats are not guessed as open or closed. Loop-tagged WAVs are excluded from Roll Kit, individual sound Dice, MATCH ROLE and sample arrows. Detection uses folder/file tokens `loop`, `loops`, `drumloop`, `drumloops`, `toploop`, `toploops`, the existing `break`/`breaks` tags, and explicit BPM notation such as `120bpm`, `BPM120` or `120 BPM` (30–400). Loop evidence is checked through the full file path, including the selected source folder's ancestors. Duration is not a filter: long crashes and textures remain usable. Untagged loops may still be treated as one-shots; this is name/path classification, not acoustic analysis.

**CHOOSE → ALL WAVS** includes these files for explicit manual selection. Existing assignments are preserved. Manual assignment or pad-role editing never removes the file's loop exclusion from future Dice.

The selected pad’s **SOURCE** restricts it to one source or **ALL ACTIVE SOURCES**; **ROLE** changes its drum family. **CHOOSE → MATCH ROLE** lists matching candidates; **ALL WAVS** permits manual selection from other indexed files. Lists use PREV/NEXT pages. X or outside touch closes a sidebar. Empty rows and unused Q-Link guides are hidden.

Limits: 50,000 indexed WAVs, recursion depth 24 and 4,096 browser entries. Overlapping roots are deduplicated; symlinks are not followed. Playback supports mono/stereo WAV, 8–192 kHz, at most 16 MiB and 16 seconds per file, with a 128 MiB decoded-kit budget.

## Sound Dice and sample locks

The large closed cyan lock protects a sample from randomization; the open lock allows changes. **UNLOCK ALL** opens all 16 sample locks. Manual sample choices remain possible while locked.

- **Individual sample die:** changes that pad’s sample only, respecting role and active-source restrictions. It does not automatically audition; use PLAY or a physical pad.
- **ROLL KIT:** changes every unlocked sample. It never regenerates rhythms.

Both preserve sound settings, pad/master FX and Repeat settings. Percussion assignments avoid duplicate files where possible. If there is no different eligible sample, the existing assignment stays; this does not mean the lock is stuck. A locked individual die is gray and inactive.

## Sound controls and Note Repeat

MAIN has four control banks. Touch the bank button below the pad grid, a displayed knob, or use its Q-Link.

| MAIN bank | 1 | 2 | 3 | 4 |
|---|---|---|---|---|
| A SOUND | Level | Tune | Decay | Pad Dist |
| B PLAY / FX | Repeat Rate | Pan | Filter | Room Send |
| C MASTER FX | Compress | Distortion | Dust | Room |
| D OUTPUT | Clipper | Output | — | — |

Level is−60 to+6dB; Tune±24semitones; Decay5–16,000ms; Pad Dist0–100%. A4 affects only the selected drum; C2 affects the complete mix. Filter is a low-pass. Room Send feeds the master Room reverb. Output is the final master volume. Dice preserves these values.

**NORMALIZE** toggles only the selected drum. It applies non-destructive gain toward−3dBFS source peak, capped at32x for quiet material. Original WAV files are unchanged. Kit formatv5 stores per-pad FX; older kits load with pad DistortionOff. Master FX belong to the MPC project/host preset, not a named sound kit.

Each pad stores its own Repeat switch and rate. Select it, enable **REPEAT**, then hold its MIDI pad: the first strike is immediate and subsequent strikes follow host BPM. Release stops future strikes; the last sample tail may finish. Enabling Repeat alone is silent. **PLAY** is a one-shot audition. Rates are 1/4, 1/8, 1/16, 1/32 and 1/64, each straight, T (triplet, two-thirds of the interval) or DOT (one and a half times the interval).

In a browser, the first Q-Link moves the item cursor; other sound controls are inactive. Save/export forms use the first two controls for name position and character. Touch knobs and proxies were checked; physical Q-Link rotation and held-pad Repeat remain separate acceptance items.

### MIDI notes

LIBRARY offers **C MAJOR** (default) and **CHROMATIC**. These are MIDI-note mappings, not direct physical pad identifiers. C Major starts at MIDI 24 and uses `24,26,28,29,31,33,35,36,38,40,41,43,45,47,48,50`. Chromatic uses 36–51. Match the MPC’s Pad Perform notes if physical pad order differs. Velocity controls hit level. Open/closed hats share the default choke group. MIDI note-off lets normal one-shot tails finish. Changing layouts, reset or MIDI CC120/123 clears held repeats.

## Generate a pattern

PATTERN uses the currently loaded kit. New projects use **16 PAD** mode. Press **ROLL PATTERN** to generate a rhythm: the primary loaded Kick and Snare stay active, one available hat/ride timekeeper is chosen, then zero to two supporting accents. Locked ON/OFF states are respected. Missing samples and Rule Off do not sound.

Kick keeps the downbeat with varied syncopation; Snare anchors beats 2 and 4 with quieter ghosts. Other roles use separate timing windows to avoid generated onset collisions. Kick/Snare may overlap supporting instruments. Sample tails and deliberate manual edits can overlap.

Use **PREVIEW** for local playback at the plugin BPM. **FOLLOW HOST** takes priority and follows MPC transport. Playback repeats the applied phrase; it does not regenerate each pass. In 0.6.6, Rule, Division, Density, Roll Amount, Swing, Accent, Humanize, Enabled, Mode and Length prepare the next generation; press ROLL PATTERN to apply them. Manual cell and note-property editing remains immediate. Pending controls do not change exported MIDI/WAV until applied, and both pending and applied settings survive project recall. A footer status reports the active-lane count. Global Dice retains manually chosen divisions, density, roll amount and lengths; it replaces unlocked lanes’ generated seeds and manual overrides and may change which unlocked instruments are active.

![Actual Crate Dice 0.6.6 PATTERN on MPC XL; unchanged drum editing layout](/images/crate-dice-pattern-0.6.6.webp)

### Individual rhythm Dice and locks

The die beside a lane lock regenerates **only that lane’s complete 1/2/3/4-bar phrase**, replacing its manual step edits. It preserves Enabled (including OFF), Division, Density, Roll Amount, Length, all other lanes and every sample assignment. It does not automatically activate an OFF lane. A small or fixed anchor rule can produce the same visible positions with different velocities.

Rhythm locks are independent of MAIN sample locks. They preserve generated seeds, manual steps and captured timing windows during Dice. A locked die is gray and inactive. Global Swing/Accent/Humanize are shared and still affect locked lanes. Manual edits remain available.

### Global BREAK row (0.7.0)

Open **PATTERN → BREAK**, the fifth selector after the four drum pages. This is one common mute lane, separate from all sixteen drums. Touch a step to light it: all drums are silent during that sixteenth-note cell. Touch again to remove it; adjacent cells make a longer gap. The clock keeps running. Two-millisecond fades soften the edges, and existing Room/master tails remain audible.

![Actual Crate Dice 0.7.0 global BREAK row on MPC XL](/images/crate-dice-break-0.7.0.webp)

**Enabled** bypasses the mute lane without erasing its cells. Set **Phrase Length** to 1/2/3/4 bars, **Gap Size** to 1–4 steps, **Max Gaps** to 1–4, and **Placement** to Phrase End or Random; then press the die beside the BREAK lock. These generation choices wait for Dice. Random avoids first beats and places at most one gap per bar. The BREAK die changes no drum samples or drum seeds.

**ROLL PATTERN** also regenerates enabled, unlocked BREAK. Locking BREAK protects its cells and applied phrase length. Direct step edits, and contextual **COPY / PASTE / CLEAR BAR**, apply immediately. Use VIEW BAR to edit its phrase. A disabled or empty BREAK does not extend the drum cycle; otherwise different lengths meet at a common cycle up to twelve bars.

This page uses touch controls; existing drum Q-Link assignments remain on the drum pages and their guides are hidden here. Return through PADS 1–4, 5–8, 9–12 or 13–16 to edit drums.

MIDI export omits attacks inside BREAK cells. WAV renders the same mute envelope and effect tails. Sound-kit and XPM exports are unchanged: BREAK is pattern information, not a change to the saved drum sounds.

### END FILL (0.7.1)

Select **PATTERN → END FILL**, the sixth selector. Choose **OFF / Last ½ Beat / Last 1 Beat / Last 2 Beats**, **Sparse / Medium / Busy** and **Snare / Hats + Perc / Mixed**. Default is OFF. Choices prepare the next fill; they do not regenerate the playing phrase while you adjust them.

![Actual Crate Dice 0.7.1 END FILL page on MPC XL](/images/crate-dice-end-fill-0.7.1.webp)

Press the small **ROLL FILL ONLY** die to apply only these choices and a new fill seed. Drum patterns, sample assignments and BREAK seeds stay intact. If the length is OFF, this die starts with Last 1 Beat, retaining the current amount and instrument choice. **ROLL PATTERN** also regenerates an enabled, unlocked fill. To turn it off, choose OFF and press ROLL PATTERN; the fill must be unlocked to apply that change.

The padlock protects the **applied** fill choices and seed during both Dice operations. You can prepare different choices while locked; they wait until you unlock and roll. An individual drum-lane die does not commit pending fill choices.

A fill replaces eligible attacks at the end of the **complete common cycle**. It does not stack extra notes or lengthen the pattern. For example, a three-bar drum phrase and four-bar BREAK meet every twelve bars, so END FILL appears only at the end of bar twelve. To hear it more often, use compatible shorter phrase lengths.

Only loaded, enabled and rhythm-unlocked target lanes participate. Kick and locked drums remain intact. If no suitable targets exist, no notes are removed or added. Sparse fills leave space; Medium and Busy introduce more subdivisions with varied velocity. BREAK has priority and can silence fill attacks. Existing Room/master tails continue.

The drum-page steps show the applied fill. Underlying manual notes in that end window reappear when the fill is disabled. MIDI exports the resulting note sequence, and WAV renders it through the same sampler and FX. XPM and sound-kit export contain sounds rather than this pattern. MPC project/preset state retains both pending and applied choices; older projects default to OFF.

This is a touch page: drum Q-Link guides and bar clipboard buttons are hidden, and hidden drum Q-Link edits are guarded. Return with PADS 1–4, 5–8, 9–12, 13–16 or BREAK. MAIN and PATTERN remain the only bottom tabs.

### Lane length and density

In 0.6.6, each lane has direct **1 / 2 / 3 / 4** bar buttons. Generation settings wait until **ROLL PATTERN** (or that lane’s die) is pressed. Short phrases repeat exactly at their own period; the cycle closes when all active loaded lanes meet, up to twelve bars for three- and four-bar phrases. Disabled or missing lanes do not extend the cycle. **VIEW BAR** shows four bars at a time; arrows expose later cycle bars. It changes the editing window only; editing bar 3 of a one-bar lane edits that lane’s sole bar.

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

## Export XPM, MIDI and WAV

**EXPORT → XPM SOUND KIT** saves a native program with WAV dependencies beside it, in a new uniquely named directory. Decay, Normalize, Filter and pad Distortion are printed into PCM24 audio; Level, Pan, Tune and choke stay native settings. Only the first16instruments are populated. The printed distortion captures the current pad drive at full velocity. Later native velocity/tuning act after the baked effects and can differ from the live nonlinear chain. Printed PCM24 is limited to full scale. Repeat/pattern events, Room Send, reverb and all master FX are excluded. XPM import into Crate Dice is not supported.

**EXPORT MIDI** writes a standard type-0 file at 960 PPQ into `Content/Exports`, covering the active cycle (a common cycle up to twelve bars). It repeats shorter lanes, uses current pad notes, velocities and timing, bakes a cycle’s probability decisions, and writes paired note-offs and an end-of-track event. Import it into an MPC sequence using Crate Dice or the corresponding exported kit. Note mapping must match the destination. Generated notes are exported to a file; the plugin cannot send live generated MIDI into MPC tracks. Export names are unique.

**EXPORT → WAV PATTERN + FX** prints one complete active cycle of up to twelve bars at the current BPM, with pad FX, master Compress/Distortion/Dust/Room/Clipper and Output. The stereo44.1kHz PCM24 file includes a bounded sample/reverb tail (up to16seconds). Chance decisions are baked for that cycle. Live and offline rendering share the same sampler and FX. Existing export files are preserved through unique names.

Exporting samples does not grant new redistribution rights. Personal commercial kits remain subject to their source license.

## Verification and limits

0.7.1 adds 22,460,502 fill assertions plus pending/applied, lock and recall regressions. Actual MPC XL touch tests and four native MIDI exports confirm that fill Dice preserves kick notes and everything before the final two beats; a locked fill produces identical MIDI. Actual stereo PCM24 WAV export is nonzero. The final NVMe installation matched761files and preserved135original Content files. A native User preset was saved/restored, and no app restart or SD access was needed. Physical Q-Link rotation, full-project recall and worst-case device CPU remain uncertified.

0.7.0 global BREAK was checked on MPC XL OS3.10.1.12: touch-step editing, bypass, lock, independent Dice, old native plugin-preset recall and mixed phrase lengths. Actual USB audio measured a 0.298-second mute every 2.4 seconds at 100 BPM with two lit steps; bypass restored the original drums. The final NVMe installation matched all685staged files and retained135existing Content files. SD was not accessed. Native tests include2,335,895BREAK assertions, concurrent knob/Roll stress and live-versus-WAV agreement within6.71e-8. Whole-project recall, physical Q-Link rotation and worst-case hardware CPU remain uncertified.

0.7.0 passes native/ARM32/ARM64 builds, SDK validation and the automated regression suite. Host simulation reports **18 PASS /1 WARN /0 FAIL**: non-parameter kit-state normalization on re-save; all2,453parameters restore.98,496XPM-FX assertions cover mono/stereo and multiple sample rates. Humanized hits retain logical cell addresses for display/erase; cursor publication uses a single audio-derived bar/step snapshot.

Actual MPC XL OS3.10.1.12 checks cover pad/master FX, independent pad amounts, MAIN/PATTERN export dialogs and step alignment. The same14-sound kit was exported dry and with kick Filter/Distortion: all dependencies resolved,13unmodified drum WAVs were byte-identical, and the processed kick matched the shared-DSP calculation within2.38419e−7. Full-FX WAV export was also checked on0.6.1.548installed/original files matched readback;85personalContent files were preserved. No SD access. Earlier individual Dice/lock/pad-selection acceptance remains applicable.

Physical Q-Link rotation, held-pad Note Repeat, native MPC project recall, physical exported-XPM performance and worst-case hardware CPU remain uncertified. The original Internal Error had no available device crash trace; a reproduced limited-stack failure was fixed and remote tests did not reproduce that error. Other MPC models were not tested. This release remains a **public preview**.

Source code is MIT. Space Grotesk typography is SIL OFL 1.1; the official shared SDK is separately MIT. User libraries retain their own licenses. No personal samples, kit manifests, QA logs or device credentials are bundled.

## 0.6.4: distortion types

MAIN **A SOUND** offers **SOFT / HARD / FOLD** for the selected pad, with amount on **A4 PAD DIST**. **C MASTER FX** offers an independent type for the whole mix, with amount on **C2 DISTORT**. The three type buttons are touch controls; existing Q-Link assignments stay unchanged.

SOFT preserves the former rounded saturation. HARD drives into clipping for aggressive distortion; FOLD folds the driven waveform for a metallic, fractured character. Amount0bypasses distortion in every type. Mode/amount changes are smoothed. Pad Dice and rhythm Dice preserve FX.

Named kit v6 saves all16pad types; older kits default toSOFT. Master type saves in the full host/project state, alongside master amounts. XPM prints the pad type and excludes masterFX; WAV prints both. Full-velocity/pitch and PCM24 limitations above still apply. Actual remote MPC XL checks, exact installation hashes and remaining physical/CPU/project-recall limits are recorded under the source project's design/device-0.6.4.
