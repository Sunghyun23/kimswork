# Crate Dice manual

Version 0.9.1 · public preview · manufacturer kim

Build playable drum kits from WAV folders on your MPC, generate rhythms, then export a sound kit as XPM a performance as MIDI or the complete processed pattern as WAV. No sample library is included. The screenshots below are actual MPC XL captures of a personal test library, which is not part of the download.

## Install or upgrade

Requires MPC standalone OS **3.10.1 or later**, **Enable Enhancements** and **External Plugin Support** under Preferences → Enhancements (Beta). Unzip the release and copy `kim - VST - Crate Dice` into a drive’s `VST2 Plugins` folder. Restart the MPC app or unload and reload the plugin. Create a Plugin track and select **kim → Crate Dice**. MAIN opens first; GROOVE is the second bottom tab.

Before upgrading, back up the existing plugin folder. Merge the new program files while **preserving Content/Kits, Content/Exports, source configuration and personal sample dependencies**. Do not delete the old folder with its saved data. Both ARM32 and ARM64 binaries are included; actual remote screen checks were performed on MPC XL OS 3.10.1.12.

## Make your first kit

1. Press **+ FOLDER**, choose a drive and open a drum-sample folder. **UP FOLDER** returns to its parent.
2. Press **USE THIS FOLDER** to index the folder and subfolders. Source files remain unchanged.
3. Press **ROLL KIT** to assign matching sounds to unlocked pads.
4. Touch a pad to select it, then use **PLAY**, sample arrows or **CHOOSE**. Playing a physical MIDI pad also selects its corresponding sound and pattern lane.
5. Lock favorite samples. Use the small die beside a lock to change just one sound, or **ROLL KIT** to change all unlocked sounds.
6. Save a named kit or export XPM. Open **GROOVE** to generate a rhythm.

![Actual Crate Dice 0.9.1 MAIN on MPC XL](/images/crate-dice-main-0.9.1.webp)

The bottom row is pads 1–4; the top row is 13–16. Default roles are Kick/Snare/Closed Hat/Open Hat, Clap/Snap/Hat 2/Snare 2, Perc 1–4, and FX/Texture/Sub/Crash. Family colors do not control physical pad LEDs. Waveform bars describe assigned audio; incoming MIDI flashes a pad’s outline. A missing role can legitimately show **No sample**.

## Folders and sample classification

**LIBRARY** or **SOURCE FOLDERS** manages up to 32 source roots. Enable, disable, rescan or remove roots; removal never deletes original files. Classification checks filenames, then nearby folder names within the selected root. Recognized roles include kick, snare, clap, snap, open/closed hat, percussion, tom, crash, ride, FX, texture and sub. Short aliases such as `bd` and `sd` must be separate tokens. Ambiguous hats are not guessed as open or closed. Loop-tagged WAVs are excluded from Roll Kit, individual sound Dice, MATCH ROLE and sample arrows. Detection uses folder/file tokens `loop`, `loops`, `drumloop`, `drumloops`, `toploop`, `toploops`, the existing `break`/`breaks` tags, and explicit BPM notation such as `120bpm`, `BPM120` or `120 BPM` (30–400). Loop evidence is checked through the full file path, including the selected source folder's ancestors. Duration is not a filter: long crashes and textures remain usable. Untagged loops may still be treated as one-shots; this is name/path classification, not acoustic analysis.

**CHOOSE → ALL WAVS** includes these files for explicit manual selection. Existing assignments are preserved. Manual assignment or pad-role editing never removes the file's loop exclusion from future Dice.

The selected pad’s **SOURCE** restricts it to one source or **ALL ACTIVE SOURCES**; **ROLE** changes its drum family. **CHOOSE → MATCH ROLE** lists matching candidates; **ALL WAVS** permits manual selection from other indexed files. Lists use PREV/NEXT pages. X or outside touch closes a sidebar. Empty rows and unused Q-Link guides are hidden.

Limits: 50,000 indexed WAVs, recursion depth 24 and 4,096 browser entries. Overlapping roots are deduplicated; symlinks are not followed. Playback supports mono/stereo WAV, 8–192 kHz, at most 16 MiB per file, with a 128 MiB decoded-kit budget. Long one-shots are not rejected solely by duration. The decoded size is checked before loading audio buffers.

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

## Generate a groove

