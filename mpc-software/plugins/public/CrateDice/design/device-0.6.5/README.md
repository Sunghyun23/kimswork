# Crate Dice0.6.5 loop-library QA

File/folder loop and BPM tags exclude WAVs from Dice/MATCH ROLE/sample stepping, while ALL WAVS retains explicit manual selection. Duration is not inspected. Catalog exclusion survives manual pad-role changes; saved assignments remain intact. Untagged loops are not acoustically detected.

Native/bothARM/SDK/full regression and1564new loop policy/browser checks pass. Host18PASS/1knownWARN/0FAIL. On actual MPC XL OS3.10.1.12, MATCH ROLE shows9kick pages and ALL WAVS shows33pages starting with loops. Manual loop selection works, locked loop survives global Dice, unlock/individual Dice selects a one-shot and does not add the loop to MATCH ROLE. Prior QA kit/library and HARD/FOLD settings were restored after testing. Direct1280x800capture included.

All private content stays in ignored build staging/readback. SD not accessed. Native tests cover ten-second crash retention, tempo notation, nested root folders, false positives, rescan and manual-role preservation. Physical controls/CPU/latency/project-recall certification is not implied. Exact NVMe hashes and release evidence are recorded separately after verification.
