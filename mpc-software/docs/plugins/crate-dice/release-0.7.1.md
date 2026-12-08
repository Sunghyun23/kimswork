# Crate Dice 0.7.1 — END FILL

Public preview for MPC standalone OS **3.10.1+**, with **Enable Enhancements** and **External Plugin Support** enabled. Bring your own WAV samples; no sample library or personal example kit is bundled.

## New

- **PATTERN → END FILL**: OFF / last ½ beat / 1 beat / 2 beats, Sparse / Medium / Busy, Snare / Hats + Perc / Mixed. Default OFF.
- A dedicated die applies only the fill choices and seed. Global Roll Pattern includes enabled unlocked fills; an independent lock protects applied choices. Settings remain pending until Dice.
- Replace eligible attacks at the end of the complete common cycle instead of stacking notes. Kick and rhythm-locked drums stay; missing targets do nothing. BREAK takes priority.
- The same applied fill feeds the step display, playback, MIDI and full-FX WAV. XPM/sound kits are unchanged. Existing 2,444 parameter IDs are retained; nine append. Old projects default to OFF.
- The dedicated touch page hides drum Q-Link guides and clipboard controls. Existing drum Q-Link maps and the two bottom tabs are retained.

## Install / upgrade

Extract the standard ZIP and merge `kim - VST - Crate Dice` into a drive's `VST2 Plugins` folder, preserving **Content**, kits, exports and sample dependencies. Never delete the previous folder first. Reload the plugin or restart MPC after saving your work. Catalog ARMv7/aarch64 packages provide portable installers with `user_data: ["Content"]`.

## Verification

Native / ARM32 / ARM64 builds; SDK zero errors/warnings; host18PASS /1known extra-kit-state-normalizationWARN /0FAIL. Full UBSan regression suite includes22,460,502 END FILL checks, concurrent knob/Roll stress, old-state loading and live/WAV agreement within6.71e-8.

Actual MPC XL / OS3.10.1.12: touch navigation, pending choices, independent Dice, lock/unlock, native plugin-preset recall and MIDI/WAV exports checked. Four actual MIDI exports retain all kicks and everything before the final2beats; locked output is identical. StereoPCM24WAV is nonzero. Final NVMe761files matched,135original Content files preserved; no SD access or app restart.

Physical Q-Link rotation, native full-project recall, worst-case hardware CPU and other MPC models remain uncertified. The three private chat demos are computer renders using the native0.7.1pattern/FX engine; their sample kits are not in the public package.

[Manual](https://kimswork.app/plugins/crate-dice/manual/) · [Product](https://kimswork.app/plugins/crate-dice/)
