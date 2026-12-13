# ION DRUM0.3.0 actual device UI

2026-12-13, MPC XL3.10.1.12, NVMe. fm-metal.png is the actual Remote Screen device capture. Native/ARM32/ARM64 builds, host simulator and material/graph tests pass.

Actual checks: fresh MAIN; FM graphs; node→OP editor selection; disabled OP activation colors; six parallel carrier sizes; CLASSIC/RUBBER/METAL selection; graph changes across seven observed topologies. Desktop source-equality and image-size checks cover all eight graphs.

Two bugs discovered and fixed before final capture: enabled-node readbacks were not refreshed after OP On edits; node PNG names collided across62px and46px graph layouts.

Material engines are initial prototypes, not artist emulations or owner-approved sounds. Physical encoders/pads, new-model velocity/export audition, full XPJ recall and worst-case CPU remain pending. Earlier0.2.0 CPU/exports do not certify the new engines. Source carries new material parameters after3069 old parameters; old state defaults CLASSIC. No release/push/site publication.
