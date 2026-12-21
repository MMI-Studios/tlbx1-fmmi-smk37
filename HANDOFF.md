# FMMI firmware handoff

## 2026-12-19 bug fixes

Use the updated local updater with the matching firmware for two-pass restore.
Storage recovery, MIDI reconnect handling and G8 bypass changed. Local storage,
simulated restore, WASM and SMK builds and offline packaging passed. Hardware
checks remain open. Back up saves and export user audio separately before
testing migration and reconnect on a spare keyboard.

## Audio (2026-12-18)

The grain renderer now tracks active slots and caches pan gains. Check live budget changes and dense playback on hardware.
Native, storage, WASM device checks and SMK build passed. Packaging pending.

## Vectorscope (2026-12-18)

The display now uses up to 16× automatic vectorscope zoom.
Native display checks and WASM and SMK builds passed. Verify quiet and
loud patches on the keyboard next. Updater packages have not been refreshed.

## Granulator and G8 (2026-12-17)

See docs/CONTROLS.md. Native DSP, storage, loader, simulated MIDI discovery,
WASM worklet, factory, automation and device checks passed. SMK image
157,596 bytes, resource arena 121,184 bytes. Local offline update 6e267c36
matched the served bytes. The owner reported that manual testing passed.
Next measure timing with dense grains and verify hardware patch save and recall.

## Firmware release automation (2026-12-13)

Added release branch PR builds and tag-matched GitHub Release uploads.
Local SMK builds and offline packaging passed. Workflow YAML and portable
hashes checked locally. Configure SMK37_V016_URL and verify the first hosted
run. No releases published or hardware flashed.

## Patch storage (2026-12-12)

Saves now abort on flash read errors during either A/B selection. Native
bank tests passed with faults at every read before erase. Rebuild and review
packages before device testing. No hardware was flashed.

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


## Feedback range reduction (2026-12-10)

Feedback now uses actual 0–1 gain, with .01 knob steps or .001 with Shift in both
PARA and modulation, 2/3-decimal readouts and fractional browser inspector input.
Randomization follows the new range. Five factory presets divide old feedback
by 2000. Browser v1 imports still accept legacy 0–2000 values, capping values above
1 while preserving fractions. DSP equations/output headroom otherwise unchanged.

Passed native runtime/loader tests, WASM/worklet tests, SMK compile and offline
packaging. Used existing stock V016 via --stock from Animate's assets, no copied
dependency. Application SHA256 3c1b3068892ceddf85daad6217aa49be4e93c74e59496facd5bba4a314f61fdb;
portable fmmi-update.bin SHA256 13d31bd5768a960d9847300b95b6d96501e6e8923c1dd371fcca19649b01cc96.
Parent docs snapshots/staging refreshed. No flashing or hardware validation.
Next: audition feedback sweep and Shift fine adjustments on device; high FM index
and waveform choices can still sound harsh. MIDI limitations remain unchanged.

## Independent repository initialized (2026-12-04)

Owner requested independent Void Seed/FMMI repositories like Animate. Initialized
this directory on main, added portable line-ending rules and documented repository
boundaries. Existing source/vendor dependencies remain local; ignore checks
exclude build output, WASM, updater manifest and user-supplied stock firmware.
No staging, commits, remote creation, push, build, test or flashing performed.
Parent ignore rules unchanged. Initial commit/remote and parent submodule
registration remain owner-controlled next steps; see docs/REPOSITORY.md.

## Shared local simulator host (2026-12-04)

Started serve-sims.py on loopback port 8797 (PID 23056 at launch), with
/animate/, /voidseed/, /fmmi/ and /tlbx-loader. The loader is a chooser for
existing engine-specific verified updaters, not a replacement flashing protocol.
Added reusable serve-sims.cmd. No hosts-file edit is needed for the requested IP
URLs; no Windows startup service was installed. Browser launch commands succeeded;
CUA browser host and agent-browser were unavailable, so no interactive browser
acceptance is claimed. All pages/updaters/WASM returned HTTP 200. Each served
WASM initialized and rendered finite nonzero audio in Node. Void/FMMI current
WASM builds passed after adding their existing local freestanding header path;
Animate uses the just-built slot-LFO candidate. No device writes or Git actions.
Port changes create a different browser-storage origin; export old Animate
projects for transfer. Desktop packaging discussed only: Electron recommended
for existing Web MIDI/SysEx workflow; Tauri needs platform webview MIDI proof.
Next: owner auditions all three and decides whether to request desktop packaging.

