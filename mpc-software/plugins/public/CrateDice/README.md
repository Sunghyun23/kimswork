# Crate Dice

Current local candidate: **0.5.8**. Public download remains **0.3.0**. Individual Dice buttons now change one pad's sample on MAIN or one lane's rhythm on PATTERN. See `validation.json` for tests and actual MPC XL touchscreen checks.

## Individual Dice

MAIN: the small die beside each lock changes only that pad's sample, using its role and enabled source folders. Level, Tune, Decay, Repeat and all rhythms stay unchanged. No alternative sample means the assignment stays unchanged. It does not automatically audition the new sample; use PLAY or a physical pad.

PATTERN: the die beside each lane lock regenerates that lane's complete1/2/4-bar phrase and clears its manual step overrides. Enabled (including OFF), Division, Density, Roll Amount and Length stay unchanged, as do every other lane and all sample assignments. In legacy4 PART mode only the primary lane for each supported role plays; individual Dice does not change the mode or enable unsupported lanes.

Sample locks and rhythm locks are separate. A locked target's die is gray and inactive; the engine also rejects its command. Unlock it before regenerating. Bottom **ROLL KIT** and **ROLL PATTERN** retain their existing whole-kit/whole-pattern behavior. Q-Link assignments are unchanged. The current build is installed on internal NVMe; personal Content is preserved and SD was not accessed.

A folder-based drum-kit sampler and randomizer for MPC standalone. Manufacturer **kim**, permanent UID **K5br**, version **0.3.0 public preview**. MIT source; no commercial samples or factory sample library are bundled.

## Current device candidate

Incoming C Major notes select the corresponding pad, editor page and controls without creating a note. Touch a MAIN pad or a PATTERN lane title to select it directly. The MPC host idle subscription delivers MIDI-originated changes without requiring another screen touch. The owner confirmed physical selection works at0.5.5 but reported slow feedback;0.5.7 uses cached patterns, skips same-pad rebuilds and updates only selected controls on same-page changes. Native notification traffic falls from61 to11 values in the focused cached-host test; hardware end-to-end latency is not yet measured.

Loading remains silent: replaying identical host values must not assign/audition the first sample. Deliberate PLAY and sample selection still audition.0.5.7 was installed on internal NVMe and reloaded remotely through `<none>` → Crate Dice, avoiding another app restart. A50.26-second actual USB-audio recording of unload/load is entirely zero. Personal Content is preserved; SD is untouched. This is a local candidate, not a public release.

The reproduced32KiB render-stack failure is repaired with preallocated audio/worker scratch. The former49,936-byte nested pattern frame is784bytes. The original device Internal Error had no available crash trace, so the exact hardware cause is not claimed; it did not recur during the recorded remote checks.

## Interface and workflow

The current design is a clean midnight-navy space theme with restrained cyan controls, orbital header artwork and role colors. The former brown/serif design is historical. See [design direction](design/space-direction/direction.md). Generated concepts and the offline skin composition are not hardware screenshots.

1. **+ FOLDER** opens the storage browser. Open a drive, navigate to a sample folder, then choose **USE THIS FOLDER**. Use the header’s **UP FOLDER** to go to the parent directory. Discovery includes subfolders. Add up to32 roots; **LIBRARY** enables, disables, removes or rescans them. Original files are never modified.
2. **ROLL KIT** changes samples for unlocked pads using role and enabled-source restrictions. No available candidate leaves the old assignment in place. Percussion avoids duplicates when possible. Level, Tune and Decay remain unchanged. Large independent lock buttons protect sample assignments; manual selection remains available.
3. Touch a pad to select it. Use the right-hand sample arrows or **CHOOSE SAMPLE**, **SOURCE** and **ROLE**. **PLAY** auditions the selected pad. Sample/role/source lists open a left sidebar while preserving the main page underneath.
4. MAIN Q-Link A: **Sample → Level → Tune → Decay**. Q-Link B: **selected-pad Repeat Rate**. The first control moves the cursor in lists. Other list controls are inactive, protecting the underlying sound. Save/export forms use the first two controls for name position and character.
5. **SAVE KIT** saves a named `.cdkit`, optionally with its WAV dependencies. **LOAD KIT** recalls it while keeping an existing library and its source ON/OFF states. Saving an existing name requires a second confirmation press; **SAVE AS NEW** chooses an unused name. Portable-kit replacement preserves the previous directory under `Content/Kits/.History/`.
6. **EXPORT XPM** creates a new folder containing a native drum-program `.xpm` and its used PCM24 WAV files. Choose a destination folder or use `Content/Exports/`. Export never overwrites an existing folder. Decay is printed into the WAVs; Level, Tune and choke groups remain native program settings.

