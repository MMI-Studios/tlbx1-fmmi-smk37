# TLBX FMMI for SMK-37 Pro

![Static Badge](https://img.shields.io/badge/Version-0.4.1-orange)

## Switching SMK instruments

All seven instruments share one hardware bank. Compatible updates preserve it. Before switching or migrating, use **Back up saved data** with the original firmware running. A `-complete-` file includes all persistent user audio for Animate, SynDRM, HexR or Tape-Deck. Other instruments save patches and settings only. Unsaved edits, live Tape-Deck recordings and browser projects are excluded. Confirming a switch erases previous banks, settings and user audio.

Use the [updater](web/update.html) with one keyboard connected. After restart, use **Finish storage setup** if needed. Restore a matching backup with the updated browser and firmware. The updater checks the file and restores the bank, then restores and verifies audio in the original slots. Empty slots in a complete backup clear the corresponding overrides. Older patch-only files leave audio untouched. If interrupted, keep the file and retry the full restore. Restart to reload settings.

## Granulator and G8

Press **Shift + FX** for G8 or **FX → Right → Right** for Granulator. K1 enables each device. Play a chord, turn up K2 for more grains and use K8 to freeze the capture. See [controls](docs/CONTROLS.md#granulator-and-g8). Both devices start bypassed on factory sounds and older user sounds. User patches and browser projects retain the gate pattern, FX routing and Granulator controls. Browser projects also retain the grain budget. Captured audio is temporary. Back up banks before updating because older firmware cannot read sounds saved in the extended format.

## GitHub firmware releases

Set the Actions variable `SMK37_V016_URL` to a direct public HTTPS download of the [official V016 input](assets/stock/README.md). Use a URL without credentials because pull requests can read it. The workflow verifies the stock hash and requires the JieLi 20260730.1 tools on GitHub-hosted Linux.

Set `package.json` to X.Y.Z and target `release/X.Y.Z`. PRs build the proposed merge and retain the portable update and checksum as Actions artifacts. After merging, push tag `vX.Y.Z` at the release commit. Branch pushes with a matching tag and tag pushes publish `TLBX-FMMI-SMK37-Firmware-X.Y.Z.bin` and its SHA-256 file to the GitHub Release. Different existing assets are never overwritten. The raw candidate and stock file are excluded.

See [CHANGELOG.md](CHANGELOG.md) for consolidated changes and current MIDI/updater limitations.

A standalone two-operator FM instrument, ported from TLBX's desktop FMMI equations to C on the working SMK audio/USB/scanner platform.

- Four carrier/modulator waveforms: sine, triangle, saw, square.
- Hz/ratio modulation, independent detuning, index, feedback and tanh drive.
- Amplitude ADSR on four faders; mono/poly, keyboard/MIDI and latched Hold.
- Eight 128-step note lanes, live pad editing and parameter randomization masks.
- Per-step synth locks and selected-lane knob/fader motion recording; see [Automation](docs/AUTOMATION.md) for controls and save behavior.
- Shared Animate/Void navigation, LEDs and distortion/chorus/delay/reverb FX.
- Shared C hardware-layout simulator and validated browser project export/import.
- Dedicated SMK-37_984 packages and browser updater.

This candidate has not been tested on hardware. It uses a shared 1–8 voice budget (default four), rather than the desktop's eight voices per lane. It is not a bit-identical desktop build. Read [status](docs/STATUS.md) and [controls](docs/CONTROLS.md) for the exact scope.

## Build

This directory has its own Git repository. See [repository boundaries](docs/REPOSITORY.md) for local dependencies, ignored outputs and parent/submodule setup.

Use Linux/WSL, Python 3, a native C compiler, Node.js, Zig 0.13.0 and the JieLi pi32v2 Linux toolchain. Compiler binaries are external prerequisites; source dependencies live in this directory.

```sh
python3 tools/build.py test
ZIG=/absolute/path/to/zig python3 tools/build.py wasm
node tests/worklet_test.mjs
JIELI_TOOLCHAIN=/absolute/path/to/toolchain python3 tools/build.py smk
node tools/package.mjs --stock '/absolute/path/to/SMK-37 Pro_016.fwsc'
```

The toolchain path contains pi32v2/ and common/. Official V016 is user-supplied; see [stock input](assets/stock/README.md). Build/package commands do not flash.

## Simulator and installer

Run from this directory:

```powershell
python -m http.server 8797 --bind 127.0.0.1
```

Simulator: <http://127.0.0.1:8797/web/> — click Enable audio.
Updater: <http://127.0.0.1:8797/web/update.html>.
Select `build/smk/fmmi-update.bin`, not the raw application.
See [installation](docs/INSTALL.md).

GPL-3.0-only. See [attribution](LICENSING.md).


## Patch banks and saving

PATCH (or Home Pad 9) opens the selected bank without changing sound. Pad 1 loads, Pad 2 returns Home, Pad 3 saves, and Pad 4 selects a bank. On the bank screen, Pads 1–4 select Factory 1–4 and Pads 9–12 select User 1–4. Each bank has 16 patches. Left/Right or K1 moves within that bank and stops at its first/last patch. Pad 1 or PARA confirms a load/save; Pad 2 or Left cancels.

Factory banks are read-only: Save from a factory bank opens user-bank selection. Choose a user bank, choose a destination patch, then press Pad 3 and confirm. Bank 1 preserves the original base sounds. All 64 factory arrangements now include step modulation, and the first ten sounds gained sequences. Bank 2 is Industrial, Bank 3 Ambient and Bank 4 Techno/Trance: 16 sounds each, each with an eight-bar, 128-step sequence. Factory loads replace sound, sequence, automation and tempo after warning; transport stays as it was. See [the factory bank guide](docs/FACTORY_BANKS.md).

User patches store sound parameters, all seven FX settings and randomization masks. FMMI additionally stores mono/poly mode and voice limit. User sound loading preserves sequencer notes, tempo, transport, master level and performance gates. Storage failure or an empty/corrupt patch leaves the current sound unchanged. A save is reported successful only after storage commits.

Browser user banks use engine-specific IndexedDB and remain separate from device banks. Export project still saves the complete browser project, including its sequence. Normal Save cannot erase another instrument’s bank.

## Release version

Run `npm run version:sync` to increment the patch version or
`npm run version:sync -- X.Y.Z` to set a specific version. The command
updates package.json, the README badge and, inside the TLBX-1 workspace,
the expected docs release version. Run `npm run version:sync -- --check`
to check these values without changing them.

The hardware and WASM builds read package.json for **GLOBE → About**.
Rebuild both after a version change, then package the firmware and refresh
the docs snapshot. The hosted installer checks the downloaded version.
Use matching `release/X.Y.Z` and `vX.Y.Z` refs for release builds.
