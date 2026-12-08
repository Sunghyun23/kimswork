# Crate Dice 0.8.0 local MPC QA

Actual native1280x800 screenshot `groove.png`, captured through Remote Screen Viewer. No mock rendering. MAIN/GROOVE navigation, all16 drum selection overview, A–D bank display, BREAK/END FILL exclusivity and MIDI export checked by remote touch. Current user state saved as Grooveqa.xpl then restored; no application restart. Original194Content files retained byte-for-byte; SD not accessed. Physical Q-Link rotation and hardwareCPU not newly certified. 0.8.0 is now published; see ../../release-0.8.0.json.

See validation.json and tests/host/sdk/build logs. Installation runtime hashes cover691files before one additional native MIDI export.

Final rebuild removes redundant dirty-flag scans on unchanged host reads. Native245,600read benchmark377.357ms to0.432583ms; not a deviceFPS measurement. Owner reported native progress-line stutter with normal audio. The latest owner state was saved/restored asLagqa.xpl without apprestart; final691files/194Content readback hashes match. Actual groove.png was recaptured from this final build.
