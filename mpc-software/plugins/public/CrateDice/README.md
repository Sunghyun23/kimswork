# Crate Dice

**0.6.3 public preview** · manufacturer **kim** · permanent UID **K5br**

A folder-based 16-pad drum sampler, kit randomizer and touch pattern sequencer for MPC standalone. Bring your own WAV folders; no sample library is bundled.

- Index up to 32 source folders recursively; constrain each drum by role and source.
- Roll the kit or one sound. Independent sample and rhythm locks protect favorites.
- Edit all 16 rhythm lanes across four pages, with individual 1/2/4-bar phrases.
- Straight/dotted/triplet grids, manual density, short rolls, velocity, nudge, chance and ratchets.
- Per-pad Normalize, Pan, Filter, Room Send and Distortion; separate master effects.
- Save reference/portable sound kits. Export processed XPM sounds, MIDI rhythms or a full-FX WAV.

## Install and upgrade

Requires MPC OS **3.10.1 or later** and Preferences → Enhancements (Beta) → **Enable Enhancements** and **External Plugin Support**. Extract the ZIP and copy `kim - VST - Crate Dice` into a drive’s `VST2 Plugins` folder. Keep the folder name unchanged. Restart the MPC app, or unload and reload an existing instance, and choose **kim → Crate Dice** on a Plugin track.

Back up your existing folder before upgrading. Merge program files while preserving **Content/Kits, Content/Exports, library configuration and all personal sample dependencies**. Never replace the folder by deleting its saved Content. Both ARM32 and ARM64 binaries are included. Other MPC models have not been tested directly.

## Start

1. Use **+ FOLDER → USE THIS FOLDER** to index your own WAV folder.
2. Press **ROLL KIT** to fill unlocked pads. Select a pad and use **PLAY**, arrows or **CHOOSE**.
3. Lock favorite sounds; individual Dice changes one pad only.
4. Open **PATTERN**, use **ROLL PATTERN**, then edit its four visible lanes or select another pad page.
5. Save a named sound kit, an MPC project for the complete pattern, or export XPM/MIDI/WAV.

## MAIN Q-Link banks

| Bank | 1 | 2 | 3 | 4 |
|---|---|---|---|---|
| A SOUND | Level | Tune | Decay | Pad Dist |
| B PLAY / FX | Repeat Rate | Pan | Filter | Room Send |
| C MASTER FX | Compress | Distortion | Dust | Room |
| D OUTPUT | Clipper | Output | — | — |

A4 affects the selected drum; C2 affects the complete mix. Normalize targets −3 dBFS source peak with a 32x near-silence cap, without modifying original files. Dice preserves these settings. Each drum has its own held-pad Repeat switch/rate. Groove Swing/Accent/Humanize live on PATTERN.

Default C Major MIDI notes are `24,26,28,29,31,33,35,36,38,40,41,43,45,47,48,50`; optional Chromatic uses 36–51. The plugin receives MIDI notes, not physical pad identifiers. Incoming notes select and flash their pad. Normal hits are one-shots; held Repeat stops scheduling new hits on release.

PATTERN banks: A Velocity/Nudge/Chance/Ratchet; B Rule/Swing/Accent/Humanize; C auxiliary Division/Density/Roll Amount/Length; D BPM/Mode/Enabled/Select Pad. Sample Dice and rhythm Dice are separate. Humanized steps remain displayed and erased at their logical cell addresses.

## Export and recall

- **XPM:** Decay, Normalize, Filter and pad Distortion are printed into PCM24 dependencies beside the program. Level/Pan/Tune/choke remain native settings. Printed distortion captures current drive at full velocity; later native velocity/tuning act after baked FX. PCM24 is limited to full scale. Room Send, reverb, master FX and pattern events are excluded.
- **MIDI:** standard type-0/960 PPQ, one active cycle with current notes, timing and velocity. Import into a sequence; generated MIDI is not sent live to MPC tracks.
- **WAV:** one full active pattern cycle with all pad/master FX and Output, stereo 44.1 kHz PCM24, plus a bounded tail up to 16 seconds. Chance decisions are baked for that cycle.
- Named kits save sound assignments, per-pad controls/FX and source roots. Master FX and complete patterns belong to MPC project/host preset state. Kits v1–4 remain readable; v5 adds per-pad Distortion.

Exports use unique names and preserve earlier files. XPM import into Crate Dice is not supported. Exporting samples grants no new redistribution rights.

## Verification and limits

Native/ARM32/ARM64 builds and SDK validation pass. Host simulator: **18 PASS / 1 WARN / 0 FAIL**, with a known extra-kit-state normalization warning; all 2,304 parameters restore. Full regression suite includes 32,824 printed-XPM-FX and 313,016 FX assertions.

Actual MPC XL OS 3.10.1.12 checks cover touch controls, independent pad/master FX, processed XPM and full-FX WAV exports, logical step alignment and export dialogs. Two actual 14-sound XPM exports resolved every dependency; 13 unchanged drums were byte-identical and the processed kick matched the shared-DSP reference within 2.38419e−7. Original device files matched readback, and personal Content was preserved. No SD access.

Physical Q-Link rotation, physical held-pad Repeat, native project recall, physical exported-XPM performance and worst-case device CPU remain uncertified. This is a **public preview**. See the [online manual](https://kimswork.app/plugins/crate-dice/manual/) and versioned validation records for scope.

## License

Project code: MIT (`LICENSE`). Build-time Space Grotesk: SIL OFL 1.1 (`design/typography/OFL.txt`); the pinned official SDK is separately MIT. User samples retain their own licenses. Personal libraries, kits, exports, QA traces and credentials are not bundled.
