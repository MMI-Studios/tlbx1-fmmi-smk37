# TLBX FMMI for SMK-37 Pro

![Static Badge](https://img.shields.io/badge/Version-0.1.0-orange)

See [CHANGELOG.md](CHANGELOG.md) for consolidated changes and current MIDI/updater limitations.

A standalone two-operator FM instrument, ported from TLBX's desktop FMMI
equations to C on the working SMK audio/USB/scanner platform.

- Four carrier/modulator waveforms: sine, triangle, saw, square.
- Hz/ratio modulation, independent detuning, index, feedback and tanh drive.
- Amplitude ADSR on four faders; mono/poly, keyboard/MIDI and latched Hold.
- Eight 128-step note lanes, live pad editing and parameter randomization masks.
- Shared Animate/Void navigation, LEDs and distortion/chorus/delay/reverb FX.
- Shared C hardware-layout simulator and validated browser project export/import.
- Dedicated SMK-37_984 packages and browser updater.

This candidate has not been tested on hardware. It uses a shared 1–8 voice
budget (default four), rather than the desktop's eight voices per lane. It is
not a bit-identical desktop build. Read [status](docs/STATUS.md) and
[controls](docs/CONTROLS.md) for the exact scope.

## Build

This directory has its own Git repository. See [repository boundaries](docs/REPOSITORY.md)
for local dependencies, ignored outputs and parent/submodule setup.

Use Linux/WSL, Python 3, a native C compiler, Node.js, Zig 0.13.0 and the JieLi
pi32v2 Linux toolchain. Compiler binaries are external prerequisites; source
dependencies live in this directory.

```sh
python3 tools/build.py test
ZIG=/absolute/path/to/zig python3 tools/build.py wasm
node tests/worklet_test.mjs
JIELI_TOOLCHAIN=/absolute/path/to/toolchain python3 tools/build.py smk
node tools/package.mjs --stock '/absolute/path/to/SMK-37 Pro_016.fwsc'
```

The toolchain path contains pi32v2/ and common/. Official V016 is user-supplied;
see [stock input](assets/stock/README.md). Build/package commands do not flash.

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
