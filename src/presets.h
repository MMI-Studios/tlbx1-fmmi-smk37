/* SPDX-License-Identifier: GPL-3.0-only */
#ifndef FMMI_PRESETS_H
#define FMMI_PRESETS_H
#include <stdint.h>
#include "engine.h"
#include "effects.h"
/* Factory presets. A preset with a sequence replaces all eight lanes; its
 * pattern of `length` steps repeats across the 128-step loop.
 * Steps: 0 = rest, otherwise MIDI note + 1.
 */
typedef struct {
 const char *name;
 float param[FE_COUNT];
 int8_t fx[VF_FX_COUNT];
 uint8_t poly;
 uint16_t tempo;
 uint8_t length;
 const uint8_t (*seq)[128];
} fp_preset;
#define FP_COUNT 64u
extern const fp_preset fp_presets[FP_COUNT];
#endif
