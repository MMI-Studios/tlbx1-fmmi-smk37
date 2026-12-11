#!/usr/bin/env python3
"""FMMI factory banks 2-4 (Industrial, Ambient, Techno/Trance).

Writes src/genre_sequences.h and src/genre_presets.h from tools/genre_songs.py.
FMMI is a two-operator FM synth with eight sequencer lanes sharing one sound,
so each patch arranges up to three simultaneous lanes from the shared song:
chord stabs (two- or three-note voicings), a bass line, an arpeggio or a lead.
FM index is in Hz, so the same index is brighter on low notes; each sound is
tuned for the register its parts play in.

Run: python3 tools/genre_patches.py  (from fmmi-firmware)
"""
from pathlib import Path
import genre_songs as G

ROOT = Path(__file__).resolve().parents[1]
SINE, TRI, SAW, SQR = range(4)


def fm(name, parts, cw=SINE, cents=0, mw=SINE, ratio=1, mcents=0, index=400, fb=0, drive=0, level=1,
       adsr=(0, 30, 40, 20), fx=(0, 0, 0, 0, 100, 0, 0)):
    a, d, s, r = adsr
    params = [cw, 220, cents, mw, 1, ratio, mcents, index, fb, drive, level, a, d, s, r, 100]
    return dict(name=name, parts=parts, params=params, fx=fx)


