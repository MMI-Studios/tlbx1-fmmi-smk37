/* SPDX-License-Identifier: GPL-3.0-only */
#ifndef FMMI_AUTOMATION_H
#define FMMI_AUTOMATION_H
#include "engine.h"
void fa_reset(void);
unsigned fa_mask(unsigned step);
float fa_get(unsigned step,unsigned param);
int fa_set(unsigned step,unsigned param,float value,int enabled);
void fa_values(unsigned step,const float *base,float *out);
#endif