## Animate-consistent UI, CPU1 and 16 presets (2026-12-04)

Owner asked (2026-12-04) for 16 fresh presets, Animate-consistent UI/navigation/
FX/global/diagnostic views (sequencers stay instrument-specific) and performance
and UI improvements. Chose factory-only presets, a fresh set of 16, and
authorized script edits, tests, SMK builds and offline packaging; no flashing,
no Git. No hardware CPU readings were available, so performance work is from
host profiling only.

Done: Animate screen layout ported into src/display.c (ui_* helpers: header,
rows with position bars, legend, footer); Shift overlay, numbered Home menu,
Animate-style preset browser/confirmation, four Global pages with Overload,
visualizer (Shift + Pad 16 / Home 16) using Animate's tlbx-display analyzer, the
TLBX-1 boot splash with this instrument's name, edited-sound `*`. CPU1 enabled
(AF_DUAL_CORE, default 1) with audio_worker.h copied from Animate's Melodee tree.
FMMI: CPU1 renders every other sounding voice (integer sums; split path
sample-identical in tests); per-voice loop uses locals; carrier phase multiplies
by 1/44100 (≤5 LSB vs previous engine, measured). Host: 2269 → 1750 ns per
8-voice block single-core; CPU1 halves voice work on hardware if it stays online.
16 presets (6 SEQ), host peaks −12 to −23 dBFS.

Validation: native tests (all presets load exactly through UI, preset 1 = startup
sound, CPU1-split equivalence, page/visualizer navigation, ≤64 display commands
in every view), inherited flash/updater tests, Node worklet test on the existing
WASM, host screen renders inspected. SMK build reproducible: raw 75,636 bytes,
SHA-256 `6601f4043058e26d96187019bd9a677a752dda024c42bc0a4d5a3c3aee3c31a9`.
Packaged (V016 2d98ce72…): fmmi-update.bin
`9457de5e60ee717791d2d9eb6bf45bddfe670fbb00e45eca6f750d39e44e4d76`, Pro .fwsc
`3b4e828e5a96f38fd7a942839d12f1f38a7fee6fad8ca4fe3059f0b4a81cecd4`, custom
`da764c5a11cb4b5f515ef62dfe3926202f48e87d54b19f3569250f88ef3223aa`.
WASM simulator NOT rebuilt (no Zig here); worklet guards the new visual exports.
Next: owner hardware check of CPU1 ONLINE/JOBS/TIMEOUTS, AUDIO %, LATE at
4 and 8 voices with FX, splash, visualizer and presets.

## Factory presets (2026-12-01, later; superseded by the 2026-12-04 bank)

Owner asked for presets, adding preset functionality where missing. Chosen
scope: compiled-in factory presets only, a mix of sound-only and sound + sequence;
no device saving. Added `src/presets.c/.h` (15 presets, 5 with sequences) and a
PATCH browser/confirmation in `src/runtime.c` following Animate's shared layout
(Home Pad 9; Pad 1/PATCH ask; Pad 1/PARA confirm; Pad 2/Left cancel). Loading
replaces sound, FX and mono/poly and releases voices; SEQ presets also replace
all eight lanes (pattern repeated over 128 steps) and tempo. Transport, Hold,
mask, master and voice limit are untouched. Levels balanced on the host:
peaks about −13 to −21 dBFS.

Owner authorized edits by script (no apply_patch tool available), tests, builds
and offline packaging; no flashing, no Git. Native tests (new: every preset loads
exactly through the UI, display command bound, confirm/cancel paths, bounded
output while playing chords + sequence) and inherited flash/updater tests passed.
SMK build reproducible: raw 62,508 bytes, SHA-256
`6ce1f4131e98f1bc0a5ec138effc779ac42b9b923ce8785009480cc3b5a184c6`. Packaged
with the official V016 input (2d98ce72…): fmmi-update.bin
`12565ff916bc76d42e7d6c543a2d9c68bd0a43c89fb74c5372c8abd26cba0915`, Pro .fwsc
`11579adbeff8311d48941c16e9f3ce7e1f125e874e2f34dbd86ba162f9defdd1`, custom
`bb619577d2147e4f3b35a7f2d4a18fc8b806f1cb0831d0f25f6c217551a68593`;
web/update-release.json now pins the new portable hash. **WASM simulator not
rebuilt** (Zig unavailable in this environment), so web/fmmi.wasm lacks presets
until `python3 tools/build.py wasm` is run. Hardware audition of presets pending.
The artifact table below describes the previous build.

