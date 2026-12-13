# ION DRUM 0.1.0 — actual MPC XL remote QA

Date:2026-12-13. Device:MPC XL / OS3.10.1.12. Storage:NVMe. Installation:official SDK remote tool;270runtime files subsequently exported and SHA256-matched against final local build (installed-files.json). External SSD/SD were not modified.

Actual screenshot files:main.png, fm.png, mod.png, envelope.png, fx.png, native-presets.png, preset-restored.png. The earlier dice-locked-earlier.png shows the55%Tone lock test before the final nonselected-lock notification/component-ID fixes; do not present it as a final post-fix capture. main.png is the final installed build before the pad audition.

Verified remotely: fresh MAIN, all five pages, touch pads/selectors, selected OP editing, PAD and KIT Dice, preserving mix/role and Tone55%lock, Undo, bulk unlock icon update, native preset list and local/native header synchronization. Native ionqa.xpl was saved, Dice changed FM settings, then native loading restored Fixed220Hz/Fine0/Level90/Attack0.2ms/Decay350ms/Release80ms/Phase0 and Feedback8%.

Actual Remote Screen PCM audio is stereo44.1kHz. Recorded16screen-pad auditions plus later spot checks; audio-check.json measures the recording. Raw168.27sQA MOV/WAV and a trimmed27.3slistening excerpt remain under build/. The recording contains UI/testing gaps, not a musical performance. It is not offline synthesis. The Remote Screen dropout counter was1 after app restart and stayed1 during these checks; this is not a zero-dropout hardware certification.

Physical pads and Q-Link rotation: owner input requested; no response yet. Their hardware operation and Q-Link focus highlighting are not certified. Native XPL recall is checked; full XPJ reopening and worst-case hardware CPU are not. Subjective listening/style approval is pending.

Fixes made from actual observation: off-audio host readback notifications; notify all16pad lock handles on bulk unlock; unique custom knob IDs across pages; explicit native header refresh after local preset changes. Desktop regression includes the cache-notification and UI-ID cases.
