/* SPDX-License-Identifier: GPL-3.0-only */
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include "runtime.h"
#include "presets.h"
static fe_engine e;
static int32_t audio[64];
static void tap(unsigned b){af_button(b,1,0);af_button(b,0,0);}
static void(*job_fn)(void*);static void*job_ctx;
static int sync_submit(void(*f)(void*),void*c){job_fn=f;job_ctx=c;return 1;}
static int sync_join(void){job_fn(job_ctx);return 1;}
static void bounded(void){for(unsigned i=0;i<64;i++)assert(audio[i]>=-24576&&audio[i]<=24576);}
#include "patch_banks_test.h"
#include "automation_test.h"
int main(void){patch_banks_test();automation_test();
 fe_init(&e);fe_render(&e,audio,32);for(unsigned i=0;i<64;i++)assert(!audio[i]);
 /* Feedback is a unitless 0..1 gain, including live edits and fine encoders. */
 assert(fe_max[FE_FB]==1);assert(fe_set(&e,FE_FB,.65f));
 fe_on(&e,60,60);assert(fe_set(&e,FE_FB,.125f));assert(e.v[0].p[FE_FB]==.125f);
 assert(!fe_set(&e,FE_FB,1.01f));assert(!fe_set(&e,FE_FB,-.01f));
 assert(!fe_set(&e,FE_FB,NAN));assert(!fe_set(&e,FE_FB,INFINITY));
 af_init();tap(AC_PARA);tap(AC_RIGHT);af_encoder(0,1);assert(fabsf(vf_get(FE_FB)-.01f)<1e-6f);
 af_button(AC_SHIFT,1,0);af_encoder(0,1);af_button(AC_SHIFT,0,0);assert(fabsf(vf_get(FE_FB)-.011f)<1e-6f);
 fe_init(&e);
 for(unsigned w=0;w<4;w++)for(unsigned i=0;i<1000;i++){float p=i/1000.f,expected=w==0?sinf(6.28318530718f*p):w==1?1-4*fabsf(p-.5f):w==2?2*p-1:p<.5f?1:-1;assert(fabsf(fe_wave(w,p)-expected)<.00003f);}
 /* Desktop equation comparison: phase advances before waveform, feedback uses
  * the previous raw carrier, FM index is Hz, not phase modulation. */
 fe_set(&e,FE_A,0);fe_set(&e,FE_D,0);fe_set(&e,FE_S,127);fe_set(&e,FE_INDEX,800);fe_set(&e,FE_MOD,220);fe_on(&e,60,60);
 float cp=0,mp=0,frequency=fe_note(60);double error=0,energy=0;
 for(unsigned b=0;b<64;b++){fe_render(&e,audio,32);for(unsigned k=0;k<32;k++){mp+=220.f/44100;if(mp>=1)mp-=1;float f=frequency+sinf(mp*6.28318530718f)*800;f=f<.1f?.1f:f>19845?19845:f;cp+=f/44100;if(cp>=1)cp-=1;float ref=sinf(cp*6.28318530718f)*1024;float diff=audio[k*2]-ref;error+=diff*diff;energy+=ref*ref;}bounded();}assert(error/energy<.0001);
 /* Drive follows desktop tanh, not the swarm's rational saturation curve. */
 fe_init(&e);fe_set(&e,FE_A,0);fe_set(&e,FE_D,0);fe_set(&e,FE_S,127);fe_set(&e,FE_INDEX,0);fe_set(&e,FE_DRIVE,.7f);fe_on(&e,60,60);cp=0;
 for(unsigned b=0;b<32;b++){fe_render(&e,audio,32);for(unsigned k=0;k<32;k++){cp+=frequency/44100;if(cp>=1)cp-=1;float ref=tanhf(sinf(cp*6.28318530718f)*15)*1024;assert(fabsf(ref-audio[k*2])<2);}}
 fe_init(&e);e.limit=8;for(unsigned i=0;i<8;i++)fe_on(&e,i,48+i);assert(fe_count(&e)==8);for(unsigned b=0;b<400;b++){fe_render(&e,audio,32);bounded();}fe_release(&e);for(unsigned b=0;b<3000;b++)fe_render(&e,audio,32);assert(!fe_count(&e));
 for(unsigned p=0;p<FE_COUNT;p++)for(unsigned end=0;end<2;end++){fe_init(&e);assert(fe_set(&e,p,end?fe_max[p]:fe_min[p]));fe_on(&e,1,100);for(unsigned b=0;b<200;b++){fe_render(&e,audio,32);bounded();}}
 af_init();assert(af_control_get(0)==V_HOME);af_key(60,100);af_key(64,100);af_key(67,100);assert(af_voice_count()==3);
 af_button(AC_SHIFT,1,0);tap(AC_REPEAT);af_button(AC_SHIFT,0,0);af_key(60,0);af_key(64,0);af_key(67,0);for(unsigned b=0;b<7000;b++)af_render_q15(audio,32);assert(af_voice_count()==3);
 af_button(AC_SHIFT,1,0);tap(AC_REPEAT);af_button(AC_SHIFT,0,0);for(unsigned b=0;b<3000;b++)af_render_q15(audio,32);assert(!af_voice_count());
 tap(AC_SEQ);af_pad(0,1);af_encoder(0,12);af_pad(0,0);assert(vf_step(0)==61);tap(AC_PLAY);assert(af_button_lights()&(1u<<16));assert(vf_set_step(128,65));af_render_q15(audio,32);assert(af_voice_count()==2);
 tap(AC_FX);assert(af_control_get(0)==V_FX);af_encoder(2,100);assert(vf_fx_get(2)==100);float a=vf_get(FE_A);af_fader(0,0);assert(vf_get(FE_A)==a);
 af_button(AC_SHIFT,1,0);tap(AC_ARP);float first=vf_get(FE_INDEX);tap(AC_ARP);assert(first!=vf_get(FE_INDEX));af_button(AC_SHIFT,0,0);
 /* Factory presets: PATCH browses without changing the sound; Pad 1 asks,
  * Pad 1 or PARA confirms, Pad 2 or Left cancels. Every preset loads exactly. */
 for(unsigned i=0;i<FP_COUNT;i++){const fp_preset*f=&fp_presets[i];af_init();vf_set_step(5,61);float before=vf_get(FE_INDEX);
  tap(AC_PATCH);assert(af_control_get(0)==9);af_patch_select(i);af_draw();assert(ac_display_count()<=64);assert(vf_get(FE_INDEX)==before);
  af_pad(0,1);af_pad(0,0);assert(af_control_get(0)==10);af_draw();assert(ac_display_count()<=64);
  if(i&1)tap(AC_PARA);else{af_pad(0,1);af_pad(0,0);}assert(af_control_get(0)==9);
  for(unsigned p=0;p<FE_COUNT;p++)assert(vf_get(p)==f->param[p]);
  for(unsigned k=0;k<VF_FX_COUNT;k++)assert(vf_fx_get(k)==f->fx[k]);
  assert(vf_setting(2)==f->poly);
  if(f->seq){assert(vf_setting(0)==f->tempo);for(unsigned l=0;l<8;l++){for(unsigned s=0;s<128;s++)assert(vf_step(l*128+s)==f->seq[l][s%f->length]);}}
  else{assert(vf_step(0)>0&&vf_step(5)==0);assert(vf_setting(0)==120);}
  af_key(60,100);af_key(64,100);af_key(67,100);tap(AC_PLAY);for(unsigned b=0;b<2000;b++){af_render_q15(audio,32);bounded();}tap(AC_PLAY);af_release();}
 af_init();tap(AC_PATCH);tap(AC_RIGHT);tap(AC_PATCH);assert(af_control_get(0)==10);tap(AC_LEFT);assert(af_control_get(0)==9&&vf_get(FE_LEVEL)==fp_presets[0].param[FE_LEVEL]);
 af_pad(1,1);af_pad(1,0);assert(af_control_get(0)==V_HOME);af_pad(8,1);af_pad(8,0);assert(af_control_get(0)==9);tap(AC_LEFT);af_pad(0,1);af_pad(0,0);af_pad(1,1);af_pad(1,0);assert(af_control_get(0)==9&&vf_get(FE_LEVEL)==fp_presets[0].param[FE_LEVEL]);
 /* CPU1 voice split (synchronous stand-in for the mailbox) is sample-identical. */
 {static fe_engine x,y;fe_init(&x);fe_init(&y);x.limit=y.limit=8;for(unsigned i=0;i<7;i++){fe_on(&x,i,40+i*5);fe_on(&y,i,40+i*5);}int32_t ax[64],ay[64];
  for(unsigned b=0;b<2000;b++){fe_worker_hooks(0,0);fe_render(&x,ax,32);fe_worker_hooks(sync_submit,sync_join);fe_render(&y,ay,32);for(unsigned k=0;k<64;k++)assert(ax[k]==ay[k]);if(b==900)for(unsigned i=0;i<7;i+=2){fe_off(&x,i);fe_off(&y,i);}}
  assert(fe_worker_stats(0)>0);fe_worker_hooks(0,0);}
 /* Preset 1 is the startup sound; Animate-style navigation: four Global pages
  * (Left from Audio reaches Overload), Shift + Pad 16 / Home Pad 16 visualizer,
  * and every view draws within the 64-command display list. */
 af_init();for(unsigned p=0;p<FE_COUNT;p++)assert(vf_get(p)==fp_presets[0].param[p]);
 tap(AC_GLOBE);tap(AC_LEFT);assert(af_control_get(6)==5);af_draw();assert(ac_display_count()<=64);tap(AC_RIGHT);assert(af_control_get(6)==0);tap(AC_GLOBE);
 af_button(AC_SHIFT,1,0);af_pad(15,1);af_pad(15,0);af_button(AC_SHIFT,0,0);assert(af_control_get(0)==AC_VIEW_VIS);tap(AC_RIGHT);af_draw();assert(ac_display_count()<=64);
 af_button(AC_SHIFT,1,0);af_draw();assert(ac_display_count()<=64);tap(AC_GLOBE);af_button(AC_SHIFT,0,0);assert(af_control_get(0)==V_HOME);af_pad(15,1);af_pad(15,0);assert(af_control_get(0)==AC_VIEW_VIS);
 {static const unsigned buttons[]={AC_PARA,AC_FX,AC_SEQ,AC_GLOBE,AC_PATCH};for(unsigned i=0;i<5;i++){af_button(AC_SHIFT,1,0);tap(AC_GLOBE);af_button(AC_SHIFT,0,0);tap(buttons[i]);for(unsigned r=0;r<4;r++){af_draw();assert(ac_display_count()<=64);tap(AC_RIGHT);}}
  for(unsigned p=1;p<16;p++){af_button(AC_SHIFT,1,0);af_pad(p,1);af_pad(p,0);af_button(AC_SHIFT,0,0);af_draw();assert(ac_display_count()<=64);}}
 af_draw();assert(ac_display_count()<=64);assert(!vf_set_step(1024,1));assert(!vf_set_setting(5,9));
 /* Global MIDI page (Overload moves to page 5): send channel, MIDI CLOCK, TRANSPORT. */
 {static int32_t q[64];af_midi(0xFC,0,0);tap(AC_GLOBE);tap(AC_LEFT);assert(af_control_get(6)==5);tap(AC_LEFT);assert(af_control_get(6)==4);af_draw();assert(ac_display_count()>11&&ac_display_count()<=64);tap(AC_LEFT);assert(af_control_get(6)==3);af_draw();assert(ac_display_count()<=64);
  assert(af_midi_channel()==0);af_encoder(0,20);assert(af_midi_channel()==15);af_encoder(0,-3);assert(af_midi_channel()==12);af_encoder(0,-20);assert(af_midi_channel()==0);
  if(af_control_get(4))tap(AC_PLAY);
  af_midi(0xFA,0,0);assert(af_control_get(4)==0);                                   /* transport off: Start ignored */
  af_encoder(2,1);af_midi(0xFA,0,0);assert(af_control_get(4)==1&&af_control_get(5)==0);af_midi(0xFC,0,0);assert(af_control_get(4)==0);
  af_encoder(1,1);af_draw();assert(ac_display_count()<=64);                          /* MIDI CLOCK: MIDI IN */
  af_midi(0xFA,0,0);for(unsigned b=0;b<3000;b++)af_render_q15(q,32);assert(af_control_get(4)==1&&af_control_get(5)==0); /* waits for clock */
  af_midi(0xF8,0,0);for(unsigned b=0;b<29;b++)af_render_q15(q,32);assert(af_control_get(5)==0);
  for(unsigned t=0;t<5;t++){af_midi(0xF8,0,0);for(unsigned b=0;b<29;b++)af_render_q15(q,32);}assert(af_control_get(5)==0);
  af_midi(0xF8,0,0);for(unsigned b=0;b<29;b++)af_render_q15(q,32);assert(af_control_get(5)==1);
  for(unsigned t=0;t<24;t++){af_midi(0xF8,0,0);for(unsigned b=0;b<29;b++)af_render_q15(q,32);}
  assert(af_control_get(5)==5);assert(vf_setting(0)>=118&&vf_setting(0)<=120);       /* 928-sample ticks: about 119 BPM */
  af_midi(0xFC,0,0);assert(af_control_get(4)==0);af_midi(0xFB,0,0);assert(af_control_get(4)==1&&af_control_get(5)==5);
  af_midi(0xF8,0,0);for(unsigned b=0;b<29;b++)af_render_q15(q,32);assert(af_control_get(5)==5);
  af_midi(0xFC,0,0);af_encoder(1,-1);af_encoder(2,-1);vf_set_setting(0,120);tap(AC_GLOBE);}
 /* Live parameter edits reach sounding voices (held note), but not their pitch. */
 {fe_engine x;fe_init(&x);fe_on(&x,1,60);fe_render(&x,audio,32);float pitch=x.v[0].p[FE_FREQ];
  float idx=x.v[0].p[FE_INDEX]==fe_max[FE_INDEX]?fe_min[FE_INDEX]:fe_max[FE_INDEX];assert(fe_set(&x,FE_INDEX,idx)&&x.v[0].p[FE_INDEX]==idx);
  assert(fe_set(&x,FE_FREQ,fe_min[FE_FREQ])&&x.v[0].p[FE_FREQ]==pitch);
  assert(fe_set(&x,FE_LEVEL,fe_min[FE_LEVEL])&&x.v[0].p[FE_LEVEL]==fe_min[FE_LEVEL]);fe_render(&x,audio,32);
  if(fe_min[FE_LEVEL]==0)for(unsigned i=0;i<64;i++)assert(!audio[i]);
  fe_off(&x,1);for(unsigned b=0;b<10000&&fe_count(&x);b++)fe_render(&x,audio,32);}
 puts("FMMI waveform/FM reference, bounds, polyphony, Hold, lanes, controls and randomization passed");
}
