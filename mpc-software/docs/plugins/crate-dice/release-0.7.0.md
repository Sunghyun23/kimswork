# Crate Dice 0.7.0 — Global BREAK row

Public preview for MPC standalone OS **3.10.1+**. Enable **Enhancements** and **External Plugin Support**. No sample library is bundled.

## New

- **PATTERN → BREAK** adds one global mute row outside all sixteen drum lanes. Lit sixteenth-note cells silence drums; adjacent cells create longer gaps.
- Independent 1/2/3/4-bar phrase, Enabled switch, Dice and lock. Gap Size, Max Gaps and Placement prepare a generation; its die changes BREAK only. Global Roll Pattern includes enabled, unlocked BREAK.
- Touch steps and contextual COPY / PASTE / CLEAR BAR edit immediately. Drum Q-Link mappings stay unchanged; BREAK is a dedicated touch page.
- Clock continues with two-millisecond fades and existing Room/master tails. MIDI omits muted attacks; WAV includes the same gate and tails. XPM sound-kit export is unchanged.
- Older project state safely clears new BREAK fields; permanent UID and existing parameter IDs are retained.

## Install / upgrade

Standard ZIP: extract and merge `kim - VST - Crate Dice` into a drive's `VST2 Plugins` folder, preserving existing **Content**, kits, exports and sample dependencies. Never delete the previous folder before merging. Reload the plugin or restart MPC. Catalog ARMv7/aarch64 ZIPs provide portable installers and `user_data: ["Content"]` to preserve personal files across upgrades.

## Verification

Native/ARM32/ARM64 builds; SDK zero errors/warnings; host18PASS/1known state-normalizationWARN/0FAIL. Full UBSan suite, 2,335,895BREAK assertions, concurrent knob/Roll stress, legacy recall and WAV agreement within6.71e-8.

Actual MPC XL / OS3.10.1.12 touch, native plugin-preset recall and USB-audio checks passed. Two lit cells produced0.298seconds of silence per2.4-second bar at100BPM; bypass restores drums, lock disables its die, and BREAK Dice keeps drums. NVMe685files matched with135Content files preserved; no SD access. Physical Q-Link rotation, worst-case hardware CPU and native whole-project recall are not certified. Other models were not device-tested.

[Manual](https://kimswork.app/plugins/crate-dice/manual/) · [Actual BREAK capture and evidence](https://github.com/Sunghyun23/kimswork/tree/fb338413f26a7493348ed85e7eecb9d43859246b/mpc-software/plugins/public/CrateDice/design/device-0.7.0)
