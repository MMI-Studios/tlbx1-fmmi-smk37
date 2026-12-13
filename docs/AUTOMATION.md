# Step locks and motion recording

Each of the eight lanes has 128 steps. Locks override the underlying sound
for that step's voice; unlocked fields follow the base patch. Release tails
retain their locked values when the next note starts. Polyphony still shares
the existing voice budget; locks do not add voices.

## Edit a step

Open SEQ. Left/Right selects pages; Shift + Left/Right selects lanes.
Tap a pad to toggle its note. Hold a pad and use:

| Control | Action |
|---|---|
| K1 | Note |
| K2 | Choose the synth parameter to lock |
| K3 | Set its value; Shift gives finer increments |
| K4 left | Remove the selected parameter's lock |
| K5 left | Remove every lock on this step |
| Faders 1–4 | Lock Attack, Decay, Sustain, Release |

Editing a held step leaves its note enabled/disabled as it was. A lock can be
prepared on a rest, but it sounds only when that step triggers a note.
The display shows the chosen parameter, value and LOCK ON/BASE. Clearing a
currently gated note's lock restores that field's base value immediately.
Already released tails keep their values; clearing affects the next trigger.

## Record motion

1. In SEQ, select the lane with Shift + Left/Right.
2. Press REC (or **Record motion** in the simulator). Its LED and footer show armed.
3. Press PLAY if stopped, then open PARA, Shift + PARA or the envelope page.
4. Turn knobs or move ADSR faders. The mod wheel can also record FM index.
5. Press REC again to finish. Playback continues and repeats the recorded values.

Recording is step-quantized, with the latest movement winning within a step.
Once touched, that parameter continues writing its last value to subsequent
steps until recording is disarmed. Untouched parameters and other lanes are
not overwritten. Stop/Start or changing lanes clears the touched-control set;
REC stays armed. Factory loading disarms it. Clearing a lock also releases
that parameter from the current recording pass.

Edits and recording work while playing, including externally clocked playback.
The first external clock pulse starts stepping; MIDI transport must be enabled
to accept external Start/Stop. This is parameter recording, not note recording.

## Scope and saving

All fifteen meaningful note-synth fields can be locked: waveforms, detunes,
modulator mode/value, index, feedback, drive, level, ADSR and probability.
Carrier Hz is excluded because sequenced note pitch supersedes it; use NOTE
or carrier detune. Probability affects triggering, not an already sounding note.
Shared FX, master level, pitch bend and mono/poly allocation are not lane locks.
Parameters change at step boundaries; continuous interpolated automation is
not implemented.

Automation uses 16-bit stored values with finer allocation around modulator
ratios. The DSP receives decoded values; a ratio is bounded to 16.

**Export project** saves notes and automation in version-2 JSON. Version-1
projects remain importable with empty automation; invalid imports leave the
current project unchanged. User patch Save on hardware or in the browser saves
the base sound, not notes or automation. Hardware sequence/project persistence
is still unavailable: power-off loses edited sequences and recorded motion.

All 64 factory patches now load a sequence and authored parameter motion.
Loading warns before replacing sound, sequence, automation and tempo. Their
names, base sounds and genre-bank organization are retained.
