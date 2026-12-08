blank.json is a neutral serialization schema for MPC 3 project export.
It was authored by saving a new, empty Drum project on the QA MPC XL,
MPC OS 3.10.1.12 (2026-12-08). It is not a stock/demo musical project.
All samples, sequences, inserted effects and plugin state blobs are absent.
Only one empty instrument is retained as a shape; the exporter creates the
128 native instrument slots, assigns user-provided audio, and writes a new
sequence. No personal project, ROM data, factory audio or DSP code is included.

The exporter is original MIT code. File format observations were checked
against a locally generated blank project and the original research at:
https://github.com/kurtjcu/MPC-project-file-definitions
https://support.akaipro.com/en/support/solutions/articles/69000873048-mpc-series-loading-mpc2-projects-in-mpc3

The earlier legacy XML project prototype failed actual import on MPC 3.
It is not used by the native exporter. Do not reintroduce unverified SXQ/XPJ
conversion or claim native project compatibility from XML/MIDI parse alone.
