# Changelog

User-visible changes for the standalone FMMI firmware for SMK-37 Pro. Consolidated from the implementation and project records on 2026-12-09; no unrecorded release dates are assigned. SMK-37_984 is the update identity.

## [0.4.1] - 2026-12-19

- Added a two-pass restore that checks the backup before writing, verifies each sector and commits bank ownership last. Retry an interrupted restore with the updated updater and matching firmware.
- Protected legacy saves during setup. The updater now saves persistent audio with the running instrument’s patches and settings. Complete restores reproduce every audio slot. Older patch-only backups leave audio unchanged.
- Improved USB MIDI recovery and updater port selection during reconnects.
- Fixed G8 smoothing so bypass returns to unity gain.
- Added validation for stored mode values.

## [0.4.0] - 2026-12-19

- Added USB MIDI access to read, replace and clear individual user patches from the Library Manager.
- Added shared SMK-37 storage and verified backup and restore in the updater. Compatible updates keep saves. Confirming an instrument switch erases the previous banks and settings. Back up each instrument before switching.
- Skipped inactive grain slots and calculated stereo gains once per grain. Existing grains finish naturally when the budget is reduced.
- Added automatic vectorscope zoom up to 16× for quiet signals while preserving stereo balance and audio levels.
- Added `npm run version:sync` for package.json, the README badge and the hosted release version. Hardware and simulator About screens, installer metadata and release assets now use the package version.

## [0.3.0] - 2026-12-17

- Added a stereo Granulator on the combined lane output with freeze, spray, pitch, reverse, feedback and selectable 8/12/16/24 grain budgets.
- Added a 64-step G8 gate with live pad editing, five synchronized rates, smoothing and PRE/POST FX routing. Factory patches include editable gate patterns and start with both devices bypassed.
- Saved device settings in user sounds and browser projects. Older sounds load with both devices bypassed. Earlier firmware cannot read newly saved sounds.
- Recognized Tape-Deck SMK37 application and updater ports during MIDI discovery.

- When switching to update mode, the browser checks that the selected output disconnects, other keyboards stay connected and only one matching updater appears.
- When resuming an update, the browser rechecks the MIDI ports after the keyboard replies. It stops if another SMK appears or an original updater port changes.
- **Connect and check** now explains when it clears a verified connection and how to enable installation again with **Start device updater**.

## [0.2.1] - 2026-12-16

### Fixes

- The browser updater rejects conflicting updaters and rechecks the device identity and both connected MIDI port IDs before installation.
- Migrated USB MIDI streaming to endpoint 4 to correct outbound MIDI communication and device identity responses.
- Preserved USB audio functionality and the existing device updater.
- Added SynDRM port recognition across MIDI discovery, loader entry and firmware installation.
- Updated browser asset versioning to ensure the latest updater modules load.
- Expanded loader regression coverage for cross-firmware compatibility.
- Updated the About screen to BUILD 3 and refreshed installation documentation and firmware package references.

## [0.2.0] - 2026-12-10

- Added per-lane step parameter locks and step-quantized knob/fader motion recording. REC arms the selected lane; touched controls write until disarmed. Manual held-step editing supports individual/all-step lock clearing without deleting the note. Locked voices and their release tails retain their values independently.
- Extended browser projects to version 2 with automation and validated version-1 migration. Hardware user patches remain sound-only.
- Added four factory and four user banks, each with 16 patches. Revised all 64 factory arrangements with parameter motion while retaining their base sounds. Banks 2–4 contain 16 Industrial, 16 Ambient and 16 Techno/Trance patches, each with its own eight-bar, 128-step sequence. Matching bank positions share tempo/key conventions across the four instruments.
- Added genre labels and explicit sound/sequence/tempo replacement warnings. Loading a factory patch preserves the current transport state.
- Added PATCH Pad 4 bank selection: Pads 1–4 select factory banks and Pads 9–12 select user banks. Left/Right and K1 stay within the selected 16-patch bank.
- Added confirmed user sound Save/Load on hardware and in separate browser-local banks. Sound parameters, FX and masks are saved without replacing sequencer data. Factory banks stay read-only; Save directs users to a user bank.
- Added guarded device-storage setup with backup and explicit initialization for nonblank storage; normal Save does not erase unowned data. Save status follows durable commit, and failed/corrupt loads preserve the current sound. A failed read of either storage copy now stops the save before erasing any patches.
- Reduced feedback from 0–2000 to 0–1 without expanding it back inside the DSP. Knobs use 0.01 increments or 0.001 with Shift in PARA and modulation views; the display shows two decimals normally and three while Shift is held.
- Bounded feedback randomization and reduced factory-preset feedback values to the new range. Legacy browser projects still load, with feedback above 1 capped at 1; already-valid fractional amounts are preserved.

## [0.1.0] - 2026-12-09

### Synthesis and sequencing

- Ported desktop FMMI's two-operator FM equations to C, including four carrier/ modulator waveforms, Hz/ratio modulation, independent detuning, FM index, carrier feedback, amplitude ADSR and drive.
- Added mono/poly operation with a shared 1–8 voice budget (default four), keyboard/MIDI input, pitch bend, sustain, latched Hold and mono glide.
- Added eight live-editable 128-step note lanes, parameter randomization masks and sixteen factory presets, six with sequences, replacing the earlier bank.
- Split sounding voices across CPU0/CPU1 with single-core fallback. Reduced per-voice processing overhead while retaining conservative output bounds and keeping automatic overload voice removal disabled.
- Fixed sound edits to reach already-sounding voices on the next render block, including knob/fader edits and randomization. Preserved each voice's note pitch and applied the modulation-mode range clamp to live values.

### Interface and effects

- Added common Animate-style Home/PARA/FX/GLOBE navigation, Shift shortcuts, physical LED meanings, contextual ADSR faders and guarded preset loading.
- Added distortion, chorus, delay/reverb sends, level, pan and glide controls.
- Added boot splash, edited-sound indication, performance/overload displays and scope/spectrum/vectorscope views.
- Added a hardware-layout simulator using the C runtime and browser project export/import for sound, sequencing and performance state.

### MIDI and installation

- Added a Global MIDI page with channel selection, internal/external clock and optional Start/Continue/Stop following. External clock advances sixteenth steps every six ticks and measures tempo per beat. Settings reset at power-on.
- Added outgoing key/wheel/sustain MIDI queuing; host reception remains unresolved.
- Renamed USB strings to MMI Studios / TLBX-1 FMMI SMK37 with audio/updater suffixes. Accepted all four TLBX-1 firmware names and legacy names in updaters.
- Made the browser updater use device-updater entry by default after package verification and saved-work confirmation. Moved direct identity probing under Other options and made raw MIDI logging opt-in with `?rawlog`.
- Added a standalone source repository, simulator/build tools and dedicated portable/official-updater packages with user-supplied official V016 input.

### Known limitations

- USB MIDI output and reliable running-firmware identity replies remain unresolved; the default updater path is a workaround, not a MIDI-output repair.
- Embedded math and output scaling differ from desktop. Eight voices are shared across the instrument rather than allocated independently to every lane.
- No device saving, recording, per-step sound/gate overrides, arrangements, arpeggiator, scale/chord mapping, TRS MIDI or selectable sample format.
- Recent live-edit and MIDI/USB-name changes await recorded hardware acceptance.
