# Pure FM drum instrument — design baseline

Updated: 2026-12-13. Status: approved direction and MAIN concept image; initial0.1.0 source/build and remote MPC XL QA implemented. Physical input, worst-case CPU and artistic sound approval remain pending. Product name: ION DRUM. Manufacturer: kim (explicitly confirmed). Permanent UID: KkLU. Current project: `mpc-software/plugins/public/IonDrum`. See its README and validation.json for implementation limits and actual evidence. No public release has been made.

## Latest primary sonic direction

The owner specifies SOPHIE-inspired drums as the main concept, superseding a generic or primarily vintage FM drum palette. Target descriptors below are design interpretations, not claims about the artist's actual equipment or production technique. Build original synthesized sounds, without copying recordings or bundling reference samples.

- Elastic pitch movement and weight in kicks; pitched transients rather than only standard analogue recipes.
- Metallic, glass-like and hard plastic percussion with independently shaped transient and body.
- Rubbery, wet/squelching synthetic tones, contrasting short dry hits and ringing resonant tails.
- Maintain editable instrument roles, velocity response and a useful mix; avoid equating the reference with arbitrary harshness or maximum distortion.
- Dice must explore coherent material/frequency/envelope combinations inside the chosen role. It must vary more than pitch and distortion while rejecting silence, runaway levels and unusable durations.
- The approved MAIN composition, navy/ivory/amber palette, 16-pad grid, four Q-Link groups and bottom actions remain the visual baseline. Exact material-oriented macro names/mappings are proposals pending review, not silently approved changes.

Approved concept image: generated 2026-12-13, stored in `mpc-software/plugins/public/IonDrum/design/main-approved.png`. Preserve a repository copy before using it as an implementation asset or referenced release artwork. It is a concept, not a device capture.

## Approved direction

- Pure FM drum instrument without a sample layer; 16 independently editable pads.
- Six operators per pad, with only the required operators enabled. Initial sounds generally use two to four operators; OP5/6 are available for more complex percussion.
- Operator selection reuses one set of editing controls and Q-Links, rather than exposing six complete control banks at once.
- Ratio and fixed-frequency modes, fine tuning, operator envelopes, feedback, pitch envelope, velocity modulation and algorithm selection belong to the synthesis design.
- Musical randomization is a first-class feature: whole-kit Dice, selected-pad Dice, pad and parameter locks, Unlock All and undo of the most recent Dice transaction.
- Default randomization preserves the pad's instrument role. Kick, snare, hat and other percussion have distinct frequency, modulation and envelope ranges. A separate free-experiment scope may loosen these constraints.
- Place action controls consistently at the bottom, following the established product family. Q-Link provides four groups of four controls per page; visible order must agree with hardware order.

## Dice transaction contract

- Whole-kit Dice changes unlocked sound parameters on unlocked pads. Selected-pad Dice affects that pad only. A pad lock overrides all parameter eligibility within that pad.
- Keep pad assignment, role, MIDI mapping and mix balance unchanged by default. A sound's operator levels remain eligible synthesis parameters; mixer gain/pan, routing, global tempo and master output do not become random parameters implicitly.
- A parameter lock freezes its effective value. Algorithm selection must also respect locked operator settings: select a compatible routing or retain the current algorithm, rather than making a locked component ineffective.
- Generate a complete candidate off the audio thread. Publish the bounded result as one transaction; do not perform random patch construction, allocation or host notification inside audio processing.
- Validate finite values, valid routing, audible carrier paths, bounded feedback/envelopes and output levels. Retain the previous patch if a candidate cannot satisfy those conditions. Do not claim automatic validation guarantees musical quality.
- Undo restores exactly the values changed by that Dice action, including enable states and algorithm choice. It does not undo subsequent unrelated manual edits silently; define the interaction before implementation.
- UI and hardware parameter readback must show the actual committed values immediately. Dice changes sound, not patterns, unless a later explicit design adds a pattern generator.

## Proposed page responsibilities — layout approval pending

| Page | Responsibility |
| --- | --- |
| MAIN | 16 pads, selected instrument, performance macros, per-pad Dice and locks |
| FM | Algorithm diagram, OP1–6 selection, operator frequency/level/feedback editing |
| ENV | Selected operator envelope and pitch envelope |
| MOD / FX | Velocity/modulation assignments and effects; exact feature set pending |