The plugin opens MAIN after custom-state restoration. Explicit kit files contain playback settings and source roots, not browser cursors or open dialogs. Older version1 `.cdkit` files remain readable; new files use version3 with source roots and per-pad Repeat settings. Portable kits use relative sample paths. Moving a reference-only kit does not move its source samples.

## Note Repeat

Select a pad, switch its **REPEAT** on, then hold that physical MIDI pad. Each of the16 pads independently stores On/Off and Rate. The settings row and Q-Link B edit the selected pad; other pads are unchanged. The first hit plays immediately; subsequent hits follow host BPM. Releasing the note stops future hits while the final one-shot tail may finish. The switch alone does not start playback. PLAY remains a one-shot audition.

Rate offers15 choices:1/4,1/8,1/16,1/32,1/64, each straight, T(triplet) or DOT(dotted). Default1/16. Initial strike velocity is retained. Swing, Accent and Humanize belong to the PATTERN tab, not pad Repeat. Q-Link B edits the selected pad's Repeat Rate; B is inactive in browsers/forms. Repeat settings are saved in host projects and named `.cdkit` files. XPM exports remain one-shot sound kits; repeat playback is not printed as MIDI. No generated MIDI output to MPC tracks is claimed.

Layout/bank changes, reset and CC120/123 clear held repeats. An enabled switch recalled from a project stays silent until a new note is received. Core repeat timing and audio are tested locally. Remote touchscreen settings and actual audition audio are verified on MPC XL; physical repeat and Q-Link rotation remain pending.

## Pattern tab

The current **16 PAD** workflow has four touch lanes at a time, paged across all16 drums. Each lane has an independent1/2/4-bar length. Short lanes repeat exactly through the longest active lane. Touch a lane name or play an incoming MIDI pad to select it; selection alone never adds a note. Empty-cell touch adds a note; an existing note is first selected for editing and a second touch on that selected note erases it. Orange outline means edit position; cyan height means velocity. Physical pads remain instrument triggers, not step-entry buttons.

Q-Link groups are **A STEP**: Velocity/Nudge/Chance/Ratchet; **B GROOVE**: selected Rule/Swing/Accent/Humanize; **C LANE**: Division/Density/Roll Amount/Length; **D MORE**: Preview BPM/Mode/Enabled/Select Pad. Kick/Snare hide the three auxiliary controls in C; edit their Rule in B. Fifteen straight/T/DOT grids are available. There is no automatic density correction when BPM changes.

**ROLL PATTERN** regenerates unlocked rhythms and chooses active instruments from loaded non-loop samples. The first available Kick and Snare are basic ON anchors. One available Closed Hat/Hat/Ride supplies timekeeping, with0–2 additional weighted accents; Perc/Tom/Clap/Snap/Open Hat are more likely than FX/Texture/Crash/extra Snare. No-lock default combinations contain3–5 instruments when a timekeeper is available. Locked ON/OFF states remain authoritative, so a deliberately locked larger combination may exceed that count. Missing samples and Rule Off are excluded. The footer reports the active count.

Short generated rolls/repeats remain available through each lane's Roll Amount; this is separate from the MAIN Note Repeat switch for held physical pads. New-project defaults keep hats at1/8,85%density,20%roll; percussion density45%; FX/Texture/Sub/Crash start at1/4 and25%density. Existing project values, manual Division/Density/Roll/Length and sound assignments are preserved by Dice. **ROLL KIT** changes samples only.

