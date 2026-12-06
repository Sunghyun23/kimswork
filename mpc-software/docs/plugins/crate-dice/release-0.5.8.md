# Crate Dice 0.5.8

Folder-based drum kits plus a touch pattern sequencer for MPC standalone. This is a public preview; bring your own WAV files.

## New since 0.3.0

- Individual sample Dice beside each MAIN pad lock; roll one sound without changing its rhythm or other pads.
- Individual PATTERN Dice regenerates one lane’s complete1/2/4-bar phrase. It clears that lane’s manual edits but preserves Enabled, Division, Density, Roll Amount and Length. Locked Dice are disabled.
- Four pages of four editable lanes across all16pads, with independent1/2/4-bar lengths and separate rhythm locks.
- Touch/Q-Link step velocity, nudge, chance and ratchets; bar copy/paste/clear; standard MIDI export.
- Global Roll Pattern retains kick/snare anchors, a timekeeper and sparse accents. Auxiliary division/density/roll amount remain manually controlled; captured windows preserve locked lanes.
- MIDI-driven pad/lane selection and hit feedback. Host-idle notifications repair stale selection displays; repeated/same-page hits avoid full refreshes.
- Silent loading: duplicate host initialization no longer assigns or auditions a first kick.
- Preallocated pattern scratch fixes a reproduced limited-stack render failure. The original hardware Internal Error had no available crash trace, so its exact cause is not claimed.
- Portable-kit loading preserves your registered randomization library. C Major maps A1 from MIDI24. UP FOLDER returns to the parent directory.

## Installation and upgrade

MPC standalone OS3.10.1+ and Preferences → Enhancements (Beta) → Enable Enhancements + External Plugin Support are required. Extract the ZIP and copy `kim - VST - Crate Dice` into a drive’s `VST2 Plugins` folder. Unload/reload the plugin or restart MPC, then choose kim → Crate Dice.

Back up before upgrading. Merge program files and preserve your existing Content/Kits, Content/Exports, source configuration and personal dependencies. Do not delete the populated folder. UID K5br and all prior parameter IDs are retained. Both ARM32/ARM64 binaries are included.

No sample library, personal kit, export or QA trace is bundled. Actual screenshots show personal test samples, which are not included. Sample exports retain their original licensing restrictions.

## Verification

- Native/ARM32/ARM64 builds; SDK validator:0errors/0warnings.
- Host simulator:18PASS/1WARN/0FAIL. The known warning is extra-kit re-save normalization; all2212parameters restore.
- Core/sampler/workspace, repeat/audio, generated-pattern, MIDI, manual step, low-stack, silent-startup and idle-only UI regressions pass.
- Actual MPC XL OS3.10.1.12 remote touch checks: isolated sound/rhythm Dice, independent locks, disabled Dice, all four lane pages and unrelated-state preservation.
- Installed NVMe readback:504files exactly match SHA-256;69personal Content files preserved. SD untouched.
- Owner confirmed physical-pad selection. Earlier actual kit/XPM workflow and native exported sample resolution checked.

Physical Q-Link rotation, held-pad Repeat, native MPC project recall, worst-case hardware CPU and physical exported-XPM performance remain uncertified. Other models are untested. No hardware latency measurement is claimed.

## Links

- [Product and actual screens](https://kimswork.app/plugins/crate-dice/)
- [Detailed manual](https://kimswork.app/plugins/crate-dice/manual/)
- [Source](https://github.com/Sunghyun23/kimswork/tree/crate-dice/v0.5.8/mpc-software/plugins/public/CrateDice)

ZIP SHA-256: `fa7bd044463d149ce2aa6a05e0fd9526ffa8c64374b266805bb07829a7296279`
