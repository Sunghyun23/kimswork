# Crate Dice

**0.9.1 public preview** · manufacturer **kim** · permanent UID **K5br**

A folder-based 16-pad drum sampler, kit randomizer and automatic rhythm generator for MPC standalone. Bring your own WAV folders; no sample library is bundled.

- Index up to 32 source folders recursively; constrain each drum by role and source.
- Roll the kit or one sound. Independent sample and rhythm locks protect favorites.
- Select all 16 drums in one GROOVE overview, with individual 1/2/3/4-bar phrases.
- Straight/dotted/triplet divisions, manual density, short rolls, swing, accent and humanize.
- Per-pad Normalize, Pan, Filter, Room Send and Distortion; separate master effects.
- Save reference/portable sound kits. Export a native MPC project, processed XPM sounds, MIDI rhythms or a full-FX WAV.

## New in 0.6.5

Loop-tagged WAVs stay out of Roll Kit, individual Dice, MATCH ROLE and sample stepping. Detection uses folder/file tokens (`loop`, `loops`, `drumloop`, `toploop` and plurals), existing `break`/`breaks` tags and explicit BPM notation such as `120bpm`, `BPM120` or `120 BPM` (30–400). Duration is not used, so long crashes/textures remain eligible. Untagged loops cannot be identified by this name-based rule.

**CHOOSE → ALL WAVS** still allows manual loop selection. Existing assignments/locks and sound settings stay intact. Selecting a loop or changing its pad role does not make it eligible for future Dice.

## Distortion types (0.6.4)

Independent **SOFT / HARD / FOLD** types for every drum and the master. Use MAIN **A SOUND** for the selected drum and **C MASTER FX** for the mix; amounts remain A4/C2. Touch the type buttons above the knobs. SOFT retains the previous sound; HARD clips aggressively; FOLD folds the waveform. New v6 kits save pad types and older kits default to SOFT. Master type belongs to host/project state. XPM prints the pad type; WAV includes pad and master types.

## Listen

