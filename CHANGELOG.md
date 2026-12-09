# Changelog

User-visible changes for the standalone FMMI firmware for SMK-37 Pro.
Consolidated from the implementation and project records on 2026-12-09; no
unrecorded release dates are assigned. SMK-37_984 is the update identity.

## [0.1.0] - 2026-12-09

### Synthesis and sequencing

- Ported desktop FMMI's two-operator FM equations to C, including four carrier/
  modulator waveforms, Hz/ratio modulation, independent detuning, FM index,
  carrier feedback, amplitude ADSR and drive.
- Added mono/poly operation with a shared 1–8 voice budget (default four),
  keyboard/MIDI input, pitch bend, sustain, latched Hold and mono glide.
- Added eight live-editable 128-step note lanes, parameter randomization masks
  and sixteen factory presets, six with sequences, replacing the earlier bank.
- Split sounding voices across CPU0/CPU1 with single-core fallback. Reduced
  per-voice processing overhead while retaining conservative output bounds and
  keeping automatic overload voice removal disabled.
- Fixed sound edits to reach already-sounding voices on the next render block,
  including knob/fader edits and randomization. Preserved each voice's note pitch
  and applied the modulation-mode range clamp to live values.

### Interface and effects

- Added common Animate-style Home/PARA/FX/GLOBE navigation, Shift shortcuts,
  physical LED meanings, contextual ADSR faders and guarded preset loading.
- Added distortion, chorus, delay/reverb sends, level, pan and glide controls.
- Added boot splash, edited-sound indication, performance/overload displays and
  scope/spectrum/vectorscope views.
- Added a hardware-layout simulator using the C runtime and browser project
  export/import for sound, sequencing and performance state.

### MIDI and installation

- Added a Global MIDI page with channel selection, internal/external clock and
  optional Start/Continue/Stop following. External clock advances sixteenth steps
  every six ticks and measures tempo per beat. Settings reset at power-on.
- Added outgoing key/wheel/sustain MIDI queuing; host reception remains unresolved.
- Renamed USB strings to MMI Studios / TLBX-1 FMMI SMK37 with audio/updater
  suffixes. Accepted all four TLBX-1 firmware names and legacy names in updaters.
- Made the browser updater use device-updater entry by default after package
  verification and saved-work confirmation. Moved direct identity probing under
  Other options and made raw MIDI logging opt-in with `?rawlog`.
- Added a standalone source repository, simulator/build tools and dedicated
  portable/official-updater packages with user-supplied official V016 input.

### Known limitations

- USB MIDI output and reliable running-firmware identity replies remain unresolved;
  the default updater path is a workaround, not a MIDI-output repair.
- Embedded math and output scaling differ from desktop. Eight voices are shared
  across the instrument rather than allocated independently to every lane.
- No device saving, recording, per-step sound/gate overrides, arrangements,
  arpeggiator, scale/chord mapping, TRS MIDI or selectable sample format.
- Recent live-edit and MIDI/USB-name changes await recorded hardware acceptance.
