# ION DRUM

Original 16-pad, six-operator FM percussion by **kim**. The sound-design target is elastic kicks, hard plastic, rubbery percussion and glass/metal transients, using SOPHIE as an artistic reference. No reference recordings, sample libraries or proprietary DSP are included.

**0.3.4 public preview.** Earlier builds were checked on MPC XL / OS 3.10.1.12. This release adds revised impact sounds and ordered pattern timing, validated with the SDK and desktop tests.

## Play and edit

MAIN contains 16 pads. Touch a pad to select and audition it, then turn the corresponding screen Q-Links. Incoming MIDI plays independent one-shots without stealing the selected editor pad; MIDI events do not expose reliable physical-vs-sequence origin.

| Group | 1 | 2 | 3 | 4 |
| --- | --- | --- | --- | --- |
| A · Character | Pitch | Tone | Shape | Feedback |
| B · Envelope | Attack | Decay | Punch | Bend |
| C · Texture | Metal | Noise | Drive | Filter |
| D · Mix | Level | Pan | Send | Choke |

Tone sets phase-modulation depth. Shape changes operator frequency-ratio relationships. Metal adds inharmonic spacing. Punch adjusts the speed of the transient pitch bend; Bend is its upward semitone depth. Noise is synthesized. Send feeds a small fixed stereo echo ambience: **not an algorithmic room reverb**. A later FX design can replace/extend it after review.

FM selects OP1–6 and exposes ratio/fixed frequency, fine, level, attack, decay, release, waveform, velocity and initial phase, plus eight original acyclic algorithms. ENVELOPE gathers amplitude/pitch and selected-OP envelopes. MOD gathers velocity/phase/material controls; no LFO is implemented yet. FX gathers existing pad texture/mix and master level. All five sound pages share the same bottom actions.

The default MIDI map is ascending C Major: **24, 26, 28, 29, 31, 33, 35, 36, 38, 40, 41, 43, 45, 47, 48, 50**. A separate chromatic map **72–87** also addresses pads1–16. Note numbers are unambiguous; octave names and physical bank placement depend on MPC Pad Perform settings. Automatic bank detection and MIDI Learn are not implemented. Drums are one-shots, ignoring note-off. CC120/123 choke active voices.

Four factory starting kits are available in the native host program list or the local left/right header buttons: Deep Metal, Elastic, Glass Room and Init. Init retains role/mix assignments but uses a single sine operator and no noise. Kits are starting points, not a final curated library.

## Dice and locks

- ROLL PAD regenerates the selected pad; ROLL KIT regenerates unlocked pads. Both generate **sounds**, not patterns.
- Preserve roles, level/pan/send/choke, master and MIDI mapping. Musical role ranges bound pitch, modulation, decay and noise. No guarantee of stylistic likeness or equal perceived loudness is made.
- Pad locks freeze all sound generation for that pad. Individual locks freeze their stored parameter values; those values can still interact with other unlocked controls. Operator locks also prevent algorithm changes that could disconnect locked operators.
- D · Mix has no randomization locks because Dice does not change it.
- UNLOCK ALL clears all pad, macro, operator and algorithm locks. UNDO restores the most recent Dice transaction, retaining later deliberate edits to values changed since that transaction. Undo history is transient, not saved in projects.
- Construction runs on a worker. Commands are coalesced if entered faster than servicing. Parameter snapshots reach the bounded audio cache over at most16callbacks; existing one-shots retain their trigger-time patch, and new notes use the updated cache. This is not sample-instantaneous live patch morphing.

The synthesizer has 16 total simultaneous voices with deterministic voice stealing and per-pad choke groups. Ratio/fixed pitches are capped for safety. Waveforms include Sine, Soft, Tri and Saw; aggressive waveforms/modulation are not oversampled or fully band-limited in this prototype. Master smoothing, DC removal and bounded soft clipping protect the output; this does not replace musical gain staging.

## Build and verify

From this project:

```sh
python3 tools/build.py
python3 tools/test.py
```

The wrapper uses the repository's single pinned MIT SDK and keeps compiler caches under build/. Output: `build/kim - VST - ION DRUM/`, containing both ARM binaries, manifest, version.xml and custom skins. Host simulator reports and the offline layout previews are under build/. See validation.json for actual completed checks.

Tests cover selected-pad/operator editing, MIDI map, factory-pad audibility, velocity, Dice scopes, locks, mix preservation, Undo, state recall, worker stress, finite output, varying block sizes and zero counted heap allocations during process(). Desktop timing does **not** establish MPC CPU performance. Actual MPC XL remote checks cover five pages, screen-pad selection, Dice/locks/Undo, operator editing, native preset list, local preset/header synchronization and native XPL save/reload. Actual Remote Screen audio was captured and its nonzero, unclipped signal verified. Physical-pad/Q-Link testing, hardware polyphony/CPU, full host-project recall and subjective/style listening approval remain pending. No public release or website publication has occurred.

Install only for development testing on MPC standalone OS3.10.1+ with Preferences → Enhancements → Enable Enhancements / External Plugin Support enabled. Copy the complete `kim - VST - ION DRUM` folder into a drive's `VST2 Plugins` folder. Device-specific startup/UI and storage behavior remain unverified.

## Identity and licences

Name ION DRUM; manufacturer kim; UID `KkLU`; stereo instrument, zero inputs; permanent parameter0 Master. Canonical per-pad parameters use stable IDs; selected-pad/operator proxies are non-automatable editor views. Do not reuse another plugin's identity.