Pattern locks preserve seed, manual steps, enabled state and captured private timing windows across random instrument changes. Direct edits and shared Swing/Humanize remain editable. Dice clears/regenerates all unlocked16-pad manual lanes, including inactive ones; locked edits survive. Generated auxiliary attacks never share a private sixteenth cell. Compatible grid cells are allocated first to avoid a chosen lane becoming silent purely because of a coarse division. Natural tails may overlap; choke groups still apply. Explicit manual edits may overlap and are never silently deleted to enforce the generator rule.

**PREVIEW** uses Preview BPM; **FOLLOW HOST** takes priority and follows valid musical transport/BPM. STOP stops future host-follow hits. The adapted count-in guard has automated coverage; Crate Dice physical record/count-in acceptance is separate. COPY/PASTE/CLEAR operate on the selected lane's local bar. **EXPORT MIDI** writes a uniquely named type0/960PPQ file for the current1/2/4-bar cycle, including velocities, groove offsets, per-step edits and one baked Chance cycle. It uses the current pad note mapping. This is file export; the SDK cannot send generated MIDI into MPC sequencer tracks.

The legacy4 PART mode retains first-matching Kick/Snare/Hat/Perc behavior and saved settings; the current instrument-randomization workflow is16 PAD. Named sound kits do not replace pattern parameters; full host projects retain all2,164 IDs, including the first2,148 unchanged IDs plus16 appended lock-window masks.

MAIN pad outlines flash on incoming MIDI, repeats, generated hits and auditions. This is screen feedback, not physical-pad LED control. Further instructions are in the [manual](../../../docs/plugins/crate-dice/manual.md).

## Pad layout and classification

Physical bottom row: Kick / Snare / Closed Hat / Open Hat. Next: Clap / Snap / Hat2 / Snare2. Next: Perc1–4. Top: FX / Texture / Sub / Crash. Source classification uses filenames and nearest parent folders inside the chosen root. Short aliases such as `bd`, `sd` and `hh` match tokens. Generic hats remain Hat unless explicitly identified as open or closed. Loops are excluded; unclassified files can be selected manually through **ALL WAVS** and assigned a role.

The default MIDI layout is C Major with16 notes starting at MIDI24 (A1 / C0): `24,26,28,29,31,33,35,36,38,40,41,43,45,47,48,50`. LIBRARY also offers Chromatic36–51. These are note mappings, not hardware pad-identity messages; the host's Pad Perform settings determine the received notes. Actual owner A1/A2 input was24/26 and selected pads1/2; broader model/layout acceptance remains separate.

Role colors are internal screen colors: kick/sub coral, snare/clap amber, hats cyan, percussion lavender and effects blue. No physical-pad LED synchronization is claimed; the pinned SDK exposes no documented LED-color interface.

## Limits and safety

- WAV only: up to16MiB/file,16seconds, mono/stereo,8–192kHz;128MiB decoded kit budget. Unsupported files produce an unavailable-pad status.
- Up to50,000 indexed WAVs, depth24; folder browser up to4096 displayed entries. Symlinks are not followed. Overlapping roots are deduplicated.
- One-shot velocity-sensitive playback, per-block Tune/Level/Decay, edge fades, default hat choke group, sample-offset MIDI and CC120/123 voice clearing. Note-off does not stop a one-shot.
- A worker performs scans, decoding and writes. Immutable banks are published to the audio thread; the audio callback performs no allocation, file access or locking.
- The host's top PRESET list currently contains only Startup Kit. Named kits use the plugin's LOAD/SAVE actions. Existing XPM import into Crate Dice is not implemented.
- MPC OS3.10.1+ with External Plugin Support is required. Actual MPC UI and XPM checks are recorded separately in `validation.json`; compilation is not device certification.

## Build and local tools

From the repository root:

```sh
python3 mpc-software/plugins/public/CrateDice/tools/test.py
python3 mpc-software/plugins/public/CrateDice/tools/build.py --target all
python3 mpc-software/plugins/public/CrateDice/tests/skin_test.py
```

