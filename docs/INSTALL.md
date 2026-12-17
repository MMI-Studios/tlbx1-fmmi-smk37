# Installing FMMI 984

## Candidate 2026-12-16: BUILD 3, USB MIDI to the computer

USB-MIDI moves from endpoint 1 to bulk endpoint 4 (0x84 / 0x04), the layout M-VAVE's
stock firmware uses: on endpoint 1 nothing the keyboard sent ever reached the
computer (see
[Animate USB MIDI investigation](https://github.com/MMI-Studios/tlbx1-animate-smk37/blob/9dffe1b176f1a22e2e00da14377b0fd5c2a80dfe/docs/USB_MIDI_OUT_INVESTIGATION.md)).
Same `usb.c` change as SynDRM BUILD 8, which passed the owner's hardware check (MIDI into
a DAW, Connect and check, saved-data backup and restore, with USB audio on). USB audio
stays on endpoints 2 and 3; bcdDevice 3.07. The RAM updater is unchanged
(`smk37-loader.bin` `13678958…`). This updater page also accepts a keyboard running
SynDRM now. About → BUILD 3. Reproducible; all tests pass. Not yet tested on hardware.

| File | SHA-256 |
| --- | --- |
| `fmmi-candidate.bin` (152,184 bytes) | `eebf515b552c5e00c75d8a9f9feacacf8cd251f2aa36fc8d9fa592e821d28140` |
| `fmmi-update.bin` | `09cee61bc3767a947f0299d5eb07a766dc05f6cc98ff7c640b12d4ccd0a0fbed` |
| `Fmmi-SMK-37-Pro_984.fwsc` | `40400f358dafa73d44be90192bc578073aca86ecf541d90c834f9a384b419546` |
| `Fmmi-SMK-37_984.fwsc` | `970cd87846fb8748da0e1e3f76dde5aa66ec8e80e675a72e0b232f6eb95759de` |

## Candidate 2026-12-09e: About page "BUILD 1" and website

About page: build number on its own line below the version (BUILD 1), website
**tlbx.mmistudios.io**. Supersedes 2026-12-09d. Reproducible; tests pass. Not
tested on hardware.

| File | SHA-256 |
| --- | --- |
| `fmmi-candidate.bin` (77988 bytes) | `d17f74190baa5e789bd9301b2de12fa2adea1673d0c6a68b5e1d858a031ed196` |
| `fmmi-update.bin` | `fb3f7f1facd87c92ba0165b5eb0c00efd6c5698d83a180ba2fb653cc8a0a31ae` |
| `Fmmi-SMK-37-Pro_984.fwsc` | `ee0a0f10cb559031ec75ac2117e99f0ebf9098a71f2bd0aa023196ebfa82bc10` |
| `Fmmi-SMK-37_984.fwsc` | `ccaf7900537a62f77095e291bb26e5941fc2f258f63c786308966d15e0366709` |

## Candidate 2026-12-09d: Global About page

Global gains a read-only **About** page just before Overload (Overload stays Left
once from Audio; About is Left twice): name, version, firmware ID, MMI Studios /
Richard Bakos, Melodee credits, GPL-3.0, tlbx.mmistudios.io. Includes every
earlier change. Reproducible; tests pass (About drawn within the command budget).
Not tested on hardware.

| File | SHA-256 |
| --- | --- |
| `fmmi-candidate.bin` (77988 bytes) | `bd279c2305944ca59d753ba4a32e307e42ba5bd4a07c86e18cab170a20b7a67d` |
| `fmmi-update.bin` | `f2b2db82339097e899360aa4027583b1a11bd1854fec839d042ba87921031b2a` |
| `Fmmi-SMK-37-Pro_984.fwsc` | `4959e99d9c7e23e1649e3266e2d014700fa2a6e0fbcfcd9c62ba3a5de2d8c32c` |
| `Fmmi-SMK-37_984.fwsc` | `e8cdfc5116cf429c1ba0f66017bcfe16c6311b64366af02746246788ec593429` |

## Candidate 2026-12-09c: USB names "TLBX-1 FMMI SMK37"

Windows, DAWs and the updater now show **TLBX-1 FMMI SMK37** (audio: **TLBX-1 FMMI SMK37 Out** /
**In**; updater mode: **TLBX-1 FMMI SMK37 Update**), manufacturer **MMI Studios**,
instead of Melodee. USB IDs unchanged (shared by all four firmwares), so remove
old Melodee / other TLBX-1 entries in Device Manager if Windows keeps an old
name. The updater accepts all four TLBX-1 names, Melodee and SMK-37. Includes live parameter edits.
Includes the MIDI page. Reproducible; tests pass. Not tested on hardware.

| File | SHA-256 |
| --- | --- |
| `fmmi-candidate.bin` (77668 bytes) | `d2dcacbb00b5845cf22b836ab62993749b9e994c2e096a5bd2615512ac6dae37` |
| `fmmi-update.bin` | `19ad57b38b03c5c2b52705ff488d715c5021603b0d787a7b3cf0ad6e4d3cb451` |
| `Fmmi-SMK-37-Pro_984.fwsc` | `25bdf0473660c7add07c50dc3e3ae05c21f8f10b4d065bf5427fb18cded47f88` |
| `Fmmi-SMK-37_984.fwsc` | `84d8a7287f3b9d15db72c2d8d9e35d8ee73775532ad80a95d84f15a0174e0bd0` |

## Candidate 2026-12-09b: live parameter edits

Owner report: parameter changes were only heard on the next note (or after
restarting the sequence). Cause: each voice copied all parameters at note-on.
Now `fe_set` also updates every sounding voice (held notes and sequenced lanes),
except the per-note pitch, so knob, fader, randomize and preset changes are heard
within one 32-frame block (about 0.7 ms). Includes the MIDI page from 2026-12-09.
Reproducible; native tests pass incl. a live-edit test. Not tested on hardware.

| File | SHA-256 |
| --- | --- |
| `fmmi-candidate.bin` (77588 bytes) | `fa0a0ffeae2a1013328fddd16e52dee7dc48c3727ea14af73f224d93fbc702cc` |
| `fmmi-update.bin` | `468e653a83c9d976b4ecff759fe65e4319e6117328a6b58fc45d0a6f007f7f8c` |
| `Fmmi-SMK-37-Pro_984.fwsc` | `afbf1c42b7c98a7355cc150a9a52764326488cd24db6d442394a63e1780ebc1e` |
| `Fmmi-SMK-37_984.fwsc` | `0b152e199e0c6422f2908443d86f6406949f7e804cfd4fbb4e92a1e06fa2672b` |

## Candidate 2026-12-09: MIDI page (channel, clock, transport) and USB MIDI out

Ported from Animate BUILD 5 (hardware-confirmed there): Global **MIDI** page with
MIDI CHANNEL, MIDI CLOCK (INT / MIDI IN) and TRANSPORT (OFF / ON); incoming USB
clock steps the sequencer and sets TEMPO; Start / Continue / Stop drive it. Keys,
wheels and sustain are queued as USB MIDI out (still not received by hosts; open
USB issue). Settings not saved (no device-settings storage in this firmware).
Reproducible; native tests pass incl. a sync test. Not tested on hardware.

| File | SHA-256 |
| --- | --- |
| `fmmi-candidate.bin` (77332 bytes) | `eb15b6a1c000836b50859b93479be9967821948e089663d3098902dae80e87f8` |
| `fmmi-update.bin` | `f5793dac8c69fbd49286bcaa842f2129ec13b8ff9cb2941dc1abdd7c56d5fc04` |
| `Fmmi-SMK-37-Pro_984.fwsc` | `8e630242e5af4d2140d975ac35e64e333a405dbd0e1f8a530157fd41afb567e7` |
| `Fmmi-SMK-37_984.fwsc` | `b559604c7c1b4b2470f8a32962db2d5b884ec76b32c94a2961674da07ae8ff0e` |

This replaces the running instrument, not an additional engine selection.
Save any runtime sound first. The FMMI candidate needs hardware acceptance.

1. Serve this project root on port 8797 using the README command.
2. Open http://127.0.0.1:8797/web/update.html in Chrome/Edge.
3. Choose `build/smk/fmmi-update.bin`; wait for checksum verification.
4. Close other MIDI/updater applications (one browser window only).
5. Tick the saved-state confirmation and click Start device updater: the page
   finds the SMK output (Melodee, TLBX-1 Animate SMK37 or SMK-37) itself,
   switches to the built-in updater (sound stops) and waits for its identity.
   Several outputs → choose under Other options. Connect and check (diagnostic)
   is kept there too.
6. Then Install / resume Fmmi 984. Keep power/USB connected
   through programming, readback verification and restart.
7. Begin with low external monitoring level. Check docs/STATUS.md's hardware pass.

The raw `fmmi-candidate.bin` is not an installer. Official M-UPGRADE wrappers:
`Fmmi-SMK-37-Pro_984.fwsc` for stock Pro identity,
`Fmmi-SMK-37_984.fwsc` for custom identity.

Switch back with the appropriate firmware's own updater and matching package.
Programming interruptions may require hardware recovery. Build/packaging does
not access MIDI; no device installation is performed by those commands.
