# FMMI controls

## Granulator and G8

Press FX to return to the original effects. Left and Right cycle between
Effects, G8, Granulator and Grain Bus. Device edits are live during playback.

| Page | Controls |
|---|---|
| GLOBE → Audio | K3 grain budget (8, 12, 16 or 24, default 12), K4 G8 position (PRE or POST FX) |
| G8 (Shift + FX) | K1 enable, K2 gate steps per sixteenth (1, 2, 4, 8, 16), K3 smoothing (0–100 ms), K4 select step, K5 amplitude (0–15), K6 page |
| G8 pads | Toggle the selected page’s 16 steps. Shift + arrows also changes page. K4 selects a step without toggling it. |
| Granulator | K1 enable, K2 dry/wet, K3 rate (1–64 Hz), K4 size (8–450 ms), K5 pitch (±36 semitones), K6 contour, K7 spray, K8 freeze |
| Grain Bus | K1 timing jitter, K2 size variation, K3 stereo width, K4 feedback, K5 read position (0 is newest), K6 reverse |

FMMI captures about 372 ms of mono synth output and returns stereo grains.
Freeze holds that buffer. When recalled on an empty buffer, it captures the
first loop of new sound. Bypassing the Granulator clears the capture.
Full wet keeps feeding the buffer. Reducing the budget lets active grains finish.
G8 gates the blend before FX in PRE, or the complete mix in POST. Delay
and reverb continue internally while POST is closed. Both devices start
bypassed on older sounds. The devices process the combined output of all eight lanes.
Existing voice locks and REC continue to target synth parameters. Device
settings are shared by the patch and are excluded from motion recording.

## Synth and sequencer

**REC** arms selected-lane motion recording. Hold a SEQ pad: K1 note, K2
parameter, K3 lock value, K4 left clear one lock, K5 left clear all step locks;
faders lock ADSR. See [Automation](AUTOMATION.md) for recording and save behavior.

PARA opens sound banks; Left/Right switches banks. Hold Shift while turning a
sound knob for fine adjustment. Faders F1–F4 are Attack, Decay, Sustain, Release
in PARA and the envelope view (Shift + Pad 5). ADSR uses desktop 0–127 values;
attack/decay/release map to 0–2 seconds.

| Knob | Bank 1 | Bank 2 |
|---|---|---|
| K1 | Carrier waveform | Feedback, 0.00–1.00 |
| K2 | Carrier Hz, 10–20000 | Drive, 0–100% |
| K3 | Carrier detune, ±1200 cents | Output, 0–150% |
| K4 | Modulator waveform | Step probability, 0–100% |
| K5 | Modulator mode: Hz/Ratio | Inactive |
| K6 | Modulator Hz (.1–20000) / ratio (.1–16) | Inactive |
| K7 | Modulator detune, ±1200 cents | Inactive |
| K8 | FM index, 0–3000 Hz | Inactive |

Feedback uses 0.01 knob increments, or 0.001 with Shift, in both PARA and the
modulation view. Its readout shows two decimals, or three while Shift is held.
This is the actual feedback gain before the FM index, not a scaled 0–2000 value.
Legacy browser projects cap feedback above 1 at 1; fractional values are retained.
Factory presets with feedback were reduced in proportion to the new range.

Keyboard and sequence notes replace carrier Hz with note pitch. Sound/ADSR edits
and randomization update sounding voices on the next block, preserving note pitch.
Pitch bend is live ±2 semitones; mod wheel changes FM index on sounding voices too.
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


## Patch banks and saving

PATCH (or Home Pad 9) opens the selected bank without changing sound. Pad 1
loads, Pad 2 returns Home, Pad 3 saves, and Pad 4 selects a bank. On the bank
screen, Pads 1–4 select Factory 1–4 and Pads 9–12 select User 1–4. Each bank has
16 patches. Left/Right or K1 moves within that bank and stops at its first/last
patch. Pad 1 or PARA confirms a load/save; Pad 2 or Left cancels.

Factory banks are read-only: Save from a factory bank opens user-bank selection.
Choose a user bank, choose a destination patch, then press Pad 3 and confirm.
Bank 1 preserves the original base sounds; all 64 arrangements now include locks,
and previously sound-only entries gained sequences. Banks 2–4 are Industrial, Ambient
and Techno/Trance, each with 16 sounds and individual 128-step sequences.
All factory patches replace sound, sequence, automation and tempo after warning.
Transport stays unchanged. See [Factory banks](FACTORY_BANKS.md) for the catalog.

User patches store sound parameters, all seven FX settings and randomization
masks. FMMI additionally stores mono/poly mode and voice limit. User sound loading
preserves sequencer notes, tempo, transport, master level and performance gates.
Storage failure or an empty/corrupt patch leaves the current sound unchanged.
A save is reported successful only after storage commits.

Browser user banks use engine-specific IndexedDB and remain separate from device
banks. Export project still saves the complete browser project, including its
sequence. Device storage is isolated by firmware; switching firmware does not
share user patches between engines. If an existing device region is not blank,
use [Device storage setup](../web/provision.html) to back it up and explicitly
initialize this firmware's storage. Normal Save never silently erases foreign data.