Open **GROOVE**, the second bottom tab. All sixteen drums are visible in MPC pad order. Touch an instrument or play its mapped MIDI pad to select it. The selected instrument appears in the panel on the right. This is a generator overview; it does not draw or edit individual notes.

New projects use **16 PAD** mode. **ROLL PATTERN** keeps the primary loaded Kick and Snare active, selects an available hat/ride timekeeper, then chooses zero to two supporting accents. Locked ON/OFF states remain intact. Missing samples and Rule Off do not sound. Kick keeps the downbeat with varied syncopation; Snare anchors beats2and4 with quieter ghosts. Other roles use separate timing windows to limit generated onset collisions. Natural sample tails can still overlap.

![Actual Crate Dice 0.9.1 GROOVE on MPC XL](/images/crate-dice-groove-0.9.1.webp)

### Edit directly; roll for a new idea

Rule, Division, Density, Roll Amount, Enabled and Length now apply directly to the selected drum. No Dice press is needed. A change keeps every seed and other auxiliary drums' timing windows intact. Changing Length can change the longest shared cycle, repeating or truncating other phrases without rerolling their local rhythm.

Rapid edits are coalesced into worker updates about every50ms (at most20updates/second). Audio reads an immutable completed plan; it never builds patterns. The last knob value is retained, and exports/saves flush queued edits. Shared Swing/Accent/Humanize intentionally affect the whole groove.

**ROLL PATTERN** explicitly randomizes the unlocked groove. Individual Dice randomizes its own lane/function. Locks protect Dice; deliberate edits still apply while locked. Opening a new instance remains silent and starts at MAIN.

| GROOVE bank | 1 | 2 | 3 | 4 |
|---|---|---|---|---|
| A RHYTHM | Rule | Division | Density | Length |
| B FEEL | Swing | Accent | Humanize | Roll Amount |
| C PLAY | Preview BPM | Select Pad | Enabled | Mode |
| D BREAK | Phrase | Gap Steps | Max Gaps | Placement |

Touch A–D below the overview to display that group. Turning a mapped Q-Link shows its group. Selecting another pad preserves the displayed group. **Rule** is Off/Sparse/Groove/Busy. **Enabled** controls the selected lane. Division, Density and Roll Amount apply to auxiliary roles; their unused controls are hidden for Kick/Snare. Swing offsets alternating attacks; Accent shapes a strong/weak/medium/weak cycle; Humanize adds bounded timing and velocity variation. Preview BPM, selection and playback switches act immediately.

**Division** offers 1/4,1/8,1/16,1/32and1/64, each straight, triplet or dotted. Density selects a proportion of available points within a lane's timing windows;100%does not mean every unconstrained step. Roll Amount adds short subdivisions at eligible attacks. There is no automatic BPM compensation: choose finer divisions and density yourself at slower tempos.

**PREVIEW** starts local playback at the plugin BPM. **FOLLOW HOST** takes priority and follows MPC transport. Playback repeats the applied phrase; it does not generate a new phrase every pass.

### Rhythm Dice and locks

Each overview pad has its own rhythm die and lock, separate from MAIN sample Dice/locks. The individual rhythm die regenerates only that lane's complete phrase. It preserves Enabled (including OFF), Rule, Division, Density, Roll Amount, Length, every other lane and all sample assignments. An OFF lane is not automatically enabled. Small or fixed anchor rules may retain positions while changing velocities.

**ROLL PATTERN** may change which unlocked instruments are active and replaces unlocked rhythm seeds. Rhythm locks protect seeds, saved manual overrides and timing ownership. Global Swing/Accent/Humanize remain shared controls. A locked die is gray and inactive.

### Phrase length and cycle

Each drum has a **1/2/3/4-bar** phrase set with A RHYTHM → Length. The complete cycle uses the **longest active loaded drum phrase or enabled nonempty BREAK phrase**, at most four bars. Three-bar drums plus four-bar BREAK produce **four bars**, never twelve. Shorter lanes repeat locally and their last repetition is cut at the shared cycle boundary. All lanes restart at that boundary. Missing/disabled drums and empty/disabled BREAK do not extend the cycle.

Legacy **4 PART** mode uses the first loaded Kick, Snare, Hat and Perc for its four role-group rules. The selected Rule and Enabled controls target that role group; unsupported/secondary lanes do not become playable simply by rolling them. Mode changes do not change samples.

### Global BREAK