The wrapper checks the shared SDK pin and stages clean source on the internal temporary filesystem, excluding exFAT AppleDouble metadata. It never edits the SDK. Output: `build/kim - VST - Crate Dice/` plus `build/native/crate-dice.dylib`.

Development CLI, from this project:

```sh
clang++ -std=c++17 -O2 -I ../../../third_party/mpc-plugin-builder-sdk/framework tools/kit_cli.cpp -o build/kit_cli
build/kit_cli scan /path/to/samples
build/kit_cli new /path/to/MyKit.cdkit /path/to/samples
build/kit_cli roll /path/to/MyKit.cdkit /path/to/samples
build/kit_cli collect /path/to/MyKit.cdkit /path/to/NewPortableFolder
build/kit_cli export /path/to/MyKit.cdkit /path/to/NewXpmFolder
```

`new`, `collect` and `export` reject existing destinations. CLI `roll` explicitly updates the named kit. Optional local `Content/Kit.cdkit` and `Content/Sources.txt`, test fixtures and generated media are ignored by Git. Never include private paths, commercial libraries or device credentials in public source.

## Device updates

The pinned deployment utility replaces the plugin directory. Before an update, export the installed Crate Dice folder with the official SDK tool and retain user-created `Content/Kits`, `Content/Exports` and local configuration in the installation staging folder. Do not copy those files into public source or public packages. Other plugins and device firmware are outside this project's update scope.

## License

Project code: MIT, see LICENSE. The build-time Space Grotesk font is separately SIL OFL1.1 licensed, see design/typography/OFL.txt; raster typography ships in the skin and native dynamic labels use Nexa/Roboto. The shared official SDK is separately MIT licensed. User-selected libraries retain their own licenses; exporting a kit does not grant redistribution rights to its samples.

## 0.3.0 hardware QA

Remote touchscreen checks on MPC XL OS3.10.1.12 found and fixed inherited knob handles and unused source-list controls. Folder indexing, sample selection, independent locks, source controls, all seven knob gestures, repeat settings, portable save/load and XPM creation were exercised. The actual audition recording contains nonzero kick/snare/hat audio. Native XPM testing exposed missing WAV resolution when files were nested; exports now place WAVs beside the XPM. See validation.json for the final readback and exact native-load scope. Physical inputs, native project recall and worst-case CPU remain unverified.

## 16 PAD pattern mode

Choose **16 PAD** at the top of PATTERN. The4×4 layout follows physical pad order (1–4 at the bottom). Select a pad to see its16-step detail on the right. Its card shows an8-block rhythmic overview, an enabled light and an independent48px pattern lock. These locks are separate from MAIN's sample locks. Cards flash on actual sounding events.

Q-Link A becomes **Pad Rule / Enabled / Pattern Lock / Select Pad**. B remains **selected-pad Division / Swing / Accent / Humanize**; C1 is Preview BPM. Mode changes preserve each mode's settings. Enable a pad using the ENABLED button (or A2); a pad with no loaded sample stays silent. For a controlled starting groove, pads1/2/3/9 are enabled by default; the other12 are available individually.

Each pad uses its current MAIN Role: kick/sub use syncopated kick motifs; snare/clap/snap keep backbeats with softer supporting layers; hats follow division/accents; open hats sit on offbeats; toms lead into the bar end; crash accents the downbeat; ride supports the pulse; FX/texture stay sparse. Role changes belong on MAIN. Loop samples remain excluded.

ROLL PATTERN increments only enabled, unlocked pads' seeds in16 PAD mode, preserving locked rhythms, samples and sample locks. Shared groove adjustments still affect all rhythms, including locked ones: the lock protects against Dice only. A generated phrase repeats consistently. EXPORT MIDI includes all enabled, available pads, their current note mapping, timing and velocities, with paired note-offs.4 PART and16 PAD use separate generation seeds; switching mode does not silently regenerate either mode.

Pattern settings are saved in the MPC project. Named `.cdkit` sound kits keep their earlier sound/repeat purpose and do not replace pattern settings.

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
