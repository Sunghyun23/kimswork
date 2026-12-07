# Crate Dice

Current local candidate: **0.6.1**. Public download remains **0.5.8**. This candidate adds non-destructive per-pad normalization, pad Pan/Filter/Room Send, master effects and mixed WAV export. See validation.json for actual acceptance status.

**0.5.8 public preview** · manufacturer **kim** · permanent UID **K5br**

A folder-based 16-pad drum sampler, kit randomizer and touch pattern sequencer for MPC standalone. Bring your own WAV folders; no sample library is bundled.

- Recursively index up to 32 source roots. Restrict pads by drum role and source.
- Roll the whole kit or one sample; independent sample locks keep favorite assignments.
- Generate restrained drum patterns, then edit all 16 lanes across four pages.
- Independent 1/2/4-bar lane lengths, straight/dotted/triplet grids, density and short-roll amount.
- Touch/Q-Link velocity, nudge, chance and ratchets; copy/paste/clear a lane bar.
- Individual rhythm Dice replaces one lane’s manual edits while preserving its settings and other lanes. Rhythm locks are separate from sound locks.
- Per-pad Note Repeat; MIDI-driven selection and hit feedback.
- Save reference/portable sound kits. Export XPM with WAV dependencies and separate standard MIDI performances.

## Install

Requires MPC standalone OS **3.10.1+**, **Enable Enhancements** and **External Plugin Support** under Preferences → Enhancements (Beta). Copy `kim - VST - Crate Dice` into a drive’s `VST2 Plugins` folder. Restart the MPC app or unload/reload the plugin, then select kim → Crate Dice on a Plugin track.

**Upgrades:** back up the installed folder and merge new program files while preserving personal `Content/Kits`, `Content/Exports`, configuration and samples. Never replace a populated Content folder with an empty one.

## Start

1. + FOLDER → choose a folder → USE THIS FOLDER. UP FOLDER moves to its parent.
2. ROLL KIT → select a pad → PLAY/CHOOSE/sample arrows. Lock favorites or use each pad’s small die.
3. PATTERN → ROLL PATTERN → PREVIEW or FOLLOW HOST. Touch a lane title to select it, or play its MIDI pad.
4. Tap a step to add/select; tap a selected note again to erase. Choose a lane’s 1/2/4-bar length.
5. SAVE KIT preserves sounds. Save an MPC project/host preset for patterns. EXPORT XPM and EXPORT MIDI produce separate files.

Individual sound Dice changes only that sample without auto-audition. Individual rhythm Dice regenerates that lane’s full phrase, clearing its manual overrides but retaining Enabled (including OFF), Division, Density, Roll Amount and Length. Locked Dice are gray and inactive. Bottom global Dice retain their whole-kit/whole-pattern roles. No alternative sample retains the old assignment.

## Q-Link Screen banks

| Page / bank | 1 | 2 | 3 | 4 |
|---|---|---|---|---|
| MAIN A | Sample / browser item | Level | Tune | Decay |
| MAIN B PLAY / FX | Repeat Rate | Pan | Filter | Room Send |
| MAIN C MASTER FX | Compress | Distortion | Dust | Room |
| MAIN D OUTPUT | Clipper | Output | — | — |
| PATTERN A STEP | Velocity | Nudge | Chance | Ratchet |
| PATTERN B GROOVE | Rule | Swing | Accent | Humanize |
| PATTERN C LANE, auxiliary | Division | Density | Roll Amount | Length |
| PATTERN D MORE | BPM | Mode | Enabled | Select Pad |

Kick/Snare use Rule and Length; their auxiliary-only controls are hidden. Browser overlays hide underlying guides. 0.6.0 preserves all 2,212 existing IDs/order and appends75 parameters, bringing the total to2,287. Existing kit formats1–3 remain readable; kit v4 stores per-pad FX. Display names of the former unused MAIN B proxy slots now reflect Pan, Filter and Room Send; their IDs are unchanged.

C Major input defaults to MIDI `24,26,28,29,31,33,35,36,38,40,41,43,45,47,48,50`; optional Chromatic uses 36–51. These are incoming-note maps, not hardware bank detection. No pad-command mode is required.

## Documentation