Select **GROOVE → BREAK**. BREAK creates short silences shared by all drums, outside their sixteen individual rhythms. Set Phrase Length1/2/3/4bars, Gap Size1–4sixteenth steps, Max Gaps1–4and Placement **Phrase End / Random**, then press **ROLL BREAK ONLY**. Choices apply immediately using the existing seed. Random generation avoids downbeats and places at most one gap per chosen bar. The individual die changes no drum samples or drum seeds.

**Enabled** bypasses BREAK without deleting its saved mask. **ROLL PATTERN** also regenerates enabled, unlocked BREAK. Its lock protects the applied phrase and silence mask. The clock continues, short fades soften the edges and existing Room/master tails remain audible. This choice page hides unrelated drum Q-Link guides; return with **GROOVE**. D BREAK controls remain available from the overview.

MIDI omits attacks in BREAK gaps. WAV renders the same mute envelope with effect tails. XPM contains sounds, so BREAK does not change it.

### END FILL

Select **GROOVE → END FILL**. Choose **OFF / Last½Beat / Last1Beat / Last2Beats**, **Sparse / Medium / Busy** and **Snare / Hats+Perc / Mixed**. Default is OFF. Choices apply immediately using the existing fill seed.

**ROLL FILL ONLY** applies only the fill choices and a new seed, preserving drum and BREAK seeds. If length is OFF, this die activates Last1Beat. **ROLL PATTERN** also regenerates enabled, unlocked fill. To disable it, choose OFF; it takes effect directly.

The fill lock protects the result during Dice. Direct length, amount and instrument edits still apply with the same seed; they do not reroll any drum.

A fill replaces eligible attacks at the end of the **longest active cycle**, without adding bars. A3bar drum plus4bar BREAK places the fill at the end of bar4. Only loaded, enabled and rhythm-unlocked targets participate; Kick and locked drums stay intact. Missing candidates produce no added/removed notes. BREAK has priority. MIDI and WAV include the resulting pattern; XPM contains sounds, not rhythms.

END FILL is a touch-choice page. Hidden drum/BREAK Q-Link edits are guarded; return with **GROOVE** or **BREAK**.

### Keep the current editing view

As of0.8.1, incoming MIDI notes update the selected drum without closing BREAK or END FILL. Host-loop restart, transport stop and reset preserve the current editor. Use GROOVE / END FILL / BREAK to navigate explicitly. Loading a new instance or host preset still opens MAIN.

### Existing projects

Version0.8.0 removes the step grid, View Bar, note-property controls and bar copy/paste/clear from the interface. Existing manual-note and BREAK-mask data remain in project/preset state and continue playing. Older pending-only controls synchronize to their saved applied snapshot on recall, preserving the audible pattern. Opening the new interface does not regenerate them. Dice replaces unlocked old overrides using the same randomization policy. Existing parameter IDs are retained, with three controls appended (2,456total).

## Save and recall

**SAVE KIT** stores sound assignments, roles, locks, sound settings, per-pad Repeat and source roots. It does not store the pattern, browser position, open dialogs or temporary audition. **REFERENCE WAVS** keeps original paths; **INCLUDE WAVS** copies dependencies into a portable folder using relative paths. Keep all portable files together.

Saving over an existing named target requires a second confirmation. Previous portable folders are retained in `Content/Kits/.History/`. **SAVE AS NEW** uses an unused name. **LOAD KIT** opens `.cdkit` or portable `Kit.cdkit`. An existing registered randomization library and source ON/OFF states are preserved; collected kit files remain playback dependencies rather than replacing that pool. If no library exists, kit sources supply an initial fallback. Older kits remain readable.

The MPC header PRESET contains only **Startup Kit**. Use the plugin’s LOAD/SAVE for sound kits. Save the **MPC project or host preset** to retain the full pattern, edits, lane controls, sources and playback state. Automated parameter/state tests pass; native MPC project recall is not yet certified.

## Export XPM, MIDI and WAV

**EXPORT → XPM SOUND KIT** saves a native program with WAV dependencies beside it, in a new uniquely named directory. Decay, Normalize, Filter and pad Distortion are printed into PCM24 audio; Level, Pan, Tune and choke stay native settings. Only the first16instruments are populated. The printed distortion captures the current pad drive at full velocity. Later native velocity/tuning act after the baked effects and can differ from the live nonlinear chain. Printed PCM24 is limited to full scale. Repeat/pattern events, Room Send, reverb and all master FX are excluded. XPM import into Crate Dice is not supported.

