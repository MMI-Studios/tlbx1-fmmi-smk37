# FMMI controls

PARA opens sound banks; Left/Right switches banks. Hold Shift while turning a
sound knob for fine adjustment. Faders F1–F4 are Attack, Decay, Sustain, Release
in PARA and the envelope view (Shift + Pad 5). ADSR uses desktop 0–127 values;
attack/decay/release map to 0–2 seconds.

| Knob | Bank 1 | Bank 2 |
|---|---|---|
| K1 | Carrier waveform | Feedback, 0–2000 |
| K2 | Carrier Hz, 10–20000 | Drive, 0–100% |
| K3 | Carrier detune, ±1200 cents | Output, 0–150% |
| K4 | Modulator waveform | Step probability, 0–100% |
| K5 | Modulator mode: Hz/Ratio | Inactive |
| K6 | Modulator Hz (.1–20000) / ratio (.1–16) | Inactive |
| K7 | Modulator detune, ±1200 cents | Inactive |
| K8 | FM index, 0–3000 Hz | Inactive |

Keyboard and sequence notes replace carrier Hz with note pitch. Each triggered
voice snapshots sound/ADSR values: edits and randomization affect subsequent
notes. Pitch bend is live ±2 semitones; mod wheel sets the next notes' FM index.
Hold (Shift + REPEAT) retains released keys until disabled; sustain also works.

FX: K1 distortion, K2 chorus, K3 delay send, K4 reverb send, K5 track level,
K6 track pan, K7 glide (mono note transitions), K8 unused. Defaults are dry.
Effects continue after Stop. Shift + Pad 4 opens mixer: K1 level/K2 pan, F1 level.
Faders are inactive in other views.

Shift + PARA or Shift + Pad 8 opens modulation: modulator value, index, feedback,
modulator detune. Shift + Pad 6 opens randomization masks; arrows select banks.
Knob right includes, left excludes. Shift + ARP randomizes included sound fields.
Frequency/output start excluded; effects have separate controls, not masks.

GLOBE toggles Global/previous view. Arrows select Audio, Timing, Engine, MIDI, About and
Overload (Left once from Audio reaches Overload, twice About, three times MIDI):
- Audio: K1 master (127 unity), K2 shared voice allocation limit 1–8; also
  synth rate, AUDIO % CPU, active voices and LATE BUFFERS.
- Timing: K1 tempo 30–300; length/division, HELD KEYS, SHED VOICES (always 0:
  no automatic voice removal) and RENDER/IRQ/OTHER microseconds per buffer.
- Engine: K1 Hold, K2 mono/poly (changing mode/limit releases current voices),
  wheel use, loaded preset number and CPU1 ONLINE/JOBS/TIMEOUTS.
- MIDI: K1 **MIDI CHANNEL** 1–16 (send channel for keys, wheels and sustain;
  default 1), K2 **MIDI CLOCK** INT / MIDI IN, K3 **TRANSPORT** OFF / ON. MIDI IN:
  the sequencer steps every 6 incoming clock ticks (sixteenths) and TEMPO follows
  the measured beat; with no clock, a playing sequence waits. TRANSPORT ON: MIDI
  Start restarts from step 1 (on the next tick with MIDI clock), Continue resumes,
  Stop stops. Same behaviour as Animate. These three are not saved: they return
  to 1 / INT / OFF at power-on. In FL Studio enable the keyboard's MIDI output
  and Send master sync. Keyboard -> computer MIDI is sent but does not yet
  arrive (open USB issue, see animate-firmware/docs/USB_MIDI_OUT_INVESTIGATION.md).
- About (read-only): TLBX-1 FMMI, version, build number, firmware ID SMK-37_984, MMI Studios /
  Richard Bakos, credits (based on Melodee by Leo Kuroshita; SMK port by
  ChanceTheMaker), license GPL-3.0, tlbx.mmistudios.io.
- Overload: the first buffer that crossed the overload budget since boot
  (total/render/scan/USB/other µs, voices, limit, scanner IRQs), read-only.
Hardware-only values show -- in the simulator.

Shift + GLOBE goes Home: Pad 1 sound, 5 modulation, 7 mixer, 8 sequence,
9 presets, 10 Global, 11 masks, 13 FX, 16 visualizer. Shift + Pad 3 returns
to sound.
Play/Shift/Hold use the same physical LEDs as Animate and Void.

SEQ or Shift + Pad 2: eight lanes, each 128 steps across eight pages.
Left/Right changes pages; Shift + Left/Right selects lanes.
Pads toggle steps (default MIDI 48); hold pad + K1 changes note. The bottom
of the screen shows the sixteen steps of the page (playhead orange).
PLAY starts/stops from step 1; shifted PLAY still controls transport.
All lanes loop 128 steps at the same 1/16 division and 50% gate.
Edits work during playback. Enabled pads show the selected lane/page.
The eight lanes and keyboard share the selected voice budget.

Browser Close / release or MIDI All Notes Off releases voices and stops playback.
Browser exports include sound, all lanes, FX, masks, Hold, mode, tempo and master.
REC, SCALE, CHORD, Shift + PATCH and unshifted ARP/REPEAT are inactive.

## Screen, Shift shortcuts and visualizer

The screen uses Animate's layout and colours: the view name on the left of the
header, then the selected sequencer lane (orange, L1–L8) and step page, `*` when the sound has been edited since the
last preset load, label/value rows with a position bar (bipolar values fill from
the centre), a legend line and a status footer (PLAY/STOP, HOLD). Power-on
shows the TLBX-1 splash with this instrument's name for about 1.6 seconds while
the pads sweep; keys already play and any button or encoder skips it.

Holding **Shift** shows the available Shift shortcuts until you use one (or turn
a knob, which also keeps fine adjustment working). **Shift + Pad 16** (or Home
Pad 16) opens the visualizer; Left/Right switches oscilloscope, spectrum and
vectorscope. It shows the final output after effects and master.


## Presets

**PATCH** (or Home Pad 9) opens the factory preset browser without changing the
sound. Left/Right or K1 selects; Pad 1 (or PATCH again) asks to load and Pad 2
returns Home. On the confirmation screen **Pad 1 or PARA loads** and **Pad 2 or
Left cancels**. Home shows the last loaded preset's name.

Loading replaces all sound/ADSR values, the FX row and mono/poly mode, and
releases sounding voices. Presets marked **SEQ** (confirmation reads LOAD PRESET
+ SEQ?) also replace all eight lanes, their pattern repeating across the 128-step
loop, and set the tempo. Transport, Hold, randomization mask, master and the
voice limit are not changed. Edits after loading are not saved back to the
preset; use browser project export to keep them. There is no device saving yet.

| # | Preset | | # | Preset |
|---|---|---|---|---|
| 1 | INIT FM (startup sound) | | 9 | SYNC LEAD (mono, glide) |
| 2 | DX E.PIANO | | 10 | GROWL MONO (mono, glide) |
| 3 | GLASS BELL | | 11 | PLUCK ARP (SEQ, 118 BPM) |
| 4 | TUBULAR | | 12 | METAL GRID (SEQ, 124 BPM) |
| 5 | SOLID BASS (mono) | | 13 | NIGHT CHORDS (SEQ, 96 BPM) |
| 6 | FM BRASS | | 14 | ACID FM (SEQ, 128 BPM) |
| 7 | DRAWBAR ORGAN | | 15 | BELL CASCADE (SEQ, 90 BPM) |
| 8 | HOLLOW PAD | | 16 | KALIMBA WALK (SEQ, 105 BPM) |
