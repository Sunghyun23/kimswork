## Crate Dice 0.7.0: global BREAK lane

Updates the existing listing (initial PR #1435) with a summary of the new global BREAK mute lane and an actual MPC screenshot pinned to commit `fb338413f26a7493348ed85e7eecb9d43859246b`. No duplicate entry or trust/tested flags are added. `kim` is the repository owner Sunghyun23's explicitly chosen public manufacturer/author name, retained from the accepted listing; it is not a separate author. Summary: 234 ASCII characters.

[Release 0.7.0](https://github.com/Sunghyun23/kimswork/releases/tag/crate-dice/v0.7.0) · [Manual](https://kimswork.app/plugins/crate-dice/manual/) · [Evidence](https://github.com/Sunghyun23/kimswork/tree/fb338413f26a7493348ed85e7eecb9d43859246b/mpc-software/plugins/public/CrateDice/design/device-0.7.0)

PATTERN → BREAK is one global step-mute lane outside all sixteen drums, with its own 1/2/3/4-bar phrase, Dice and lock. Lit steps mute drums while the clock and existing room/master tails continue. MIDI and WAV exports use the same applied breaks. Existing MAIN/PATTERN drum Q-Link mappings are unchanged; BREAK uses touch controls.

## Packages / preservation

The existing plugin-specific `asset_pattern` resolves 0.7.0 without matching unrelated monorepo releases. Both portable catalog ZIPs have `user_data: ["Content"]`, preserving personal sources, kits, exports and sample dependencies on upgrade. Public archives contain only plugin binaries, original skin, documentation and licenses; no sample library, personal kits, audio demo payloads or firmware. No audio was added to the screenshot package. The existing separate hard-104.m4a demo remains an earlier offline study linked from the homepage; this is not a new hardware demo.

Source at tag `crate-dice/v0.7.0` / `b9ec1168405b6acbe09123523bfb862d3a32fe21`. MIT license is scoped in `mpc-software/plugins/public/CrateDice/LICENSE`; original Space Grotesk artwork uses SIL OFL notices. No other manufacturer's name/logo is present in this pinned plugin screenshot.

SHA-256:

| Asset | SHA-256 |
| --- | --- |
| crate-dice-0.7.0-mpc-armv7.zip | e8edf98f34d02ea51d10742fdcc9d28010d758a4bb64015537b7b30f6810724a |
| crate-dice-0.7.0-mpc-aarch64.zip | 9f09a4d0bb20352b1cdc1c0ea7588786b2b61b80d300b7af54120ef9cbf17290 |

Both anonymous release downloads match these hashes. Both pass `catalog_check.py --catalog --require-portable` with **0 warnings** using current upstream tools at `25ee6a3b`. `catalog_build.py --require-portable crate-dice`: **1 entry checked, 0 problems**. Registry: **467 entries, 12 collections, 58 listings, 0 problems**.

## Actual validation / limits

Native/ARM32/ARM64 builds, full UBSan suite, 2,335,895 BREAK assertions, concurrent knob/Roll stress, legacy-state recall and live/WAV agreement within 6.71e-8 pass. Host simulator: 18 PASS / 1 known kit-state-normalization WARN / 0 FAIL; SDK: zero errors/warnings.

Owner MPC XL / OS 3.10.1.12: actual touch editing, bypass, lock, independent BREAK Dice, mixed lengths and native old plugin-preset recall checked. Actual USB audio: two lit steps give 0.298 seconds of silence per 2.4-second bar at 100 BPM; bypass restores the original groove. NVMe installation/readback matched 685 staged files and retained 135 existing Content files; the 554 clean distributable runtime files match that audited installation. SD was not accessed.

Physical Q-Link rotation, held-pad Repeat, worst-case hardware CPU and native whole-project recall remain uncertified. Other models were not device-tested. Upstream install.sh / bench.sh were not run on a device. This remains a prerelease/public preview, not a Verified or stable request.

No upstream docs changes needed: only the existing catalog entry changes. Author homepage/manual document BREAK, export differences, preservation and verification limits.
