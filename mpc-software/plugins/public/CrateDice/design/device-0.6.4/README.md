# Crate Dice 0.6.4 — release verification

SOFT / HARD / FOLD are independent for each drum and the master. MAIN A4 remains Pad Dist amount; C2 remains master Distortion amount. Type buttons appear above the knobs in A SOUND and C MASTER FX, with no Q-Link remap. SOFT preserves the previous transfer. HARD uses up to +36 dB drive into clipping; FOLD folds the driven waveform. Changes crossfade through the existing approximately 8 ms smoothing. Four interpolated substeps soften the new nonlinear paths; this is not a fully filtered oversampler.

Native, ARM32 and ARM64 builds, full native regressions and SDK validation pass. Host simulator reports18 PASS /1 known WARN /0 FAIL. See validation.json and the saved reports for exact scope.

Actual MPC XL OS3.10.1.12 remote touch QA verified per-pad/master separation, old-kit default, new-kit recall, audition and pattern preview, XPM export and all three master WAV exports. Same-pattern master WAVs contain194040stereo frames at44100Hz PCM24, each nonzero and different. Actual HARD kick and FOLD snare XPM PCM match the shared-DSP reference within2.08616e-7 and4.33996e-7 respectively; all12other samples are byte-identical to the earlier dry export.

Internal NVMe readback matches all480clean runtime files and592staged files, preserving116existing Content files.19QA exports/kit files were added. Personal samples, kit manifests, original paths and export audio stay ignored under build/, not in this evidence folder. SD was not accessed.

The PNGs are direct1280×800MPC screenshots saved through Remote Screen Viewer, not concept renders. Relaunching the viewer, reconnecting and using the native green fullscreen control restored remote input after stale window errors. The exact underlying window-system cause was not isolated.

Physical encoders, physical held pads, native project recall, native re-import of the new XPM, worst-case hardware CPU and latency are not certified by this QA. The owner authorized public0.6.4 preview publication and website updates; final publication evidence is recorded in release-0.6.4.json.
