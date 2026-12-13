# ION DRUM manual

ION DRUM is a 16-pad FM percussion instrument by kim. Version 0.3.4 is the first public preview. Its target is elastic, plastic, rubber, glass and metal percussion, using SOPHIE as an artistic reference. It synthesizes its own sounds; no reference samples are included.

## Start with MAIN

Touch a pad to select and audition its sound. The sixteen controls on the right edit that pad. The layout follows MPC order: pads1–4 are the bottom row,13–16 the top row. External MIDI plays sounds without moving the selected editor pad.

| Q-Link group | 1 | 2 | 3 | 4 |
| --- | --- | --- | --- | --- |
| A / Character | Pitch | Tone | Shape | Feedback |
| B / Envelope | Attack | Decay | Punch | Bend |
| C / Texture | Metal | Noise | Drive | Filter |
| D / Mix | Level | Pan | Send | Choke |

Tone controls FM depth, Shape changes operator frequency relationships and Metal adds inharmonic spacing. Punch controls pitch-envelope speed; Bend sets its upward depth. Filter is a low-pass. Noise is synthesized. Send feeds a fixed stereo echo ambience, not a room reverb. Choke assigns a mutual-exclusion group; Off allows tails to overlap.

## Generate a new sound

ROLL PAD changes the selected unlocked pad. ROLL KIT changes all unlocked pads. Roles and mixer values remain unchanged. Lock a whole pad with its pad icon, or lock individual eligible controls above their knobs. D / Mix stays unchanged by Dice and has no Dice locks. Locks protect against randomization, not deliberate edits.

UNLOCK ALL clears every pad, macro, operator and algorithm lock. UNDO restores the most recent Dice change, keeping values deliberately edited afterward. Undo history is not saved in projects. Dice changes sounds; it does not create a MIDI rhythm.

New parameter snapshots enter the audio cache within16callbacks. Sound changes apply to new hits; existing one-shot tails keep their trigger-time settings. This avoids replacing an active voice's complete FM topology abruptly.

## Edit the six operators

Open FM, select OP1–6 and edit its frequency mode, ratio or fixed Hz, fine tuning, level, attack, decay, release, waveform, velocity sensitivity and start phase. The algorithm diagram shows higher-numbered operators feeding lower-numbered operators. Operator locks keep their values fixed and prevent Dice from changing the routing. Enabled operator settings remain independent across pads.

ENVELOPE groups global amplitude/pitch and selected-operator envelopes. MOD groups velocity, phase and material controls; this prototype has no LFO. FX groups existing pad texture/mix controls and the master level. All pages keep actions at the bottom.

## Kits and saved projects

The local header arrows and MPC's native PRESET list select Deep Metal, Elastic, Glass Room and Init. These are starting kits; the final factory library and the artistic sound target are still under review. Init uses a single sine operator with no noise while retaining pad roles and mix assignments.

MPC projects and native plugin presets save the actual sound and locks. Restoring a project must not replay preview/Dice commands. There is no separate sample bank, WAV library or rhythm export in this instrument.

## MIDI notes

The reference C Major A-bank map uses MIDI24,26,28,29,31,33,35,36,38,40,41,43,45,47,48,50 for pads1–16. A separate chromatic map72–87 is also available. Physical bank positions depend on MPC Pad Perform settings; the plugin receives note numbers and cannot automatically identify a physical bank. MIDI Learn is not implemented.

Drums are one-shots and ignore ordinary note-off. CC120/123 choke voices. Up to16voices are active with deterministic stealing. The separate mixer choke groups can cut competing open/closed hats.

## Development and compatibility

Requires MPC standalone OS3.10.1+ and Enable Enhancements / External Plugin Support. The complete plugin folder goes in VST2 Plugins on a drive. Desktop, ARM32 and ARM64 builds and host checks exist; actual device validation is recorded separately and must not be inferred from an offline preview. There is no public download yet.

Aggressive FM and saw/triangle waveforms are not oversampled or fully band-limited in this prototype. The voice cap, DC removal and bounded output clipping do not establish worst-case MPC CPU headroom or equal perceived loudness. Physical controls, long-session behavior and artistic sound approval require their own checks.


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

Actual0.2.0 MPC XL tests verified SOUND/PATTERN switching, Preview audio, rhythm Dice, lane lock and Undo, folder browsing and generated64-layer-samples/XPM/stereo WAV/MIDI files.432 runtime files SHA-match the installed NVMe version. The native browser loaded the exported XPM. Velocity-layer audition, physical Q-Link input and maximum hardware CPU remain pending.


## Material prototypes and FM graph (0.3.0)

FM offers CLASSIC/RUBBER/METAL per pad. CLASSIC retains the preceding engine path for old saved sounds. RUBBER adds a rapid pitch fall with a slower undershooting rebound and constrained source coloration. METAL excites three independently damped resonant modes from the FM strike. Model selection does not rewrite the six OP settings or chosen FM topology. These are original prototypes requiring listening review, not certified artist emulations. PLASTIC/GLASS/AIR are future proposals.

Material Dice retains the selected model and topology, uses bounded model-specific ratios/bend/noise/feedback, and respects existing parameter locks. Model choice is stored separately per pad and included in WAV/XPM rendering.

FM diagrams read the same Routing.h constants as the audio engine. Arrows show modulation direction; amber OPs and lines feed OUT; pale OPs modulate others. Dark nodes are disabled; blue outlines identify the selected OP. Touch a node to edit it using the existing controls/Q-Links. Small loops indicate self-feedback controlled by Feedback. The material model is separate from the displayed six-OP graph.

## Impact voices and pattern timing

In Glass Room and Elastic, A15 TOM combines a low pitched body with a short, detuned FM collision. On MAIN → PATTERN, Vel Var controls random velocity variation. Note timing follows the grid and Swing for Preview, Follow Host and MIDI export. The site audition is a hand-arranged 160 BPM phrase rendered with ION DRUM.
