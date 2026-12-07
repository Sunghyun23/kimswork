## What and why

Add **Crate Dice 0.6.5** by kim, a 16-pad WAV-folder sampler and touch pattern sequencer. Original MIT source lives in `mpc-software/plugins/public/CrateDice` at tag `crate-dice/v0.6.5` in the public author-owned monorepo. No samples are bundled. The screenshot is pinned to release source commit `82d882bd70ebb4ab77678a39664377ea4f652a0e`; it is an actual MPC XL capture of the retained0.6.4 MAIN layout. Personal QA sample names visible in it do not describe bundled content.

Both catalog archives are converted from the clean public SDK ZIP with current upstream tools at `a85e7654f9cca1c4e05089d8dba082e2bcc506c5`. They retain the SDK runtime layout and their matching ARM binary. All 478 retained runtime files per archive match the SDK package byte-for-byte (plugin.json is rewritten per architecture). Project/SDK MIT and font OFL notices are included inside the plugin folder at `Content/Licenses/CrateDice-MIT.txt`, `Content/Licenses/SDK-MIT.txt` and `Content/Licenses/OFL-SpaceGrotesk.txt`. The first is byte-identical to the project LICENSE. The precheck filename heuristic does not recognize this nested `*-MIT.txt` name; the text does travel in both binaries' install folders.

`kim` is the author's chosen public manufacturer/brand; `Sunghyun23` is the same author's GitHub account, as with the other existing kimswork catalog entries.

**User data:** `--user-data Content` preserves the entire personal Content tree, including Kits, Exports and Sources.txt. No installed-owner-folder or private sample content entered these archives. The standard SDK ZIP remains unchanged.

The explicit `crate-dice-*-mpc-armv7.zip` pattern selects only Crate Dice catalog packages, ignoring the SDK ZIP, demo and other monorepo products.0.6.5 is intentionally a GitHub prerelease/public preview; no Verified or stable claim is requested.

### Demo

- [104 BPM HARD study: listen](https://kimswork.app/plugins/crate-dice/#listen)
- [hard-104.m4a: direct download](https://github.com/Sunghyun23/kimswork/releases/download/crate-dice/v0.6.5/hard-104.m4a)

This is the author's original drum phrase/mix using a personal sample collection. It is an **earlier computer-rendered HARD-shaper audition**, not an MPC recording or an exact0.6.5 preset demonstration. The standalone mix is separate from the install packages; no source samples/stems are distributed. The registry has no general audio field, so it is linked through the homepage/README rather than an unsupported field.

### SHA-256

- `crate-dice-0.6.5-mpc-aarch64.zip`: `1776cb8069fc05108f47ddfb1cd6ecba402f42fe8a51b77dbaea5ee6a92cec4b`
- `crate-dice-0.6.5-mpc-armv7.zip`: `805b9ad5b4ed492786105ca0148335941ad6180662dc812f70bd5191903f2481`
- `hard-104.m4a`: `a4599d3821c4a2d6f64613419a01ea3f9ee476242ed776a6427cb5a2f306cee8`

## Checks

- [x] Native/ARM32/ARM64 builds and SDK validation pass.
- [x] Full native regression suite, including 1,564 loop-library/manual-browser checks. Host 18 PASS / 1 known state-normalization WARN / 0 FAIL.
- [x] Actual MPC XL OS 3.10.1.12 remote touch checks: library selection, loops excluded from Dice/MATCH ROLE but manually selectable via ALL WAVS, locks, kit save/recall, independent pad/master effects and XPM/WAV export (versioned scope in repository validation records).0.6.5 NVMe 611 files SHA-matched,135 Content files preserved.
- [x] `catalog_check.py --catalog --require-portable` on both archives: `OK: crate-dice 0.6.5 (0 warnings)`.
- [x] Registry check:452 entries, 12 collections, 58 listings, 0 problems.
- [x] Topic branch, exactly one new registry file, no trust fields or unrelated changes.
- [x] Actual pinned screenshot, original space-themed skin; no manufacturer logos.

Physical Q-Link rotation/held Repeat, native full-project recall, new XPM native performance, worst-case hardware CPU and latency are not certified. The upstream installer/bench scripts were **not** run on the device; owner installation used the official SDK route on NVMe only. Requires MPC OS 3.10.1+; no 2.x/3.9 device compatibility claim.

No upstream docs changes needed: this PR adds one listing. Author homepage/manual document setup, export limits, user-content preservation and verification.
