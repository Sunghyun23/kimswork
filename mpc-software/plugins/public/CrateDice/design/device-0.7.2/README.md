# Crate Dice0.7.2 — longest phrase cycle

Owner replaces LCM with maximum active phrase length. Current3barClosedHat+4barBREAK now shows4bars and END FILL at the final beat of bar4, not bar12. No parameter IDs change (2453).

Native/ARM32/ARM64, SDKzero and host18PASS/1knownWARN pass. Full UBSan regression and targeted local-phase/maximum/manual/MIDI/recall tests pass. Actual MPC XL3.10.1.12 NVMe761files SHAexact/191Content retained; SDuntouched. Current user state backed up in nativeCycleqa.xpl and restored via unload/reload without app restart.

Actual native MIDI EOT16beats, old pre-fill prefix and kick events retained. Actual stereoPCM24WAV is nonzero,11.796seconds including tail. Payloads remain private/ignored. longest-cycle.png is actual1280x800screen. Existing3/4length choices preserved; pending FillBusy choice left pending. Public release/site remain0.7.1.
