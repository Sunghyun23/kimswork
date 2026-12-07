# Crate Dice 0.6.3 — public preview

Shape individual drums, finish the mix and export the sound you built.

- MAIN A: **Level / Tune / Decay / Pad Dist**. Independent distortion for all 16 pads.
- Per-pad non-destructive Normalize, Pan, low-pass Filter and Room Send.
- Master Compress, Distortion, Dust, Room reverb, Clipper and Output.
- Export menu on MAIN/PATTERN: processed XPM kit, MIDI rhythm or full-FX pattern WAV.
- XPM prints Decay/Normalize/Filter/pad Distortion; native Level/Pan/Tune/choke remain editable. Room Send and master FX require WAV export. Printed FX capture full-velocity timbre; later native tuning/velocity act afterward.
- WAV prints one full active 1/2/4-bar cycle plus a bounded tail as stereo 44.1 kHz PCM24.
- Humanized notes retain logical step addresses for display/erasure, and the cursor uses an audio-derived bar/step snapshot.
- Fixed PATTERN export dialogs being covered by MAIN. Individual sound/rhythm Dice and independent locks remain.

Requires MPC OS3.10.1+ with Enable Enhancements and External Plugin Support. Both ARM32/ARM64 binaries are included. Permanent UID/parameter order preserved; kits v1–4 remain readable. Back up and preserve the installed Content folder, personal kits, exports and library configuration when upgrading.

Native suite, both ARM builds and SDK validation passed. Host simulator:18 PASS/1 known extra-state normalization WARN/0 FAIL. Actual MPC XL OS3.10.1.12 touch checks cover pad/master FX, processed XPM, full-FX WAV, step alignment and modal export flows. Actual dry/wet XPM dependency comparisons passed; 13 unchanged drums were byte-identical and the processed kick matched reference within2.38419e−7.

Physical Q-Link rotation, held Repeat, native project recall, native re-import/performance of the new XPM and worst-case device CPU are not certified. Other models are untested. This remains a public preview. No sample library, private kit, QA log or device credential is bundled.

[Manual](https://kimswork.app/plugins/crate-dice/manual/) · [Source](https://github.com/Sunghyun23/kimswork/tree/crate-dice/v0.6.3/mpc-software/plugins/public/CrateDice)