- [Online manual](https://kimswork.app/plugins/crate-dice/manual/)
- [Repository manual](../../../docs/plugins/crate-dice/manual.md)
- `validation.json`: current test/device evidence and limits
- `design/device-0.5.8/`: actual MPC XL screenshots; personal test samples shown are not included
- Historical version evidence remains in `validation-*.json` and earlier commits.

## Build and test

From the repository root:

```sh
python3 mpc-software/plugins/public/CrateDice/tools/test.py
python3 mpc-software/plugins/public/CrateDice/tools/build.py --target all
python3 mpc-software/plugins/public/CrateDice/tests/skin_test.py
python3 mpc-software/third_party/mpc-plugin-builder-sdk/tools/validate.py mpc-software/plugins/public/CrateDice
```

Use the project build wrapper so font artwork, native-size assets and clean Content are generated consistently. Follow the pinned SDK’s host-simulator checks. Package only `build/kim - VST - Crate Dice`, never device-readback or install staging containing personal files.

0.5.8: native/ARM32/ARM64 and SDK validation pass; host simulation 18 PASS / 1 WARN / 0 FAIL (known extra-kit state re-save normalization; parameters restore). Core/sampler/workspace, repeat, pattern/MIDI, editor, low-stack, startup-silence and idle-only UI regressions pass. Actual MPC XL OS 3.10.1.12 remote touch tests confirm individual Dice, locks, all four pattern pages and unrelated-state preservation. Installed 504-file SHA-256 readback matches; personal Content preserved. The owner confirmed physical-pad selection.

Physical Q-Link rotation, held-pad Repeat, native MPC project recall, exported-XPM physical performance and worst-case hardware CPU are not certified. Other MPC models are untested. No hardware latency or original Internal Error cause is inferred from native tests. This release is a public preview.

## License

Project code: MIT (`LICENSE`). Build-time Space Grotesk: SIL OFL 1.1 (`design/typography/OFL.txt`); the pinned official SDK is separately MIT. User-selected samples retain their own licenses. No commercial WAV, personal kit, QA trace or credential belongs in a public package. Exporting a kit grants no redistribution rights to source samples.

## 0.6.0 candidate: normalization, effects and audio export

The 16-pad grid stays in place. Buttons A SOUND / B PLAY-FX / C MASTER-FX / D OUTPUT below it select the four controls displayed on the right; Q-Link uses those same groups. NORMALIZE toggles only the selected pad. It measures the original sample peak off the audio thread and applies non-destructive playback gain toward−3dBFS, capped at32x to avoid amplifying near-silence. Original WAVs remain unchanged.

Pan uses stereo balance; Filter is a one-knob low-pass (0=bypass, higher=darker). Room Send feeds the shared room, which is controlled by master Room. Master Compress is an envelope-driven one-knob compressor, Distortion is compensated soft saturation, Dust adds sample-rate/bit-depth texture, Room is a stereo damped multi-delay reverberator and Clipper rounds master peaks. Output sets the final level. Zero effect amounts bypass those effects. Controls are smoothed. These are original lightweight algorithms, not models of commercial effect products.

EXPORT opens XPM / MIDI / WAV choices on either tab. WAV renders one full active pattern cycle at the current BPM plus a bounded sample/reverb tail (up to16seconds), with all current pad/master settings, as stereo44.1kHz PCM24. Chance is baked for one cycle; repeated exported cycles will repeat that baked performance. Unique names preserve older exports. The live and offline paths share the sampler/effects implementation; live playback is not restarted or redirected for export.

XPM remains a sound-kit export. Normalize is baked into its WAVs and pan is stored as a native setting. Pad Filter/Room Send and master FX are not embedded in XPM; choose WAV to print the complete sound. Named kits v4 save pad FX/normalization; master FX remain host-project/preset parameters. Dice changes neither the new pad settings nor master effects.

Public0.5.8 downloads/site are unchanged until a separate release request. Candidate source, build, native tests and device-install evidence are recorded separately from remote/physical acceptance.

## 0.6.1 candidate: stable logical steps

Generated notes retain their original step address before swing/humanization. An early snare stays in its beat-2/beat-4 cell rather than appearing in the previous one; erasing that cell removes the intended note. Manual nudges/ratchets retain their logical address and signed nudge when wrapping a cycle. Ratchets share chance decisions. Generation timing/velocity is unchanged (256-case before/after fingerprint); only mapping edits to their intended cell changes.

The playhead uses one audio-thread cursor snapshot for both bar and step, representing the last rendered sample. The worker shows it only on the matching viewed bar. This fixes one-sample premature bar advancement and separate gate/cursor updates, but does not claim compensation for device display/network/audio latency. Native3738alignment and6cursor cases pass; actual MPC XL remote touch now confirms early Snare steps5/13, negative10ms at logical step5 and erasing only that step.

### Actual 0.6.1 remote acceptance

Switching Remote Screen to fullscreen restored input. A separate QA Plugin001 was added without replacing Drum001. MAIN banks, pad Normalize, master Distortion/Room/Clipper, PATTERN navigation, logical Snare steps under Humanize100, Preview/stop and export menus were operated. A device-only issue where MAIN covered PATTERN was corrected by replacing the nested MAIN root with explicitly indexed modal instances.

Actual WAV export: stereo44.1kHzPCM24,6.4seconds (one100BPM bar plus4second tail), peak0.2241 and nonzero tail. Distortion33%,Room33% and KickNormalize were enabled. Actual XPM export resolved all14copied WAV dependencies. This verifies generated package files, not another native-MPC import/performance test.533installed/original files still match SHA-256;69personalContent files preserved; SD untouched. Actual screenshots are in design/device-0.6.1. Physical input/latency/CPU limits remain separate.