Original code/artwork: MIT, see LICENSE. Shared framework/DSP helpers: pinned inmusic-software/mpc-plugin-builder-sdk, MIT. Build-time static typography: Space Grotesk by Florian Karsten, SIL OFL1.1; source/license in design/typography. Dynamic runtime labels use MPC's built-in fonts. Raster glyphs ship without the font binary. The approved AI-generated concept is a design reference, not code or a device capture.

## Device QA notes

`design/device-0.1.0/` contains actual screenshots, audio metrics and installed-runtime hashes. The270runtime files were exported from NVMe and SHA256-compared to the local final build. A disposable native `ionqa.xpl` was subsequently saved in the device plugin root for recall testing; it is not public content. Back it up before replacing the installation. Save future personal presets outside the plugin installation directory to avoid upgrade deletion.

## Random patterns (0.2.0)

Use MAIN → PATTERN. The SOUND/PATTERN switch changes the editor/Q-Link view only; it does not replace sounds. A: Length (1/2/4 bars), Style (Straight/Halftime/Broken), Swing, Velocity Variation. B: Kick/Snare/Hat/Perc density. C: Hat Division (1/4–1/32), Velocity, Accent, preview BPM. D: Preview, Follow Host, selected Pad, Master. Screen Q-Links follow the view through normalized editor proxies. Other sound pages keep their own mappings.

ROLL PATTERN changes only rhythm seeds. ROLL PAD changes only the selected pad's rhythm. Pattern locks freeze each lane against these two rolls; explicit density/style/timing edits still apply. Pattern UNDO restores the preceding rhythm roll; sound Undo remains independent. UNLOCK ALL clears sound and pattern locks. Numbers on left pads are the number of hits across the chosen clip length.

Kick/snare anchors support straight, half-time and broken patterns; variable hat/percussion positions, strong/weak velocities add variation. Timing follows the grid and the selected Swing setting. Open/closed hats use separate allowed positions. The generator is original, not an imported artist pattern. Preview and Follow Host default Off so loading the instrument is silent. Preview uses its BPM; Follow uses valid host tempo/PPQ. Do not enable both during host recording; automatic MPC count-in suppression has not been certified for this new sequencer. A live hardware MIDI recording cannot capture internally generated notes: export the MIDI clip instead.

## EXPORT (0.2.0)

The sixth tab has OUTPUT FOLDER, EDIT NAME, Format, velocity layers and EXPORT. Explicitly select a folder before writing; filenames are made unique rather than overwriting existing files. For normal use choose a folder outside VST2 Plugins so upgrades do not remove personal exports. Export destinations/names are transient workflow settings, not a full file-manager session saved with a preset.

- **XPM KIT + WAV** renders all16 pads into a native drum program, with1 or4 velocity layers (64 WAV for4 layers). Synthesis, filter and pad Drive are printed; Level/Pan/Choke/Master become native settings. Internal Send and external MPC FX are excluded. It is a sampled kit, not editable FM synthesis.
- **PAD WAV + FX** prints the selected pad at velocity127 with internal Send/Pan/Master, excluding external MPC effects.
- **MIDI FOR XPM** writes the generated rhythm on native drum notes36–51. Load it with the exported XPM.
- **MIDI FOR ION** writes notes72–87 for this instrument's independent chromatic input map. Load this clip on an ION DRUM track.

MIDI retains velocity, swing, tempo and the exact1/2/4-bar clip end. XPM uses44100Hz PCM24 mono samples; PAD WAV is stereo. Files are created on the worker using staging paths. Exports do not change the edited synthesis.

Actual0.2.0 MPC XL tests verified SOUND/PATTERN switching, Preview audio, rhythm Dice, lane lock and Undo, folder browsing and generated64-layer-samples/XPM/stereo WAV/MIDI files.432 runtime files SHA-match the installed NVMe version. The native browser loaded the exported XPM. Velocity-layer audition, physical Q-Link input and maximum hardware CPU remain pending. See design/device-0.2.0.

## Material prototypes and FM graph (0.3.0)

FM offers CLASSIC/RUBBER/METAL per pad. CLASSIC retains the preceding engine path for old saved sounds. RUBBER adds a rapid pitch fall with a slower undershooting rebound and constrained source coloration. METAL excites three independently damped resonant modes from the FM strike. Model selection does not rewrite the six OP settings or chosen FM topology. These are original prototypes requiring listening review, not certified artist emulations. PLASTIC/GLASS/AIR are future proposals.

Material Dice retains the selected model and topology, uses bounded model-specific ratios/bend/noise/feedback, and respects existing parameter locks. Model choice is stored separately per pad and included in WAV/XPM rendering.

FM diagrams read the same Routing.h constants as the audio engine. Arrows show modulation direction; amber OPs and lines feed OUT; pale OPs modulate others. Dark nodes are disabled; blue outlines identify the selected OP. Touch a node to edit it using the existing controls/Q-Links. Small loops indicate self-feedback controlled by Feedback. The material model is separate from the displayed six-OP graph.

## Bell and percussion (0.3.1)

Glass Room includes four newly tuned, editable sounds. A9 is Rubber, A10 is Hollow Perc, A13 is Metal, and A14 is Bell. The Bell uses additive partials, while the other pads use separate FM and material settings. See [the audition and source analysis](design/auditions/struck-materials/README.md).

In 0.3.3, A15 TOM uses a timpani-inspired mallet strike and three pitched FM carriers. Glass Room is higher and tighter, Elastic is lower and rings longer. Both hold their pitch through the tail.

In 0.3.4, A15 in Glass Room and Elastic pairs a low ringing body with a short, detuned FM collision. Pattern Dice varies notes and velocity. Preview, Follow Host and MIDI export use the same ordered swing grid. The legacy timing Humanize parameter is kept for saved-state compatibility and no longer affects playback.
