# ION DRUM

Read the root instructions, the pinned SDK AGENTS and relevant SDK skills before changes.

- User-approved name ION DRUM, vendor kim, unique ID KkLU. Independent public project; keep other instruments intact.
- Pure six-operator FM percussion plus synthesized noise; no samples. Primary owner reference is SOPHIE-inspired elastic, metallic, rubber/plastic/glass timbres. These descriptors do not certify sonic likeness or reproduce reference recordings.
- `design/main-approved.png` is the approved visual concept. Recreate artwork independently at native 1280x628 body size. Never crop its knobs into the skin. Navy/ivory/amber, left 16 pads, right A–D four-control groups and bottom Dice/actions are invariant unless the owner changes them.
- Full baseline: `../../../docs/plugins/fm-drum-design.md`. README and validation.json must distinguish source, offline tests, actual device checks and publication.
- All action controls stay in the same footer on every page. MAIN loads first for a fresh instance; saved-page restoration remains host-owned.
- Each selected-pad/op editor is a proxy; canonical parameters start at index82, stride176, 16pads. Do not serialize proxy writes over canonical state on restore. Parameter0 is harmless Master. Source index order/IDs are permanent once released.
- Sound Dice scopes are sound only; separate Pattern Dice changes only rhythm seeds. Pad locks dominate; parameter locks, pad role, mix balance, mappings and master must survive. Keep algorithms when operator locks could be invalidated. Undo restores only unmodified Dice-written values.
- Parameter callbacks may execute on the audio thread. Queue commands only there; random construction and Undo run on the worker. No allocation/locks/I/O/host notification in process(). State/worker mutex is never acquired from audio processing or parameterChanged.
- Six OP settings include enable, ratio/fixed modes, ratio, fixed Hz, fine, level, attack, decay, release, wave, velocity and phase. Engine uses acyclic phase modulation. No arbitrary cyclic routing or infinite feedback.
- One-shots ignore note-off; CC120/123 choke voices. 16 total voices, deterministic steal. Explicit default MIDI map is C Major MIDI24/26/28/29/31/33/35/36/38/40/41/43/45/47/48/50. Alternative chromatic map72–87 is independent. Do not claim physical bank detection.
- Build: `python3 tools/build.py` from this project; tests `python3 tools/test.py`. Custom TUI generator and offline previews are not hardware captures. CPU must be measured on MPC before certification. No device installation or public release has been authorized by the initial design/implementation request.

## Current hardware status — 2026-12-13

Owner explicitly requested real device QA after initial implementation. Official SDK installation/restarts were performed on MPC XL3.10.1.12, NVMe only.270runtime files were exported and SHA256-matched. MAIN/FM/ENVELOPE/MOD/FX, selected-pad/operator editing, PAD/KIT Dice, macro lock/Undo/Unlock All, native preset list/header synchronization and native ionqa.xpl save/load were remotely checked. Physical-pad/Q-Link input is pending owner response; never mark it passed from remote clicks. Maximum device CPU/full XPJ recall/subjective style approval remain pending.

Device bugs fixed: selected/proxy values needed off-audio host notifications; all16canonical pad-lock handles also need bulk-unlock notifications; duplicate knob component names disappeared on later pages (generator now uses unique IDs); local kit changes need native header display refresh. Preserve tests/notify_test.cpp and tests/ui_test.py.

Actual screenshots/metrics/hashes are in design/device-0.1.0. Raw audio/video and exported device ZIP remain ignored under build/. A disposable native ionqa.xpl was saved in the device plugin root for recall QA; back it up before updates. Save owner presets outside the installation root. No public push/release/site deployment has occurred. Local catalog/manual are development drafts with real screenshots, not a download announcement.

## 0.2.0 local work in progress

Owner approved sixth EXPORT tab and requested random patterns. MAIN SOUND/PATTERN switch is the current local working layout, pending owner preference. First2987 parameter IDs remain intact. Pattern controls/seeds/locks and MAIN normalized proxies append at2987; sound macros/canonical state retain IDs. No automatic sounds on load (Preview/Follow defaultOff). Sound and Pattern Dice/Undo are independent. Pattern locks preserve seeds against Dice, not against explicit global density/timing edits. Generation is deterministic, worker-only; playback uses bounded audio-side snapshots. MIDI FOR XPM maps36–51; MIDI FOR ION maps72–87. Plugins do not emit MIDI live to MPC. Device checks for0.2.0 remain pending. Do not publish this build without authorization.

## 0.3.0 material/diagram direction

Owner approved reassessing the instrument around materials and adding an FM graph. First step implements CLASSIC (legacy exact path), RUBBER (pitch fall plus delayed undershoot/rebound), METAL (FM excitation of three damped modes). PLASTIC/GLASS/AIR remain proposals, not implemented models. No sonic likeness is certified. FM edges/carriers remain selectable independently of material; selecting material alone never rewrites OP ratios or topology. Material Dice preserves model and topology while bounding ratios, pitch bend/noise/feedback; ordinary locks still apply.

First3069 parameter IDs/order preserved. MaterialEdit3069 is a selected-pad proxy; canonical MaterialBase3070–3085; six non-automatable enabled-node readouts3086–3091. Missing old-state entries default CLASSIC. ExportBank includes model per pad so WAV/XPM use the same model as live synthesis.

Routing.h is the only routing matrix/carrier source. tools/routing_diagram.py parses it. FM graph shows directed modulation, amber carrier-to-OUT paths, per-OP feedback-loop possibilities (Feedback knob sets strength), disabled nodes and blue selected OP; touching a node selects that OP. Diagram not a claim about an artist's private synthesis graph. Preserve graph/source equality tests.
