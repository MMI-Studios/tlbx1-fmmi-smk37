/* SPDX-License-Identifier: GPL-3.0-only */
#ifndef FMMI_ENGINE_H
#define FMMI_ENGINE_H
#include <stdint.h>
enum {FE_CW,FE_FREQ,FE_CD,FE_MW,FE_MODE,FE_MOD,FE_MD,FE_INDEX,FE_FB,FE_DRIVE,FE_LEVEL,FE_A,FE_D,FE_S,FE_R,FE_PROB,FE_COUNT};
#define FE_RATE 44100
#define FE_VOICES 8
typedef struct {float car,mod,last,env,freq,target;unsigned stage,pos,owner,clock,down,locked;float p[FE_COUNT];} fe_voice;
typedef struct {float param[FE_COUNT],bend,glide;fe_voice v[FE_VOICES];unsigned clock,limit,poly;} fe_engine;
extern const float fe_defaults[FE_COUNT],fe_min[FE_COUNT],fe_max[FE_COUNT];
extern const char *const fe_labels[FE_COUNT];
void fe_init(fe_engine*);
int fe_set(fe_engine*,unsigned,float);
void fe_on(fe_engine*,unsigned,unsigned);
void fe_on_params(fe_engine*,unsigned,unsigned,const float*,unsigned);
void fe_owner_params(fe_engine*,unsigned,const float*,unsigned);
void fe_off(fe_engine*,unsigned);
void fe_release(fe_engine*);
void fe_render(fe_engine*,int32_t*,unsigned);
unsigned fe_count(const fe_engine*);
void fe_worker_hooks(int (*submit)(void (*)(void *),void *),int (*join)(void));
unsigned fe_worker_stats(unsigned);
float fe_note(unsigned);
float fe_wave(unsigned,float);
#endif