**EXPORT → MIDI PATTERN → SAVE MIDI PATTERN** writes a standard type-0 file at960PPQ into the selected output folder (default `Content/Exports`), covering the active cycle (the longest active phrase, up to four bars). It repeats shorter lanes, uses current pad notes, velocities and timing, bakes a cycle’s probability decisions, and writes paired note-offs and an end-of-track event. Import it into an MPC sequence using Crate Dice or the corresponding exported kit. Note mapping must match the destination. Generated notes are exported to a file; the plugin cannot send live generated MIDI into MPC tracks. Export names are unique.

**EXPORT → WAV PATTERN + FX** prints one complete active cycle of up to four bars at the current BPM, with pad FX, master Compress/Distortion/Dust/Room/Clipper and Output. The stereo44.1kHz PCM24 file includes a bounded sample/reverb tail (up to16seconds). Chance decisions are baked for that cycle. Live and offline rendering share the same sampler and FX. Existing export files are preserved through unique names.

Exporting samples does not grant new redistribution rights. Personal commercial kits remain subject to their source license.

## Verification and limits

Version0.9.0 passes the full UBSan suite,44live-edit isolation/seed/lock/recall checks,5,000rapid knob sweeps with concurrent audio,32KiBrender stress and58navigation checks. Native and bothARM builds pass; SDK reports zeroerrors/warnings and host simulation18PASS/1knownWARN/0FAIL. Live updates are coalesced on the worker; no audio-thread generation is added.

Actual MPC XL OS3.10.1.12: after changing Closed Hat Density100%to0% without pressing Dice, native MIDI exports show16hat attacks becoming0. Every other drum's note times, velocities and note-offs match, and both files remain four bars. The original kit/settings were restored fromLiveqa.xpl.691installed files match hashes;194originalContent files remain intact; noSDaccess or apprestart. PhysicalQ-Link rotation, worst-case hardwareCPU and quantitative latency/FPS remain unmeasured.


Version0.8.0 passes native/ARM32/ARM64 builds, SDK validation (zeroerrors/warnings), the UBSan regression suite and host simulation (**18PASS /1known state-normalization WARN /0FAIL**). Tests cover pending/applied settings,5,000rapid knob changes alongside audio,100Roll operations, longest-cycle phase, END FILL/BREAK, MIDI, WAV and processed XPM exports.

Actual MPC XL OS3.10.1.12 remote checks cover MAIN-first loading, the16drum GROOVE overview, instrument selection, four control groups, exclusive END FILL/BREAK pages and native MIDI export. The installed candidate matched691files and preserved194personal Content files; no SD access or app restart was required. A native User preset was saved and restored. Unchanged host parameter reads now bypass full dirty-flag scans. A native-computer benchmark of245,600reads decreased from377.357ms to0.433ms; this is not a device frame-rate measurement. Owner-reported progress-line stutter with normal audio has this avoidable overhead removed; quantitative hardware FPS acceptance remains open. Physical Q-Link rotation, held-pad Note Repeat, whole-project recall and worst-case hardware CPU remain uncertified. Other MPC models were not tested. This release remains a **public preview**.

Source is MIT; Space Grotesk typography is SIL OFL1.1; the shared SDK is separately MIT. User libraries retain their own licenses. No personal samples, kit manifests or device credentials are bundled.

## 0.6.4: distortion types

MAIN **A SOUND** offers **SOFT / HARD / FOLD** for the selected pad, with amount on **A4 PAD DIST**. **C MASTER FX** offers an independent type for the whole mix, with amount on **C2 DISTORT**. The three type buttons are touch controls; existing Q-Link assignments stay unchanged.

SOFT preserves the former rounded saturation. HARD drives into clipping for aggressive distortion; FOLD folds the driven waveform for a metallic, fractured character. Amount0bypasses distortion in every type. Mode/amount changes are smoothed. Pad Dice and rhythm Dice preserve FX.

Named kit v6 saves all16pad types; older kits default toSOFT. Master type saves in the full host/project state, alongside master amounts. XPM prints the pad type and excludes masterFX; WAV prints both. Full-velocity/pitch and PCM24 limitations above still apply. Actual remote MPC XL checks, exact installation hashes and remaining physical/CPU/project-recall limits are recorded under the source project's design/device-0.6.4.

