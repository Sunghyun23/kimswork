# Crate Dice

A folder-based drum kit sampler and randomizer for MPC standalone. Manufacturer **kim**, permanent UID **K5br**, version **0.1.0 development**. Source is MIT; no owner sample libraries are included.

## Current milestone

This is an initial implementation, **not the completed approved interface and not a public release**. It contains a working C++ catalog/kit core, local development CLI, stereo one-shot instrument, asynchronous sample loading/randomization, per-pad level/tune/decay/lock parameters, minimum playback-state recall and an SDK-generated diagnostic UI. The approved visual target and agreed behavior are under `design/proposal/`.

Implemented core behavior:

- Multiple enabled source folders, recursive WAV discovery, overlapping-root deduplication, symlink avoidance, bounded scan count/depth and explicit unavailable/invalid-file errors.
- Role matching from filename and nearest parent folders within the selected root. Short aliases such as `bd`/`sd` match tokens, not substrings. Generic hats remain Hat unless a specific filename/folder identifies Open/Closed. Loops are excluded from random candidates; unknown files remain unclassified.
- Sixteen MPC-ordered roles: Kick/Snare/Closed Hat/Open Hat; Clap/Snap/Hat/Snare; four Perc; FX/Texture/Sub/Crash.
- Sample-only Roll within role and optional per-pad root. Locks preserve samples and manual sound settings. Percussion avoids duplicate samples where enough candidates exist. Missing pools preserve the previous assignment.
- Versioned `.cdkit` files, explicit overwrite protection, staged save and portable sample collection with cleanup on failure. Browser state is not added to kit files.
- A bounded stereo WAV sampler: MIDI notes36–51 map to pads1–16, velocity scaling, sample-offset note timing, short edge fades, configurable choke groups, tune and exponential decay. Existing bank changes stop voices; they do not retain pointers into reclaimed sample memory. Note-off does not end a one-shot; CC120/123 clears voices.
- A worker scans/decodes/publishes immutable banks. The audio callback performs no file access, locks or allocation. Individual inputs are limited to16MiB/16seconds/stereo and selected decoded clips to128MiB per bank. A malformed/unsupported sample is skipped.

## Not implemented yet

- Approved1280x628 content-area MAIN,48px lock hit targets, waveform thumbnails and the detail panel.
- On-device folder picker, source manager, sample browser/audition and source/role editing.
- On-device named LOAD/SAVE KIT dialogs and host-visible kit preset browsing.
- XPM import/export. **No XPM is produced by this milestone and native MPC compatibility is not claimed.** This needs a real native-program fixture and a device load/save roundtrip.
- Physical MPC pads/Q-Links, project recall, storage access and worst-case CPU verification.

`ui.json` currently generates16 **diagnostic** PAD pages, not the accepted final layout. Do not install or market this build as the finished product. No inert Library/Save/Export buttons pretend these features work.

## Local development

From the repository root:

```sh
python3 mpc-software/plugins/public/CrateDice/tools/test.py
python3 mpc-software/plugins/public/CrateDice/tools/build.py --target all
```

The build wrapper verifies the pinned SDK commit and stages source on the internal temporary filesystem, excluding AppleDouble `._*` files created by exFAT. It does not edit the SDK. Output is `build/kim - VST - Crate Dice/` and `build/native/crate-dice.dylib`. The native/ARM source is the same.

Local CLI (run from the project folder):

```sh
mkdir -p build
clang++ -std=c++17 -O2 tools/kit_cli.cpp -o build/kit_cli
build/kit_cli scan /path/to/library /path/to/another
build/kit_cli new /path/to/MyKit.cdkit /path/to/library
build/kit_cli roll /path/to/MyKit.cdkit /path/to/library
build/kit_cli collect /path/to/MyKit.cdkit /path/to/NewPortableFolder
```

`new` never overwrites. `roll` explicitly replaces that kit after generating a new configuration. `collect` creates a new folder containing `Kit.cdkit` and only used WAV files. All originals stay in place. Use your own destination folder; no local user paths are baked into the source.

The development instrument reads an optional `Content/Kit.cdkit` at startup and one source folder path per line in optional `Content/Sources.txt`. A local `CRATE_DICE_KIT` environment variable is provided solely for native automated tests. No library produces silence; procedural test fixtures are generated under ignored `build/` rather than bundled as factory sounds. The included Reload control refreshes configured sources; Roll Kit and Unlock All accept alternating button edges. Folder browsing will replace this development configuration route.

## Validation and compatibility

See `validation.json` for exact current evidence. Native tests use original generated tone WAVs. Actual owner library scanning was read-only and recorded counts only; no commercial WAVs or private path manifests are committed. The default empty configuration may yield a host-simulator silence warning; the recorded19/0/0 run uses the generated fixture.

MPC deployment will require OS3.10.1+ and Preferences → Enhancements (Beta) → Enable Enhancements / External Plugin Support. No installation/restart/publication has been performed. ARM compilation is not evidence of actual storage-browser or touch behavior. Public website listing/downloads remain pending a usable approved UI and real screenshots.

## License

Project code: MIT, see LICENSE. Official MPC Plugin Builder SDK is separately MIT licensed and pinned by the monorepo. User-selected sample libraries retain their own licenses and are never bundled or published with this source.