Owner requested a separate single-engine FMMI firmware derived directly from
desktop synthesis. Created this self-contained child without changing the
working Animate/Void applications. The owner separately authorized FMMI tests,
SMK/WASM builds and offline packaging. No Git operations or device writes.

## Implementation

C transcription of desktop FMMI's two-operator FM, waveform polarity, phase
order, feedback, independent detuning, Hz/ratio mode, ADSR and tanh drive.
Sine/tanh tables and block coefficient work avoid per-sample transcendentals.
Fixed 1/16 pre-FX headroom, final ±0.75 bound; no overload voice shedding.
One shared pool of up to eight voices, default four/poly, with quietest/oldest
stealing at the selected limit. Note ownership distinguishes keyboard/MIDI and
eight sequencer lanes. Hold/sustain and note release control gates.

Common Home/PARA/FX/GLOBE navigation, Shift shortcuts, physical LEDs, ADSR
faders, envelope/modulation views, masked randomization and inherited effects.
Eight 128-step note lanes, live pad editing, browser project validation and
984-specific installer. Desktop independent loop lengths, per-lane voice pools,
step overrides, recording, arp/scale/chord, device saving and visualizer are not
implemented. Sound edits affect subsequent triggered voices. See docs/STATUS.md.

## Validation performed

- Native strict-warning build/tests passed waveform comparisons (four shapes),
  desktop-equation FM phase/index reference, tanh drive reference, exposed
  parameter bounds, eight voices, Hold/release, lanes, controls and randomization.
- Inherited synthetic flash tests passed protected ranges, identity/corruption,
  preflight, host-data changes and failed-write retry.
- SMK and Zig 0.13.0 WASM builds passed. Audio/FX/interrupt entry SRAM locations,
  flash size and RAM bounds audited by the build. Raw 58,808 bytes; resource
  arena 196,992 bytes remaining. CPU0 only; hardware utilization is unmeasured.
- Node worklet tests passed eight-note FX output bounds, full project round-trip,
  rejected-file preservation, navigation, LEDs and repeated randomization.
- Browser worklet started; inspected 240×240 sound display in Hz and Ratio modes,
  including decimal ratio values. Confirmed Play lit state. Knob automation
  required keyboard focus because the tool classified its decorative pseudo-
  element as covering the click target; focused ArrowUp updated the control.
- Offline package checks and wrapper round-trips passed. Browser updater verified
  the generated portable checksum without requesting MIDI or writing hardware.

Early reference test exposed accidental copied-table numeric changes during
identity substitution; restored exact source tables before successful checks.
FMMI drive now has its own actual tanh table rather than Void's rational curve.

## Current artifacts

Product SMK-37_984, version Fmmi 0.1. Generated outputs are ignored.

| Artifact | SHA-256 |
|---|---|
| fmmi-candidate.bin | 6f8a5bf121b3405fb96aa66cd742644da588416d77475a30e2174b214ce3b8d6 |
| fmmi-update.bin | 14e55e1dc3107abdf57c16d4657e38566c85ae6ec3dfb0039e92de66e7861f1e |
| Fmmi-SMK-37-Pro_984.fwsc | ba17687f9698736f5eef7ab20ee2950722ea8984c5388bf89e18851759361659 |
| Fmmi-SMK-37_984.fwsc | 4a5823c2515036c8e514714b0707770b0ea87503ba0cb7836182bab2448023a4 |

Server serves this child on 127.0.0.1:8797: /web/ simulator, /web/update.html
installer. Next: owner simulator/hardware audition, especially CPU/late buffers
with four/eight notes and effects. No hardware acceptance or desktop sound
identity is claimed. No separate child Git repository was initialized.