[104 BPM HARD distortion study](https://kimswork.app/plugins/crate-dice/#listen) · [Download hard-104.m4a](https://github.com/Sunghyun23/kimswork/releases/download/crate-dice/v0.6.5/hard-104.m4a). This earlier computer-rendered sound-design audition predates the current production shaper; it is not hardware audio or an exact0.6.5preset demonstration. Personal samples are not bundled.

## Install and upgrade

Requires MPC OS **3.10.1 or later** and Preferences → Enhancements (Beta) → **Enable Enhancements** and **External Plugin Support**. Extract the ZIP and copy `kim - VST - Crate Dice` into a drive’s `VST2 Plugins` folder. Keep the folder name unchanged. Restart the MPC app, or unload and reload an existing instance, and choose **kim → Crate Dice** on a Plugin track.

Back up your existing folder before upgrading. Merge program files while preserving **Content/Kits, Content/Exports, library configuration and all personal sample dependencies**. Never replace the folder by deleting its saved Content. Both ARM32 and ARM64 binaries are included. Other MPC models have not been tested directly.

## Start

1. Use **+ FOLDER → USE THIS FOLDER** to index your own WAV folder.
2. Press **ROLL KIT** to fill unlocked pads. Select a pad and use **PLAY**, arrows or **CHOOSE**.
3. Lock favorite sounds; individual Dice changes one pad only.
4. Open **GROOVE**, select a drum, adjust its generator settings to hear live edits. Use **ROLL PATTERN** for a new unlocked groove or an individual die for just that drum.
5. Save a named sound kit, an MPC project for the complete pattern, or export XPM/MIDI/WAV.

## MAIN Q-Link banks

| Bank | 1 | 2 | 3 | 4 |
|---|---|---|---|---|
| A SOUND | Level | Tune | Decay | Pad Dist |
| B PLAY / FX | Repeat Rate | Pan | Filter | Room Send |
| C MASTER FX | Compress | Distortion | Dust | Room |
| D OUTPUT | Clipper | Output | — | — |

A4 affects the selected drum; C2 affects the complete mix. Normalize targets −3 dBFS source peak with a 32x near-silence cap, without modifying original files. Dice preserves these settings. Each drum has its own held-pad Repeat switch/rate. Groove Swing/Accent/Humanize live on GROOVE.

Default C Major MIDI notes are `24,26,28,29,31,33,35,36,38,40,41,43,45,47,48,50`; optional Chromatic uses 36–51. The plugin receives MIDI notes, not physical pad identifiers. Incoming notes select and flash their pad. Normal hits are one-shots; held Repeat stops scheduling new hits on release.

GROOVE banks: **A RHYTHM** Rule / Division / Density / Length; **B FEEL** Swing / Accent / Humanize / Roll Amount; **C PLAY** Preview BPM / Select Pad / Enabled / Mode; **D BREAK** Phrase / Gap Steps / Max Gaps / Placement. Division, Density and Roll Amount apply to auxiliary sounds, not Kick/Snare. The rule proxy targets the selected drum (or its role group in legacy4PART mode). Settings apply live. Sample Dice and rhythm Dice are separate.

## Export and recall

- **XPM:** Decay, Normalize, Filter and pad Distortion are printed into PCM24 dependencies beside the program. Level/Pan/Tune/choke remain native settings. Printed distortion captures current drive at full velocity; later native velocity/tuning act after baked FX. PCM24 is limited to full scale. Room Send, reverb, master FX and pattern events are excluded.
- **MIDI:** standard type-0/960 PPQ, one active cycle with current notes, timing and velocity. Import into a sequence; generated MIDI is not sent live to MPC tracks.
- **WAV:** one full active pattern cycle with all pad/master FX and Output, stereo 44.1 kHz PCM24, plus a bounded tail up to 16 seconds. Chance decisions are baked for that cycle.
- Named kits save sound assignments, per-pad controls/FX and source roots. Master FX and complete patterns belong to MPC project/host preset state. Kits v1–5 remain readable; v6 adds per-pad distortion types.

Exports use unique names and preserve earlier files. XPM import into Crate Dice is not supported. Exporting samples grants no new redistribution rights.

## Verification and limits

Native/ARM32/ARM64 builds and SDK validation pass. Host simulator: **18 PASS / 1 WARN / 0 FAIL**, with a known extra-kit-state normalization warning; all 2,453 parameters restore. Full regression suite includes 98,496 printed-XPM-FX and 313,016 FX assertions.

Actual MPC XL OS 3.10.1.12 checks cover independent pad/master type selection, old-kit loading, new-kit save/recall, audition, pattern preview and XPM/WAV exports. HARD kick and FOLD snare printed PCM matched shared DSP within4.34e−7, with12other drums byte-identical. Three same-pattern master WAVs were nonzero and different. All480clean runtime files and592staged installation files matched readback;116existing Content files were preserved. No SD access. See [0.6.4 verification](design/device-0.6.4/README.md).

Physical Q-Link rotation, physical held-pad Repeat, native project recall, physical exported-XPM performance and worst-case device CPU remain uncertified. This is a **public preview**. See the [online manual](https://kimswork.app/plugins/crate-dice/manual/) and versioned validation records for scope.

## License

Project code: MIT (`LICENSE`). Build-time Space Grotesk: SIL OFL 1.1 (`design/typography/OFL.txt`); the pinned official SDK is separately MIT. User samples retain their own licenses. Personal libraries, kits, exports, QA traces and credentials are not bundled.

### New in 0.6.6

Pattern-generation knobs now prepare settings. Press **ROLL PATTERN** to apply them, or use an individual lane die for that lane. Playback and exported MIDI/WAV keep the applied pattern until then. Manual step editing still takes effect immediately. Row-local **1 / 2 / 3 / 4** length buttons replace the native menu. Mixed three- and four-bar lanes meet every twelve bars; View Bar arrows expose later bars. Applied patterns and pending settings are both preserved in MPC project state. Pattern construction now runs only on the worker, outside audio processing. Hardware acceptance is recorded separately in design/device-0.6.6.

### New in 0.7.0: global BREAK lane

**PATTERN → BREAK** selects one global mute row outside the sixteen drum lanes. Light a step to silence all drums during that sixteenth-note cell; tap again to remove it. Adjacent steps create a longer gap. The clock keeps running and existing room tails survive.

The row has its own1/2/3/4-bar phrase, Enabled switch, Dice and lock. Its Dice regenerates only BREAK, preserving all drum seeds and samples. Global Roll Pattern also rerolls an enabled unlocked BREAK row; locking keeps its steps and applied phrase length. An empty or disabled row leaves the original cycle unchanged. Different phrase lengths meet at a common cycle up to twelve bars.

Choose Phrase Length, Gap Size, Max Gaps and Placement using touch buttons, then the row Dice applies/generates them. Randomization protects first beats and uses at most one gap per bar. Manual cells and contextual COPY/PASTE/CLEAR BAR edit BREAK immediately. Existing drum Q-Links remain unchanged on drum pages; their editing controls are inactive while the dedicated touch BREAK row is selected.

MIDI export omits the muted attacks; WAV includes the same pad fades and room/master tails. Sound-kit/XPM export remains unchanged. No separate BREAK tab or performance-hold button is included. The five rejected automatic-settings/hold controls are retained inactive; Active/Seed are reused for compatibility; new IDs append. Actual hardware evidence belongs in design/device-0.7.0; see the version-specific release and verification records.

### New in 0.7.1: END FILL

PATTERN → END FILL opens a touch page. Choose OFF / last ½ beat / 1 beat / 2 beats, Sparse / Medium / Busy and Snare / Hats + Perc / Mixed. Choices stay pending until ROLL PATTERN or the dedicated die. Its die applies only fill choices and seed, preserving drum and BREAK seeds; when OFF, pressing that die starts with last 1 beat. The lock protects applied fill choices and seed during both Dice operations. Default is OFF.

The fill replaces eligible target attacks in the end of the complete common cycle, rather than stacking extra notes. Only loaded, enabled, unlocked drum lanes participate; Kick and locked lanes remain intact. No eligible targets means no fill or deletion. The fill does not change lane lengths or extend the cycle. BREAK filters the final notes and has priority; existing room tails still behave as documented. MIDI and WAV use this same completed pattern. XPM/sound-kit export is unchanged. Direct drum edits in the fill window remain underneath the generated fill until it is disabled. Draft and applied choices persist separately in host state; older projects default to OFF.

0.7.1 is installed and verified on MPC XL NVMe. See design/device-0.7.1 for actual touch, MIDI/WAV and file checks. The two bottom tabs and prior2444parameter IDs remain;9controls append (2453total). The sixth PATTERN selector opens END FILL; return using any drum page or BREAK. Drum Q-Link guides/edits and bar copy/paste/clear are hidden/guarded on the fill page.

### Local 0.7.2: longest phrase sets the cycle

This supersedes the older LCM cycle policy above. The active cycle is the longest enabled, loaded drum phrase or enabled nonempty BREAK phrase: 3 + 4 bars means **4 bars**, never12. Each shorter lane repeats its local phrase; its last repetition is cut at the maximum cycle boundary, where all lanes restart. END FILL occupies the selected last½/1/2beat of that cycle without extending it. Empty/disabled BREAK and disabled/missing drums do not extend playback. MIDI, WAV, step display and audio share the same length. Existing1/2/3/4 choices and2453parameter IDs remain unchanged; older out-of-range VIEW BAR values clamp to the new last bar.

A longer BREAK phrase is included before generating drums so a2bar lane keeps its correct second-bar phase at bar4. Generation choices still wait for Dice; state recall recalculates the cycle using the revised longest-phrase policy. Public release/site remain0.7.1 until separately published.

### New in 0.8.0: generator-focused GROOVE

This supersedes the historical step-editor instructions above. The PATTERN tab becomes **GROOVE**. All16 drums are directly selectable in MPC pad order, each with a rhythm lock and individual die. Direct step cells, View Bar, note velocity/nudge/chance/ratchet editing and bar clipboard buttons are removed from the UI and Q-Link map. Physical drum input still selects the corresponding sound; no pad step-entry mode is added.

**GROOVE / END FILL / BREAK** select the three views. BREAK is configured with phrase length, gap size, maximum gaps and placement, plus Enabled, lock and its own Dice. END FILL keeps its existing choices and acts at the end of the longest active phrase. PREVIEW, FOLLOW HOST, EXPORT and ROLL PATTERN remain on the bottom row. Existing manual-note and BREAK-mask project data are retained for recall; the editor-only parameters remain in their original positions for compatibility, but are no longer exposed. The first2453 IDs remain unchanged; three navigation/proxy parameters append (2456total). Existing notes do not regenerate just because the new UI is opened.

See validation.json and design/device-0.8.0 for automated and actual MPC verification limits.

0.8.0 also avoids scanning all2,456dirty flags on every unchanged host parameter read. The native245,600-read benchmark improved from377.357ms to0.433ms; cached UI selection still delivers through host idle with12notifications. This is not a measured device-FPS improvement. Final NVMe691files match hashes and194personalContent files remain intact; latest owner state was saved/restored asLagqa.xpl.

### New in 0.8.1 navigation correction

Incoming MIDI selects and plays a drum without closing BREAK or END FILL. Repeated host-sequence notes at a loop boundary no longer force the GROOVE overview. Only explicit navigation changes these editing views; loading a new instance/preset still starts at MAIN.

### New in0.9.0: live rhythm edits

Generator settings now apply without Dice within a coalesced50msworker update window. Changing a selected drum keeps other seeds and their timing ownership; the longest-cycle boundary can still extend or truncate repeated phrases when Length changes. Shared Swing/Accent/Humanize intentionally affect the full groove. Locks protect randomization, while deliberate manual edits still work.

BREAK settings rebuild its gaps with the same seed, without enabling a disabled BREAK. END FILL settings update with the same seed. ROLL PATTERN explicitly rerolls the whole unlocked groove, while individual Dice rerolls its lane/function only. No model construction or I/O occurs on the audio thread. Exports flush queued live edits. Saving/recall preserves the resulting audio; older pending-only projects synchronize controls to their saved applied snapshot.

All0.8.0 pending-only instructions above are historical and superseded for this candidate. Device installation, validation and remaining limits are recorded in validation.json. The user authorized publication on2026-12-08.

0.9.0 also repairs weak individual pattern-Dice variation. It compares actual onset timing with the previous phrase and tries up to16seeds. Individual Snare Dice keeps2/4and adds a quiet ghost; auxiliary Dice introduces a seeded gap or bounded in-cell variation even on fully occupied grids. Samples and generator knobs stay unchanged; all other lanes stay intact. OFF remains OFF and locks block Dice. Old patterns default to no new contour;16saved flags append after2456existingIDs(total2472). Publication authorized on2026-12-08.

### New in 0.9.1: named exports and native MPC projects

EXPORT → MPC PROJECT - KIT + PATTERN → enter a name → SAVE MPC PROJECT.
Writes a native MPC 3 XPJ and its matching _[ProjectData] folder, with an editable
Drum track, all assigned WAV dependencies, current generated notes/velocity,
BPM and complete cycle length. The same export also contains XPM and MIDI.
Open the XPJ in the MPC Browser; keep its data folder beside it. No Crate Dice
instance is required by the exported project. This is a separate new project,
not an insertion into the currently open user project.

Pad Decay/Normalize/Filter/Distortion are printed as for existing XPM export;
Level/Pan/Tune/choke remain native. Master FX, room sends, Repeat performance
and BREAK tail-cut automation are not recreated as native effects. Use WAV
PATTERN + FX to preserve the complete processed sound. A generated probability
outcome is fixed for the exported cycle. Random generator controls themselves
remain part of the plugin preset/project, not the native drum sequence.

New names never overwrite existing exports. Missing dependencies/empty patterns
fail without publishing partial folders. The first2472 parameter IDs remain
stable; three nonautomatable export/form parameters append (2475total).

### 0.9.1 startup and long one-shots

New instances enable **FOLLOW HOST**, with Preview off. Existing project/preset values are preserved. The MPC project name form also offers **SAVE WAV PATTERN + FX**, alongside the editable-project save action. This renders the current cycle through all pad/master FX and bounded tails to a unique stereo PCM24 WAV in the chosen output folder. A WAV is audio, not editable native drum events. Long one-shots no longer fail solely because they exceed16seconds; 16MiB source and128MiB decoded-kit budgets remain enforced before sample-buffer allocation.

WAV and MIDI open a file-name keyboard before writing. Use **OUTPUT FOLDER** → navigate → **USE THIS FOLDER**, then the format-specific **SAVE** button. Folder selection is shared for the current session only; the default is Content/Exports. Cancel returns to the same form without losing the name. Existing files receive unique suffixes.

Final0.9.1 verification: native/bothARM/SDK and full UBSan suite pass. Metadata-only host18PASS/1known no-sampleWARN/0FAIL; generic worker-enabled random snapshot limits remain recorded in validation.json. Actual MPC XL OS3.10.1.12 native project open/play, exact61note/sample checks, named WAV/MIDI writes to Content/QA and folder-cancel behavior pass. All762 staged files and252priorContent files match final764file readback. Owner Exportqa.xpl restored. No SD access. See design/device-0.9.1.