The exact 16-control MAIN mapping, visual style, waveforms, algorithm inventory and FX list still require design review. A fixed routing/feedback implementation must be chosen before exposing algorithms. No arbitrary cyclic routing is implied.

## Implementation and validation gates

1. Confirm product name and manufacturer before official SDK scaffolding; allocate a unique permanent UID. Do not reuse another instrument's UID or sampler implementation as the FM engine.
2. Prototype synthesis and benchmark representative two-, four- and six-operator patches before promising polyphony. Test dense 16-pad input, long releases, feedback, FX and abrupt parameter changes on both CPU targets.
3. Bound active voices; define deterministic voice stealing and pad choke behavior. Disabled operators must not accidentally silence required carrier/modulator paths.
4. Verify operator envelopes, note-off, velocity response, retrigger phase, fixed/ratio modes, smoothing and finite output across variable block sizes and MIDI sample offsets.
5. Exercise many seeded Dice transactions for role preservation, lock invariance, silence/runaway rejection, undo, stable state recall and cross-thread publication. Listen to representative results; automated checks are not a substitute for audition.
6. Verify all pages, browser overlays, touch targets and Q-Link guides on actual MPC hardware. Physical-pad identity cannot be assumed from a MIDI note number or automatic-playback event.
7. Follow the existing pinned SDK build/host validation and release policies. No device installation, release, push or website publication has occurred for this design.

## References

- [Elektron: Digitone algorithms](https://support.elektron.se/support/solutions/articles/43000566579) — established four-operator routing example.
- [Yamaha: DX7](https://jp.yamaha.com/products/music_production/synthesizers/dx7/index.html) — established six-operator, 32-algorithm example. These examples are context, not copied algorithms or evidence of MPC CPU capacity.

## Initial implementation / device QA record

0.1.0 native/ARM32/ARM64 builds and SDK/host/regression checks pass. The approved concept was preserved in `IonDrum/design/main-approved.png` and recreated independently as native-size artwork. MAIN/FM/ENVELOPE/MOD/FX draw on MPC XL3.10.1.12. PAD/KIT Dice, locks/Unlock All/Undo, selected-pad/operator readback, native presets and XPL save/load were remotely checked. Installed270runtime files match the local final build by SHA256 after official export. Device audio has been captured; it is not a subjective sonic approval.

Scope limits:16totalvoices; acyclic phase modulation with synthesized noise; no sample layer or pattern generator. MOD currently exposes velocity/phase/material controls, not an LFO. Send is fixed echo ambience, not room reverb. New hits pick up cached patches over at most16callbacks; existing tails keep trigger-time patches. Physical Q-Link/pads, worst-case device CPU, full XPJ reopening and final curated sound library remain pending. External SSD/SD were not modified.


## 0.2.0 random-pattern/export work

Owner added random-pattern generation and approved the sixth EXPORT tab. Local MAIN SOUND/PATTERN view preserves the first five sound pages. Separate rhythm seeds/locks/Undo,1/2/4-bar generation, Straight/Halftime/Broken, density/swing/humanization/accent and preview/follow playback are implemented. Export formats: native XPM+velocity WAVs, selected-pad WAV+internalFX, MIDI for XPM36–51 or ION72–87. No live MIDI output. Actual MPC XL runtime/file/render checks passed; native XPM re-import/physical encoders/CPU remain pending. Public deployment is not authorized by this local implementation.

## 0.3.0 first material models and visible FM graph

User approved material-oriented redesign after rejecting generic metallic halftime demos. First deliverable: CLASSIC/RUBBER/METAL voice models; later PLASTIC/GLASS/AIR remain unimplemented proposals. Rubber: pitch fall/rebound and constrained source coloration. Metal: FM strike plus three damped resonators. All preserve selectable original FM topology and operator editing; no artist algorithm is claimed. New parameters append after3069. UI: FM has touch model selection, eight DSP-derived directed graphs, amber carriers/output, pale modulators, feedback loops, disabled/selected OP states and node-to-editor selection. Dice in material models preserves their graph/model and uses constrained source settings. Desktop checks pass;0.3.0 hardware record is separate from historical0.2.0.
