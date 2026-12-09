# Port scope and validation

## Synthesis

The C engine follows desktop FMMI's phase-advance order, frequency-domain FM,
feedback from the previous raw carrier, four waveform polarities, independent
detuning, Hz/ratio modulation, frequency bounds, amplitude ADSR and tanh drive.
Coefficients are calculated per block; phases and envelopes advance per sample.
Sine/tanh use interpolated tables, detune uses a bounded polynomial, and output
uses fixed 1/16 headroom before inherited effects and a ±0.75 final bound.
This is a port of the equations, not a byte-for-byte Rust build or gain parity.

The platform retains the proven Q15 DMA output, scanner cadence, USB ownership,
incremental LCD and update loader. As on Animate, CPU1 renders every other
sounding voice through the donor mailbox while CPU0 renders the rest (identical
samples; build with AF_DUAL_CORE=0 for CPU0 only). A CPU1 fault or stall retires
it and CPU0 renders alone. The carrier phase step multiplies by 1/44100 instead
of dividing (at most 5 LSB from the previous output). No automatic overload
shedding.

## Hardware scope

- One FMMI instrument with 1–8 shared voices, default four/poly. Desktop has
  eight voices per lane; this candidate does not promise 64 hardware voices.
- Eight lanes of 128 notes share tempo, fixed 1/16 division, 50% gates and
  128-step loops. Desktop active-page-derived independent loop lengths, lane
  enable counts, per-step sound/gate overrides and arrangements are not ported.
- Host key release/Hold/sustain drive gates; desktop keybed triggers use timed
  gates. Sound edits reach sounding voices live (next 32-frame block); each
  voice keeps only its own pitch. (Previously snapshotted until the next note.)
- Sixteen compiled-in factory presets (six with sequences), browsed with
  PATCH; see CONTROLS.md. Their levels were balanced on the host to peak about
  −12 to −23 dBFS (three-note chords or the sequence), not on hardware.
- Animate-style screen, Shift overlay, Overload page, splash and visualizer.
- No recording, device patch/project storage, arp, scale/chord,
  TRS MIDI or selectable audio rate/depth. Browser project files work.
- The carrier-Hz patch value is superseded by note pitch on keyboard/sequence
  triggers, as in the desktop note-triggered path.

## Acceptance

See HANDOFF.md for exact checks and package hashes. Host tests and compilation
do not establish hardware CPU headroom, physical volume, key feel or sound
parity. First hardware pass: a quiet dry chord, release/Hold, parameter changes
followed by new notes, all FX, lane/page edits and Play/Hold LEDs. Inspect Global
Audio CPU/late buffers at four and eight voices with FX enabled.
