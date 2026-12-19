# Port scope and validation

## Granulator and G8 (2026-12-17)

One 16,384-sample mono capture feeds a stereo grain return after voice
mixing. G8 gates the blend before or after FX. The devices are shared and
independent of per-lane locks. Sound records grew from 124 to 174 bytes
within the 440-byte limit. No change to the grouped storage layout.
Run node tests/devices_test.mjs after building WASM for device checks.
Simulator coverage includes eight lanes with different locks, 24 grains
and G8. The owner reported a manual pass for the device rollout. Hardware
late-buffer counts, CPU1 timeouts and patch recall were not reported separately.

## FMMI step locks and motion recording (2026-12-10)

Implemented selected-lane, step-quantized parameter recording and 15-field step
locks (carrier Hz is excluded because note pitch replaces it). REC arms/disarms;
touched parameters latch-write on subsequent steps until disarmed. Stop/Start
or lane changes clear touched controls without disarming. Manual SEQ hold:
K1 note, K2 parameter, K3 value (Shift fine), K4 left clear parameter, K5 left
clear step; faders lock ADSR. A tap toggles a note on release; editing a held
pad preserves its note. Record LED/footer and simulator button expose state.

Voice-scoped locked values protect other lanes and released tails. Base edits
still update unlocked fields; clearing a currently gated note's lock restores
its base value. Shared FX/master/polyphony/pitch bend are not lane automation.
No interpolated high-resolution automation or keyboard note recording.
All 64 factory arrangements now contain motion, retaining names/base sounds;
the first ten gained note sequences. Factory loading replaces notes/locks/tempo
and disarms recording; user sound loading preserves notes/locks/transport.

Version-2 browser project exports include locks; validated version-1 imports
clear automation and retain legacy feedback migration. Invalid imports reject
before mutation. Hardware user saves remain sound-only; edited sequences and
recorded motion are volatile on hardware. No flash-format/USB/bootloader changes.

Authorized validation: native reference DSP, lane/release isolation, lock
quantization/clearing, recording latch/disarm, external MIDI clock, held-pad
editing, all factory loads and sound-bank preservation tests passed. WASM
worklet tests passed v2 round-trip, malformed-lock atomic rejection and v1
migration; genre sound/sequence regressions passed. SMK build and offline
packaging passed. Chromium loaded a factory, armed REC, recorded feedback
across three steps, disarmed while playback continued and exported v2, with
base feedback unchanged and no page errors. Isolated browser storage used.
Hosted snapshots refreshed/verified/staged; three publishing checks passed.

Final FMMI application 152148 bytes; lock arrays 34816 bytes; reported remaining
resource arena 153952 bytes. Portable build/smk/fmmi-update.bin SHA-256:
dfa911e54c403f9e74ec26216dc8a3f5bb1e64a2b874c0703bc27730014c7a6f.
Hardware timing/listening and tactile acceptance remain untested. Next: owner
checks REC/step locks, multiple lanes and CPU/late buffers on SMK; retain
browser exports for sequences. No Git, deployment or device writes.

## Genre factory arrangements (2026-12-10)

Banks 2–4 now contain 16 Industrial, 16 Ambient and 16 Techno/Trance sounds,
each with an individual 128-step arrangement. Bank 1 is preserved exactly.
New patterns use at most three note lanes; feedback stays 0–1. Shared bank/slot
tempos and keys follow the four-instrument genre contract. Genre labels appear
on hardware/browser bank selectors. Browser confirmation explicitly warns that
sequence-bearing patches replace sound, sequence and tempo. No automatic play.
User storage, DSP and the existing sequence gate behavior are unchanged.

Native runtime/storage suites, WASM rebuild and worklet tests passed. New
tests/genre_presets_test.mjs verifies all sixteen Bank 1 semantic fingerprints,
48 unique sounds and sequences, all eight pages, intended scales/tempos,
bounded nonzero rendered sequence audio and transport preservation. These are
host checks, not hardware listening or CPU-budget validation. SMK compilation
and offline packaging passed in the parent session: application 149,296 bytes;
portable SHA256 `e4b5d5fd59ed9ef837e686e937b8d027ab712eae8c1b98d16b182f56f3fdbe8d`.
No hardware was flashed. The simulator entry uses the `genres1` cache version.
Next: audition balance/tails and transitions on SMK; browser/device save formats
remain unchanged. Full catalog: docs/FACTORY_BANKS.md (relative to repo root).


## Four factory/user banks (2026-12-10)

Implemented 64 factory sounds and 64 user slots, shared PATCH controls and
engine-specific browser/device persistence. User payload is compact and validated
before application; user loading preserves sequence/transport. Factory loads retain
their existing sequence behavior with an explicit confirmation warning. Hardware
storage uses grouped A/B replacement and ownership checks; browser IndexedDB writes
are acknowledged only after transaction commit. Device setup backs up before explicit
initialization when the namespace is not blank.

Validated native runtime plus all64 factory loads and all64 user round-trips,
invalid payload/stale acknowledgement/failed save handling, sequence preservation,
storage interruption/ownership tests, WASM build and worklet tests. Root browser
validation in Chromium passed all3 instruments: edit parameter, save User4 Patch16,
reload, load exact value, with no page errors in isolated browser contexts.
SMK compilation and offline packaging passed. Current local package identities and
hashes are recorded in build/smk/package-report.json. No hardware flashing or
physical persistence/manual sound audition was performed. Next: owner auditions
new presets and verifies save/reboot/load on hardware.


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
  enable counts, per-step gate overrides and arrangement editing are not ported.
  Per-step synth locks and step-quantized knob/fader recording are implemented.
- Host key release/Hold/sustain drive gates; desktop keybed triggers use timed
  gates. Sound edits reach sounding voices live (next 32-frame block); each
  voice keeps its pitch and locked values, including through release tails.
- 64 compiled-in factory presets, all with sequences and parameter motion,
  browsed with PATCH; see CONTROLS.md. Numerical audio bounds were checked
  on the host, not auditioned on hardware.
- Animate-style screen, Shift overlay, Overload page, splash and visualizer.
- No note recording, device sequence/project storage, arp, scale/chord,
  TRS MIDI or selectable audio rate/depth. Device sound patches and browser
  projects work; version-2 projects include automation.
- The carrier-Hz patch value is superseded by note pitch on keyboard/sequence
  triggers, as in the desktop note-triggered path.

## Acceptance

See HANDOFF.md for exact checks and package hashes. Host tests and compilation
do not establish hardware CPU headroom, physical volume, key feel or sound
parity. First hardware pass: a quiet dry chord, release/Hold, parameter changes
followed by new notes, all FX, lane/page edits and Play/Hold LEDs. Inspect Global
Audio CPU/late buffers at four and eight voices with FX enabled.
