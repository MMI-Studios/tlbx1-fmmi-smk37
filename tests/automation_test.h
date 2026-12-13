/* SPDX-License-Identifier: GPL-3.0-only */
#include "automation.h"
static void automation_test(void){
 fa_reset();assert(fa_set(0,FE_FB,.647f,1));assert(fabsf(fa_get(0,FE_FB)-.647f)<.00002f);
 assert(!fa_set(1024,FE_FB,.2f,1)&&!fa_set(0,FE_FB,NAN,1)&&!fa_set(0,FE_FREQ,440,1));
 assert(!fa_set(0,FE_MODE,.5f,1));assert(fa_set(1023,FE_MOD,1.234f,1));assert(fabsf(fa_get(1023,FE_MOD)-1.234f)<.001f);
 /* Locked voices and released tails retain their own values across base edits
  * and later note triggers on the same lane. */
 fe_engine x;fe_init(&x);x.poly=1;x.limit=8;float p[FE_COUNT];fa_values(0,x.param,p);
 fe_on_params(&x,256,60,p,fa_mask(0));fe_on(&x,257,64);
 assert(fabsf(x.v[0].p[FE_FB]-.647f)<.00002f);
 fe_set(&x,FE_FB,.1f);assert(x.v[1].p[FE_FB]==.1f&&x.v[0].p[FE_FB]>.64f);
 fe_off(&x,256);fa_set(0,FE_FB,.3f,1);fa_values(0,x.param,p);
 fe_on_params(&x,256,67,p,fa_mask(0));fe_owner_params(&x,256,p,fa_mask(0));
 assert(x.v[0].p[FE_FB]>.64f&&x.v[2].p[FE_FB]<.31f&&x.v[1].p[FE_FB]==.1f);
 /* Recording writes only the selected lane and keeps base patch untouched. */
 af_init();vf_set_step(0,61);vf_set_step(1,63);vf_set_step(128,65);
 tap(AC_REC);assert(af_control_get(8)&&af_button_lights()&(1u<<17));
 tap(AC_PLAY);af_render_q15(audio,32);float base=vf_get(FE_FB);
 assert(vf_edit_param(FE_FB,.33f));assert(vf_get(FE_FB)==base&&vf_lock_mask(0)&(1u<<FE_FB));
 while(af_control_get(5)==0)af_render_q15(audio,32);
 af_render_q15(audio,32);assert(vf_lock_mask(1)&(1u<<FE_FB));assert(!vf_lock_mask(128));
 tap(AC_REC);assert(!af_control_get(8));while(af_control_get(5)==1)af_render_q15(audio,32);
 af_render_q15(audio,32);assert(!vf_lock_mask(2));tap(AC_PLAY);
 /* Holding/editing a pad must not delete its note. Tap still toggles. */
 tap(AC_SEQ);unsigned n=vf_step(0);af_pad(0,1);af_encoder(2,1);af_fader(3,42);af_pad(0,0);
 assert(vf_step(0)==n&&vf_lock_mask(0)&(1u<<FE_R));af_pad(0,1);af_draw();assert(ac_display_count()<=64);af_encoder(4,-1);af_pad(0,0);assert(!vf_lock_mask(0)&&vf_step(0)==n);
 af_pad(0,1);af_pad(0,0);assert(!vf_step(0));
 /* Every revised factory arrangement carries locks and notes; loading disarms. */
 for(unsigned i=0;i<64;i++){assert(af_patch_load(i));unsigned count=0;for(unsigned s=0;s<1024;s++)count+=vf_lock_mask(s)!=0;assert(count>8&&!af_control_get(8));}
 /* External clock records the same quantized positions, not elapsed wall time. */
 af_init();tap(AC_GLOBE);tap(AC_RIGHT);tap(AC_RIGHT);tap(AC_RIGHT);
 af_encoder(1,1);af_encoder(2,1);vf_set_step(0,61);vf_set_step(1,63);
 tap(AC_REC);af_midi(0xFA,0,0);af_midi(0xF8,0,0);af_render_q15(audio,32);
 assert(vf_edit_param(FE_FB,.2f));for(unsigned t=0;t<6;t++)af_midi(0xF8,0,0);
 af_render_q15(audio,32);assert(af_control_get(5)==1&&vf_lock_mask(1)&(1u<<FE_FB));
 af_midi(0xFC,0,0);assert(!af_control_get(4));af_encoder(1,-1);af_encoder(2,-1);
 af_init();
}
