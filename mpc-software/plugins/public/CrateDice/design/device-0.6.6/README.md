# Crate Dice 0.6.6 verification

MPC XL / OS3.10.1.12. Official SDK NVMe update/export only; no SD access. All638 staged files SHA-256 matched;135 prior Content files retained. Actual screenshots are native1280×800 device captures.

Remote touch checks: direct1/2/3/4 buttons remain on PATTERN,3bars apply only on Roll, Preview leaves C selected, Density85→0 preserves old hat steps until lane Dice, then only that hat disappears. Restored Density100 and stopped Preview. MAIN shown at handoff. Physical Q-Link rotation was not performed; no worst-case hardware CPU/project-recall certification.

Native suite under UBSan passed. New tests cover5000 pending knob writes concurrent with audio, no generator calls while knobs move,100 explicit Rolls, applied/draft project recall, immediate step edits and transport-bank preservation. Three-bar tests cover3/6/12-bar cycles and MIDI end-of-track.32KiB audio-stack stress passes. Host18PASS/1known state-normalizationWARN/0FAIL; SDK0errors/0warnings.

ASan could not initialize on this Mac: the same sanitizer allocator CHECK occurs for an empty main(). This is not an ASan pass. The original MPC crash had no retrievable fault trace; repeated live regeneration is removed from audio processing rather than presented as a proven stack trace.