### Individual rhythm Dice in 0.9.0

Each drum’s GROOVE die changes its onset pattern while keeping the sample, Rule, Division, Density, Roll Amount and Length settings. It compares onset timings and tries up to sixteen seeds. Snare keeps the 2/4 backbeat and varies a quiet ghost note; auxiliary drums receive seeded gaps or bounded in-cell variation. Other drums stay unchanged. OFF remains OFF, locks block Dice, and a fully masked or otherwise fixed lane reports that no alternative was found. These commands are separate from MAIN sample Dice.

## Export an editable MPC project

Use **EXPORT → MPC PROJECT - KIT + PATTERN**, enter a name, optionally choose
**OUTPUT FOLDER**, then **SAVE MPC PROJECT**. A new folder contains the XPJ
and its matching _[ProjectData] directory. In the MPC Browser, open the XPJ
once to load a native Drum track with its assigned samples and current generated
notes, velocity, BPM and cycle length. Keep both items together when moving it.
The destination folder also contains the XPM and a native-pad-mapped MIDI file.

This is a separate editable MPC project. The original Crate Dice generator is
not required by that exported project. Pattern probabilities are frozen to the
exported cycle. Pad Decay/Normalize/Filter/Distortion are printed as for XPM;
Level/Pan/Tune/choke remain native. Master FX, Room sends and BREAK tail-cut
automation are not recreated. Use WAV PATTERN + FX for the complete processed
sound. Existing exports are never overwritten and failed exports leave no
partially published project directory.

The early legacy XML/SXQ prototype failed actual MPC3 import and was replaced
with the native MPC3 format. A procedural132BPM/3bar project has opened as a
native Drum track with notes inGRID. The final real-kit export also opened and
played on MPC XL: 100BPM, 4bars, 14samples and61notes, with all note timings,
pads and velocities matching the source MIDI. The original user project was
restored after QA. See the verification record for model-specific coverage.

## Choose a name and destination for MIDI or WAV

1. Press **EXPORT** on MAIN or GROOVE.
2. Choose **MIDI PATTERN** or **WAV PATTERN + FX**. This opens a save form; it does not write a file yet.
3. Enter **FILE NAME** with the on-screen keyboard. The extension is added automatically.
4. Press **OUTPUT FOLDER**, open a drive and folder, and press **USE THIS FOLDER**. **UP FOLDER** moves to the parent; **BACK** cancels the folder change.
5. Press **SAVE MIDI PATTERN** or **SAVE WAV + FX**. Successful saving returns to MAIN and shows the saved filename.

The chosen folder is shared by this instance's exports. If no folder has been chosen, exports use `VST2 Plugins/kim - VST - Crate Dice/Content/Exports/` on the drive containing the plugin. Folder selection is a session setting; choose it again after reloading. Existing files are never overwritten: a matching name receives a numeric suffix. Keep the resulting XPJ and its matching _[ProjectData] directory together when moving a native project.

MIDI contains editable notes, velocities, BPM and current cycle length. It does not contain samples or effects. Import it into a sequence with the matching kit. WAV PATTERN + FX renders stereo44.1kHz/24-bit audio including pad/master FX, BREAK muting and a bounded effect tail up to16seconds. It contains the sound, rather than editable drum events. The project form's **SAVE WAV PATTERN + FX** shortcut opens this same name/folder form.

New instances start with **FOLLOW HOST on** and Preview off, so generated playback follows MPC transport. Explicit Follow settings saved in existing projects/presets remain intact.

![Actual WAV filename and folder form](/images/crate-dice-wav-save-0.9.1.webp)

![Actual MIDI filename and folder form](/images/crate-dice-midi-save-0.9.1.webp)

### Final 0.9.1 device verification

Actual MPC XL OS3.10.1.12: native exported project opens and plays, with61notes and14sample dependencies matching the MIDI source. Filename/output-folder forms save WAV and MIDI into the chosen folder; canceling folder selection preserves the form and name. Final readback matches762installed files and252priorContent files. Owner preset restored. New instances start FollowHostON/PreviewOFF; saved explicitOff remains respected. NoSD access. Full UBSan/native/bothARM/SDK checks pass; metadata-only host18PASS/1known no-sampleWARN/0FAIL. This does not certify physicalQLink, worst-caseCPU, or every original-host-project recall.