# parts: (role, octave[, voices]) — comp voices: 3 triad, 2 shell (third + seventh)
D = [
 # ---- Industrial (E minor) ----
 fm('ANVIL STABS', [('comp', 4, 3)], SINE, 0, SQR, 3.5, 7, 900, .3, .15, 1.01, (0, 14, 0, 12), (14, 0, 20, 16, 100, 0, 0)),
 fm('RIVET GUN', [('bass', 2), ('comp', 4, 2)], SAW, 0, SINE, 1, 0, 520, .25, .2, 1.12, (0, 10, 30, 6), (10, 0, 18, 10, 100, 0, 0)),
 fm('GHOST BELLS', [('arp', 4)], SINE, 0, SINE, 3.5, 0, 700, 0, 0, .66, (0, 70, 0, 70), (0, 18, 34, 40, 100, 0, 0)),
 fm('ACID DRIP', [('comp', 5, 2)], SINE, 0, TRI, 7, 0, 1400, .2, .1, 1.50, (0, 22, 0, 28), (8, 0, 40, 22, 100, 0, 0)),
 fm('EXHAUST LEAD', [('lead', 4)], SAW, 0, SQR, .5, 0, 600, .4, .5, .82, (0, 40, 70, 14), (20, 0, 24, 18, 100, 0, 20)),
 fm('GEAR TEETH', [('arp', 4), ('bass', 2)], SQR, 0, SINE, 2, 0, 380, .1, .1, .71, (0, 16, 10, 10), (6, 0, 22, 10, 100, 0, 0)),
 fm('ARC CHOPS', [('comp', 4, 3)], SAW, 0, SINE, 1.41, 0, 650, .35, .25, 1.03, (0, 9, 0, 8), (22, 0, 18, 14, 100, 0, 0)),
 fm('CORRODED KEY', [('comp', 3, 3)], SINE, 0, SINE, 2.76, 0, 480, .15, .1, .53, (2, 60, 30, 50), (6, 24, 22, 34, 100, 0, 0)),
 fm('FOUNDRY BASS', [('bass', 2), ('comp', 4, 2)], SINE, 0, SINE, 1, 0, 820, .45, .3, .69, (0, 12, 50, 6), (16, 0, 10, 8, 100, 0, 0)),
 fm('RIVET BELLS', [('lead', 5), ('arp', 4)], SINE, 0, SINE, 5, 0, 900, 0, 0, .54, (0, 40, 0, 40), (0, 12, 36, 28, 100, 0, 0)),
 fm('SLAG ORGAN', [('comp', 3, 3)], SINE, 0, SINE, 2, 0, 260, .2, .2, .43, (10, 40, 100, 50), (10, 36, 8, 50, 100, 0, 0)),
 fm('VALVE HISS', [('arp', 4), ('bass', 2)], TRI, 0, SQR, 1.5, 9, 700, .5, .15, 1.08, (0, 12, 20, 10), (10, 0, 34, 20, 100, 0, 0)),
 fm('RELAY TICKS', [('comp', 5, 2), ('bass', 2)], SINE, 0, SQR, 6, 0, 1100, .3, .1, 1.50, (0, 12, 0, 12), (8, 0, 26, 14, 100, 0, 0)),
 fm('DUST ROLLER', [('bass', 2), ('lead', 4)], SAW, 0, SINE, 2, 0, 420, .2, .2, .82, (0, 18, 40, 10), (12, 0, 20, 16, 100, 0, 0)),
 fm('BURNT KEYS', [('comp', 4, 3)], SQR, 0, SINE, 3, 0, 520, .25, .15, .74, (0, 20, 10, 16), (16, 0, 32, 20, 100, 0, 0)),
 fm('SHIFT BRASS', [('comp', 4, 3)], SAW, 0, SINE, 1, 0, 420, .12, .15, .55, (8, 30, 90, 16), (8, 20, 26, 28, 100, 0, 0)),
 # ---- Ambient (D dorian) ----
 fm('MIST PIANO', [('comp', 4, 3)], SINE, 0, SINE, 1, 0, 260, 0, 0, .54, (0, 110, 20, 110), (0, 50, 18, 84, 100, 0, 0)),
 fm('GLACIER BELL', [('lead', 5), ('arp', 4)], SINE, 0, SINE, 3.5, 9, 600, 0, 0, .61, (0, 120, 0, 120), (0, 30, 34, 100, 100, 0, 0)),
 fm('TIDE MALLET', [('arp', 4)], SINE, 0, SINE, 4, 0, 380, 0, 0, .97, (0, 80, 0, 90), (0, 24, 30, 80, 100, 0, 0)),
 fm('REED ORGAN', [('comp', 3, 3)], TRI, 0, SINE, 2, 0, 180, 0, 0, .71, (40, 60, 110, 90), (0, 54, 10, 96, 100, 0, 0)),
 fm('ECLIPSE KEYS', [('comp', 4, 2), ('bass', 2)], SINE, 0, SINE, 1, 0, 300, .05, 0, .60, (2, 90, 40, 90), (0, 36, 26, 80, 100, 0, 0)),
 fm('PAPER CHIMES', [('arp', 5)], SINE, 0, SINE, 7, 0, 900, 0, 0, .88, (0, 100, 0, 110), (0, 40, 30, 100, 100, 0, 0)),
 fm('ORBIT HARP', [('arp', 4), ('bass', 2)], SINE, 0, TRI, 2, 0, 320, 0, 0, .84, (0, 70, 0, 80), (0, 30, 26, 88, 100, 0, 0)),
 fm('HORIZON PAD', [('comp', 3, 3)], SINE, 0, SINE, 1.002, 0, 140, .1, 0, .48, (90, 100, 120, 120), (0, 60, 0, 104, 100, 0, 0)),
 fm('CANOPY GLASS', [('arp', 5), ('lead', 4)], SINE, 0, SINE, 2.5, 0, 480, 0, 0, .76, (0, 60, 0, 70), (0, 34, 36, 92, 100, 0, 0)),
 fm('CHORALE FM', [('comp', 4, 3)], SINE, 0, TRI, 1, 7, 200, .05, 0, .44, (60, 80, 110, 110), (0, 50, 6, 104, 100, 0, 0)),
 fm('POOL DROPS', [('lead', 5)], SINE, 0, SINE, 1.5, 0, 520, 0, 0, 1.31, (0, 50, 0, 70), (0, 26, 38, 90, 100, 0, 0)),
 fm('VELVET KEYS', [('comp', 4, 2), ('lead', 5)], SINE, 0, SINE, 1, 0, 340, .05, .02, .68, (0, 100, 30, 100), (0, 44, 20, 86, 100, 0, 0)),
 fm('RAIN KALIMBA', [('arp', 4)], SINE, 0, SINE, 3, 0, 300, 0, 0, 1.32, (0, 50, 0, 60), (0, 20, 36, 84, 100, 0, 0)),
 fm('AURORA HARP', [('arp', 4), ('lead', 5)], TRI, 0, SINE, 2, 3, 280, 0, 0, .77, (0, 90, 0, 100), (0, 46, 30, 96, 100, 0, 0)),
 fm('BLOOM ORGAN', [('comp', 3, 3)], SINE, 0, SINE, .5, 0, 120, .1, 0, .51, (70, 110, 120, 120), (0, 40, 0, 110, 100, 0, 0)),
 fm('LAST BELLS', [('comp', 4, 2), ('lead', 5)], SINE, 0, SINE, 3.5, 0, 420, 0, 0, .58, (0, 110, 0, 115), (0, 36, 26, 100, 100, 0, 0)),
 # ---- Techno/Trance (A minor) ----
 fm('NEON STABS', [('comp', 4, 3)], SAW, 0, SINE, 1, 7, 360, .15, .1, 1.06, (0, 18, 20, 16), (0, 30, 30, 26, 100, 0, 0)),
 fm('HALO KEYS', [('arp', 4)], SINE, 0, SQR, 2, 0, 620, .2, .1, 1.38, (0, 12, 0, 14), (6, 0, 34, 16, 100, 0, 0)),
 fm('SUBWAY CHORD', [('comp', 4, 3)], SINE, 0, SINE, 1, 0, 520, .3, .2, .79, (0, 22, 0, 30), (0, 14, 44, 30, 100, 0, 0)),
 fm('ORBITAL BELL', [('arp', 4)], SINE, 0, SINE, 3.5, 0, 560, 0, 0, 1.13, (0, 30, 0, 30), (0, 16, 40, 30, 100, 0, 0)),
 fm('PLASMA SAW', [('comp', 4, 3)], SAW, 0, SAW, 1.005, 0, 160, .1, .05, .45, (2, 40, 90, 24), (0, 50, 22, 40, 100, 0, 0)),
 fm('GRID PLUCKS', [('arp', 4), ('bass', 2)], SINE, 0, SINE, 2, 0, 540, .1, .05, 1.25, (0, 14, 0, 16), (0, 16, 36, 24, 100, 0, 0)),
 fm('HYPER GATE', [('comp', 4, 3)], SAW, 0, SINE, 2, 0, 300, .1, .05, 1.04, (0, 10, 60, 8), (0, 34, 24, 28, 100, 0, 0)),
 fm('CHROME ARP', [('arp', 4)], SQR, 0, SINE, 1, 0, 340, .15, 0, 1.20, (0, 10, 0, 10), (0, 10, 36, 18, 100, 0, 0)),
 fm('DUB CHORD', [('comp', 4, 3)], SINE, 0, SINE, 1, 0, 300, .2, .1, .77, (0, 30, 10, 40), (0, 20, 56, 40, 100, 0, 0)),
 fm('ION PLUCK', [('arp', 4), ('bass', 2)], TRI, 0, SINE, 3, 0, 420, .1, 0, 1.50, (0, 20, 0, 18), (0, 20, 30, 24, 100, 0, 0)),
 fm('MIRAGE BELL', [('lead', 5), ('comp', 4, 2)], SINE, 0, SINE, 3.5, 7, 650, 0, 0, 1.08, (0, 40, 0, 40), (0, 24, 40, 34, 100, 0, 0)),
 fm('SKYLINE KEYS', [('comp', 4, 3)], SAW, 0, SINE, 1, 0, 280, .1, .05, .85, (0, 20, 50, 14), (0, 36, 30, 30, 100, 0, 0)),
 fm('DEEP KEYS', [('comp', 3, 3)], SINE, 0, SINE, 1, 0, 220, .05, 0, 1.02, (0, 50, 20, 50), (0, 20, 50, 36, 100, 0, 0)),
 fm('PHASE TONES', [('arp', 4), ('lead', 5)], SINE, 0, TRI, 1.5, 0, 460, .05, 0, 1.10, (0, 18, 0, 20), (0, 30, 34, 26, 100, 0, 0)),
 fm('DAWN BRASS', [('comp', 4, 3)], SAW, 0, SINE, 1, 0, 300, .1, .05, .48, (6, 40, 80, 30), (0, 34, 20, 46, 100, 0, 0)),
 fm('ASCENT BELLS', [('arp', 4), ('bass', 2)], SINE, 0, SINE, 4, 0, 600, 0, 0, .85, (0, 30, 0, 30), (0, 28, 32, 40, 100, 0, 0)),
]


