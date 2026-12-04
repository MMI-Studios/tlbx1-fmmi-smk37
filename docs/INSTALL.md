# Installing FMMI 984

This replaces the running instrument, not an additional engine selection.
Save any runtime sound first. The FMMI candidate needs hardware acceptance.

1. Serve this project root on port 8797 using the README command.
2. Open http://127.0.0.1:8797/web/update.html in Chrome/Edge.
3. Choose `build/smk/fmmi-update.bin`; wait for checksum verification.
4. Close other MIDI/updater applications, then Connect and check.
5. If needed, Refresh MIDI ports, select the SMK/Melodee output and explicitly
   Start device updater.
6. Confirm replacement, then Install / resume Fmmi 984. Keep power/USB connected
   through programming, readback verification and restart.
7. Begin with low external monitoring level. Check docs/STATUS.md's hardware pass.

The raw `fmmi-candidate.bin` is not an installer. Official M-UPGRADE wrappers:
`Fmmi-SMK-37-Pro_984.fwsc` for stock Pro identity,
`Fmmi-SMK-37_984.fwsc` for custom identity.

Switch back with the appropriate firmware's own updater and matching package.
Programming interruptions may require hardware recovery. Build/packaging does
not access MIDI; no device installation is performed by those commands.
