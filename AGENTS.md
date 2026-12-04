# FMMI firmware instructions

Read README.md, docs/CONTROLS.md, docs/STATUS.md and HANDOFF.md first.
This is one FMMI instrument. Keep required sources local; never add sibling
source dependencies or bundle official stock firmware.

Use apply_patch for edits. Do not run Git commands, publish or flash hardware
without explicit authorization. The owner authorized focused FMMI tests,
simulator/SMK builds and offline packaging on 2026-12-01.

Preserve the desktop FM equations and document numerical/host differences.
Maintain common PARA/FX/GLOBE/Home, Shift shortcuts and physical LED meanings.
Do not reuse unavailable buttons for unrelated functions. Keep edits live during
sequencer playback. Keep DSP/interrupt hot code and tables in SRAM, with no
dynamic allocation or automatic overload voice shedding.

Record actual validation and remaining hardware checks in HANDOFF.md.
Reconcile current release notes rather than appending conflicting claims.