def lanes_for(genre, song, parts):
    lanes = []
    for part in parts:
        role, octave = part[0], part[1]
        if role == 'comp':
            voices = part[2]
            ks = (0, 2, 4) if voices == 3 else (2, 6)
            comp_lanes = [[0] * 128 for _ in ks]
            for step, root, accent, hold in G.events(genre, song, 'comp', octave):
                for li, k in enumerate(ks):
                    comp_lanes[li][step] = G.degree_note(genre, root + k, octave) + 1
            lanes += comp_lanes
        else:
            lane = [0] * 128
            for step, note, accent, hold in G.events(genre, song, role, octave):
                lane[step] = note + 1
            lanes.append(lane)
    assert len(lanes) <= 8
    for s in range(128):
        assert sum(1 for l in lanes if l[s]) <= 3
    return lanes


def c_float(v):
    if float(v).is_integer():
        return str(int(v))
    return repr(round(float(v), 4)) + 'f'


def main():
    assert len(D) == 48 and len({d['name'] for d in D}) == 48
    seq = ['/* SPDX-License-Identifier: GPL-3.0-only',
           ' * Generated by tools/genre_patches.py from tools/genre_songs.py. Do not edit.',
           ' * Eight-bar arrangements, up to three simultaneous lanes. 0=rest, other bytes=MIDI note+1. */',
           'static const uint8_t genre_sequences[48][8][128]={']
    pre = ['/* SPDX-License-Identifier: GPL-3.0-only',
           ' * Generated by tools/genre_patches.py from tools/genre_songs.py. Do not edit.',
           ' * Rows 17-64 of fp_presets (factory banks 2-4); included inside its initializer. */']
    for i, d in enumerate(D):
        assert len(d['name']) <= 12, d['name']
        genre, slot = divmod(i, 16)
        song = G.SONGS[genre][slot]
        lanes = lanes_for(genre, song, d['parts'])
        flat = [any(l[s] for l in lanes) for s in range(128)]
        assert all(any(flat[p * 16:p * 16 + 16]) for p in range(8)), d['name']
        roles = '+'.join(p[0] for p in d['parts'])
        seq.append(f' /* {genre + 2}.{slot + 1:02d} {d["name"]} — {roles} */')
        body = []
        for li, lane in enumerate(lanes):
            cells = ','.join(f'[{s}]={v}' for s, v in enumerate(lane) if v)
            body.append(f'[{li}]={{{cells}}}')
        seq.append(' {' + ',\n  '.join(body) + '}' + (',' if i < 47 else ''))
        poly = 1 if len(lanes) > 1 else 0
        sep = ',' if i < 47 else ''
        pre.append(f' {{"{d["name"]}",{{{",".join(c_float(v) for v in d["params"])}}},'
                   f'{{{",".join(str(v) for v in d["fx"])}}},{poly},{G.TEMPOS[genre][slot]},128,genre_sequences[{i}]}}{sep}')
    seq.append('};')
    (ROOT / 'src/genre_sequences.h').write_text('\n'.join(seq) + '\n')
    (ROOT / 'src/genre_presets.h').write_text('\n'.join(pre) + '\n')
    for i, d in enumerate(D):
        print(f'{i // 16 + 2}.{i % 16 + 1:02d} {d["name"]:13s} {"+".join(p[0] for p in d["parts"])}')


if __name__ == '__main__':
    main()
