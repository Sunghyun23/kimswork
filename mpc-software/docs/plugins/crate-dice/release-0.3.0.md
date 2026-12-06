# Crate Dice 0.3.0 — public preview

Build playable 16-pad drum kits from your own WAV folders on MPC standalone. Add multiple sources, lock individual samples, roll the rest, refine each pad and export a portable native MPC drum program.

- Recursive folder indexing and filename/path-based drum classification.
- Large independent locks, sample arrows and left sample/role/source browsers.
- Q-Link A: Sample, Level, Tune, Decay. Q-Link B: Repeat Rate, Swing, Accent, Humanize.
- Note Repeat with 15 straight, dotted and triplet divisions following host tempo.
- Named reference or portable `.cdkit` saving, loading and non-overwriting XPM + WAV export.
- Clean navy/cyan interface with actual MPC screenshots and a detailed English manual.

Real MPC QA found and repaired child knobs that moved without updating their parameter, unused list controls and exported sample paths that native MPC did not resolve. Exported WAVs now sit beside the XPM; the native MPC browser resolved all 14 assigned samples in the acceptance kit.

## Compatibility and installation

Requires MPC standalone OS 3.10.1 or later with Enable Enhancements and External Plugin Support. Unzip the package and copy `kim - VST - Crate Dice` to a drive's `VST2 Plugins` directory, restart the MPC application, and choose **kim → Crate Dice** on a Plugin track. Both ARM32 and ARM64 binaries are included.

Before upgrading, back up and preserve your existing `Content/Kits`, `Content/Exports` and personal configuration. Merge new program files rather than deleting your saved kits. The download has no sample library: the personal sounds shown in screenshots are not bundled.

## Verification

Actual MPC XL OS 3.10.1.12 remote checks cover folder indexing, assignment/role/source selection, locks and Roll Kit, all seven touchscreen knobs, Repeat settings, portable save/load after restart and native XPM sample resolution. An actual device audition recording contains kick/snare/hat audio. All 338 installed runtime files match the clean build by SHA-256.

Native, ARM32 and ARM64 builds and SDK validation pass (zero errors/warnings). Host simulation: 19 PASS / 0 WARN / 0 FAIL. UBSan: 27 core, 775 sampler, 15 workspace and 112 Repeat checks, plus 316,293 sample assertions over nine Repeat audio cases. Website build and 538 local references pass; browser width checks cover PC, mobile and fold sizes.

Physical Q-Link rotation, physical held-pad Repeat, native MPC project recall, physical performance of the exported program and worst-case device CPU remain unverified. This release is a public preview. The MPC header PRESET has Startup Kit only; named kits use the plugin's Load/Save. Repeat produces audio, not generated MIDI output. XPM import into Crate Dice is not supported.

[Product and actual device screenshots](https://kimswork.app/plugins/crate-dice/) · [User manual](https://kimswork.app/plugins/crate-dice/manual/)

MIT project code; SDK MIT and Space Grotesk SIL OFL notices are included. Source sample licenses remain with their owners. The ZIP checksum is attached in SHA256SUMS.txt.
