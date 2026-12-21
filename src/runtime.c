/* SPDX-License-Identifier: GPL-3.0-only
 * af_ names are the retained board ABI, not an Animate synthesis dependency.
 */
#include "runtime.h"
#ifndef TLBX_VERSION
#define TLBX_VERSION "DEV"
#endif
#include "presets.h"
#include "patch.h"
#include "automation.h"
#include "../vendor/tlbx-display/visual.h"
void af_visual_reset(void);
void af_visual_capture(const int32_t *,unsigned);
void af_visual_prepare(unsigned);
#ifdef AF_HARDWARE
#define POOL __attribute__((section(".pool")))
#else
#define POOL
#endif
static fe_engine engine POOL;
static uint8_t keys[2][128],steps[1024]; /* step 0 = rest; 1..128 = MIDI note+1 */
static unsigned lane,polyphony=4;
static unsigned view,bank,page,shift,hold,sustain,poly,playing,selected,position,tempo,mask;
static unsigned recording,write_mask,lock_param=FE_INDEX,pad_edited;
static float write_values[FE_COUNT];
static void apply_current(unsigned step){
 if(playing&&step<1024&&step%128==position){float p[FE_COUNT];fa_values(step,engine.param,p);fe_owner_params(&engine,256+step/128,p,fa_mask(step));}
}
unsigned vf_lock_mask(unsigned s){return fa_mask(s);}
float vf_lock_get(unsigned s,unsigned p){return fa_get(s,p);}
int vf_lock_set(unsigned s,unsigned p,float v,int enabled){int ok=fa_set(s,p,v,enabled);if(ok){if(!enabled&&s/128==lane)write_mask&=~(1u<<p);apply_current(s);}return ok;}
int vf_record(unsigned on){if(on>1)return 0;recording=on;write_mask=0;return 1;}
int vf_edit_param(unsigned p,float v){
 if(recording&&playing&&p==FE_FREQ)return 0;
 if(recording&&playing&&p!=FE_FREQ){
  if(!(p<FE_COUNT&&v>=fe_min[p]&&v<=fe_max[p]))return 0;
  if(!vf_lock_set(lane*128+position,p,v,1))return 0;
  write_values[p]=v;write_mask|=1u<<p;return 1;
 }
 return fe_set(&engine,p,v);
}
static float edit_value(unsigned p){if(recording&&playing){float values[FE_COUNT];fa_values(lane*128+position,engine.param,values);return values[p];}return engine.param[p];}
float vf_edit_get(unsigned p){return p<FE_COUNT?edit_value(p):0;}
static void factory_motion(unsigned preset_id){
 fa_reset();write_mask=0;recording=0;
 for(unsigned l=0;l<8;l++)for(unsigned st=0;st<128;st++)if(steps[l*128+st]){
  unsigned at=l*128+st,bar=st/16;float phase=(st%16)/15.f;
  unsigned family=preset_id/16;
  float accent=(st%4==0)?1.f:.62f;
  float index=engine.param[FE_INDEX]*(family==2?.55f+.65f*bar/7.f:family==1?.5f+1.1f*((st*7+preset_id+l)%11)/10.f:.65f+.75f*phase);
  if(index>3000)index=3000;
  fa_set(at,FE_INDEX,index,1);
  fa_set(at,FE_LEVEL,engine.param[FE_LEVEL]*accent,1);
  fa_set(at,FE_FB,engine.param[FE_FB]*(family==2?.45f+.55f*bar/7.f:.35f+.65f*((st+preset_id)%7)/6.f),1);
  fa_set(at,FE_D,engine.param[FE_D]*(family==2?.8f:.35f+.6f*phase),1);
  if(family==1){fa_set(at,FE_DRIVE,.04f+.18f*((st+preset_id)%5)/4.f,1);if(st%8==6)fa_set(at,FE_MD,(l?1:-1)*(30+15*(preset_id%8)),1);}
  if(family==2){fa_set(at,FE_A,engine.param[FE_A]*(.6f+.4f*bar/7.f),1);fa_set(at,FE_R,engine.param[FE_R]*(.7f+.3f*phase),1);}
  if(family==3&&st%8==7){fa_set(at,FE_MODE,1,1);fa_set(at,FE_MOD,1+((preset_id+bar+l)%4),1);}
 }
}
static unsigned elapsed,step_frames,seq_gate,cpu,late,render_us,irq_us,other_us;
static unsigned return_view,buttons,pads,edit_pad,global_page,master;
static const unsigned mod_params[4]={FE_MOD,FE_INDEX,FE_FB,FE_MD};
static const unsigned sound_params[12]={FE_CW,FE_FREQ,FE_CD,FE_MW,FE_MODE,FE_MOD,FE_MD,FE_INDEX,FE_FB,FE_DRIVE,FE_LEVEL,FE_PROB};
static const char *const fx_labels[8]={"DISTORTION","CHORUS","DELAY SEND","REVERB SEND","TRACK LEVEL","TRACK PAN","GLIDE","--"};
enum {V_PATCH=9,V_CONFIRM=10,V_G8=12,V_GRAIN=13,V_BUS=14};
static unsigned preset,loaded,visual,shift_used,dirty,hw_valid,worker[3];
static unsigned clock_wait;
#include "g8.inc"
#include "granulator.inc"
int device_valid(unsigned i,unsigned v){
 return i<68?g8_valid(i,v):gr_valid(i-68,v);
}
void device_reset(void){devices_reset();}
static uint32_t overload[8];
static int octave;
static uint32_t rng;
static float output[512];
static unsigned held(void){unsigned n=0;for(unsigned s=0;s<2;s++)for(unsigned k=0;k<128;k++)n+=keys[s][k]!=0;return n;}
static void gate(void){if(!hold&&!sustain)for(unsigned i=0;i<FE_VOICES;i++){unsigned owner=engine.v[i].owner;if(owner<256&&!keys[owner/128][owner%128])fe_off(&engine,owner);}}
void af_init(void){budget=12;devices_reset();fa_reset();recording=write_mask=pad_edited=0;lock_param=FE_INDEX;fe_init(&engine);vf_fx_init();for(unsigned s=0;s<2;s++)for(unsigned k=0;k<128;k++)keys[s][k]=0;for(unsigned i=0;i<1024;i++)steps[i]=0;
 lane=0;poly=1;polyphony=4;view=V_HOME;return_view=V_HOME;buttons=pads=global_page=0;master=127;edit_pad=16;bank=page=shift=hold=sustain=playing=selected=position=elapsed=seq_gate=0;tempo=120;mask=(1u<<FE_COUNT)-1;mask&=~((1u<<FE_LEVEL)|(1u<<FE_FREQ));rng=0x56eed;octave=0;preset=loaded=visual=shift_used=dirty=0;step_frames=FE_RATE*60/tempo/4;af_visual_reset();af_patch_reset();}
void af_reset_controls(void){shift=buttons=pads=0;edit_pad=16;}
void af_release(void){gr_reset();for(unsigned s=0;s<2;s++)for(unsigned k=0;k<128;k++)keys[s][k]=0;hold=sustain=seq_gate=playing=recording=write_mask=0;fe_release(&engine);}
/* USB MIDI device settings (Global MIDI page; not saved, defaults at power-on):
 * send CHANNEL 1-16, MIDI CLOCK (0 internal; 1 MIDI in: one sixteenth step per 6
 * incoming clock ticks, TEMPO measured per beat) and TRANSPORT (MIDI Start /
 * Continue / Stop drive the sequencer). Same behaviour as Animate. */
static unsigned midi_channel,midi_clock,midi_transport,clock_acc,clock_ticks;static uint32_t clock_now,clock_beat_at;
unsigned af_midi_channel(void){return midi_channel;}
int af_octave(void){return octave;}
static void seq_run(unsigned on,unsigned from_top){write_mask=0;seq_gate=0;elapsed=0;for(unsigned l=0;l<8;l++)fe_off(&engine,256+l);if(on){playing=1;if(from_top)position=0;clock_wait=midi_clock;clock_acc=0;}else playing=0;gate();}
static void realtime(unsigned st){
 if(st==0xF8u){if(!midi_clock)return;
  if(!clock_ticks)clock_beat_at=clock_now;
  if(++clock_ticks>24u){uint32_t span=clock_now-clock_beat_at;if(span){unsigned bpm=(FE_RATE*60u+span/2u)/span;if(bpm>=30u&&bpm<=300u&&bpm!=tempo){tempo=bpm;step_frames=FE_RATE*60/tempo/4;}}clock_ticks=1;clock_beat_at=clock_now;}
  if(!playing)return;
  if(clock_wait){clock_wait=0;clock_acc=0;elapsed=0;return;}
  if((clock_acc+=4u)>=24u){clock_acc-=24u;elapsed=0;position=(position+1)%128;}
  return;}
 if(!midi_transport)return;
 if(st==0xFAu)seq_run(1,1);else if(st==0xFBu){if(!playing)seq_run(1,0);}else if(st==0xFCu&&playing)seq_run(0,0);}
static void key(unsigned source,unsigned note,unsigned velocity){if(note>=128)return;keys[source][note]=(uint8_t)velocity;if(velocity){int n=(int)note+octave*12;fe_on(&engine,source*128+note,n<0?0:n>127?127:(unsigned)n);}gate();}
void af_key(unsigned n,unsigned v){key(0,n,v);}
void af_midi(unsigned status,unsigned n,unsigned v){if(status>=0xF8u){realtime(status);return;}switch(status&240){case 0x90:key(1,n,v);break;case 0x80:key(1,n,0);break;case 0xe0:af_wheel(0,(int)((v<<7)|n)-8192);break;case 0xb0:if(n==1)af_wheel(1,v);else if(n==64){sustain=v>=64;gate();}else if(n==120||n==123)af_release();break;}}
static void randomize(void){for(unsigned p=0;p<FE_COUNT;p++)if(mask&(1u<<p)){rng^=rng<<13;rng^=rng>>17;rng^=rng<<5;float t=(rng&65535)/65535.f,hi=p==FE_MOD&&engine.param[FE_MODE]==1?16:fe_max[p];float value=fe_min[p]+t*(hi-fe_min[p]);if(p==FE_CW||p==FE_MW)value=(float)(rng%4);if(p==FE_MODE)value=(float)(rng%2);fe_set(&engine,p,value);}dirty=1;}
/* Loading replaces the sound, FX and mono/poly mode and releases voices.
 * Presets with a sequence also replace all eight lanes and set the tempo;
 * transport, Hold, mask, master and voice limit are left as they are. */
static int load_preset(unsigned i){if(i>=FP_COUNT)return 0;const fp_preset*f=&fp_presets[i];fe_release(&engine);int ok=fe_set(&engine,FE_MODE,0);
 for(unsigned p=0;p<FE_COUNT;p++)ok&=fe_set(&engine,p,f->param[p]);
 for(unsigned k=0;k<VF_FX_COUNT;k++)ok&=vf_fx_set(k,f->fx[k]);
 poly=f->poly;engine.poly=poly;if(f->seq&&f->length){for(unsigned l=0;l<8;l++){fe_off(&engine,256+l);for(unsigned s=0;s<128;s++)steps[l*128+s]=f->seq[l][s%f->length];}tempo=f->tempo;step_frames=FE_RATE*60/tempo/4;}
 if(!f->seq||!f->length){
  tempo=120;step_frames=FE_RATE*60/tempo/4;
  static const unsigned melody[8]={0,7,3,10,5,7,2,0};
  for(unsigned l=0;l<8;l++)for(unsigned st=0;st<128;st++)steps[l*128+st]=l?0:st%2?0:(uint8_t)(49+melody[(st/2+i)%8]+(st/32%2?12:0));
 }
 factory_motion(i);
 devices_reset();g8_factory(i);loaded=i;dirty=0;af_patch_origin(i);return ok;}
static void open_presets(void){if(view!=V_PATCH&&view!=V_CONFIRM)return_view=view;view=V_PATCH;preset=loaded;af_patch_select(loaded);}
void af_button(unsigned b,int down,unsigned ms){(void)ms;if(b>=AC_BUTTON_COUNT)return;unsigned old_view=view,bit=1u<<b,old=buttons&bit;if(down)buttons|=bit;else buttons&=~bit;if(b==AC_SHIFT){shift=!!down;shift_used=0;return;}if(!down||old)return;if(shift)shift_used=1;
 if(af_patch_button(&view,b,shift))return;
 if(view==V_CONFIRM&&(b==AC_PARA||b==AC_LEFT)){if(b==AC_PARA)load_preset(preset);view=V_PATCH;}
 else if(b==AC_PATCH&&!shift){if(view==V_PATCH)view=V_CONFIRM;else if(view!=V_CONFIRM)open_presets();}
 else if(view==V_PATCH&&(b==AC_LEFT||b==AC_RIGHT))preset=(preset+FP_COUNT+(b==AC_RIGHT?1:FP_COUNT-1))%FP_COUNT;
 else if(b==AC_PARA){view=shift?V_MOD:V_SOUND;}else if(b==AC_FX)view=shift?V_G8:V_FX;
 else if(b==AC_GLOBE){if(shift)view=V_HOME;else if(view==V_GLOBAL)view=return_view;else{return_view=view;view=V_GLOBAL;global_page=0;}}else if(b==AC_SEQ)view=V_SEQUENCE;
 else if(b==AC_REPEAT&&shift){hold=!hold;gate();}else if(b==AC_ARP&&shift)randomize();
 else if(b==AC_REC){vf_record(!recording);}
 else if(b==AC_PLAY){seq_run(!playing,1);}
 else if(b==AC_OCT_DOWN&&octave>-3)--octave;else if(b==AC_OCT_UP&&octave<3)++octave;
 else if(b==AC_LEFT||b==AC_RIGHT){int d=b==AC_RIGHT?1:-1;if(view==V_G8&&shift)g8_sel=(g8_sel+64+16*d)%64;
 else if(view==V_FX||view==V_G8||view==V_GRAIN||view==V_BUS){
  view=d>0?(view==V_FX?V_G8:view==V_BUS?V_FX:view+1):(view==V_FX?V_BUS:view==V_G8?V_FX:view-1);
 }else if(view==V_SEQUENCE){if(shift){lane=(lane+8+d)%8;write_mask=0;}else page=(page+8+d)%8;}else if(view==V_SOUND||view==V_MASK)bank^=1;else if(view==V_GLOBAL)global_page=(global_page+6+d)%6;else if(view==AC_VIEW_VIS)visual=(visual+3+d)%3;}
 if(view!=old_view)edit_pad=16;
}
void af_pad(unsigned p,int down){if(p>=16)return;unsigned bit=1u<<p,old=pads&bit;if(down)pads|=bit;else{pads&=~bit;if(edit_pad==p){if(view==V_SEQUENCE&&!pad_edited)steps[selected]=steps[selected]?0:49;edit_pad=16;}}if(!down||old)return;if(!shift&&af_patch_pad(&view,p))return;
 if(shift){shift_used=1;edit_pad=16;if(p==15){view=AC_VIEW_VIS;return;}if(p==1)view=V_SEQUENCE;else if(p==2)view=V_SOUND;else if(p==3)view=V_MIXER;else if(p==4)view=8;else if(p==5)view=V_MASK;else if(p==7)view=V_MOD;return;}
 if(view==V_HOME){if(p==0)view=V_SOUND;else if(p==4)view=V_MOD;else if(p==6)view=V_MIXER;else if(p==7)view=V_SEQUENCE;else if(p==8)open_presets();else if(p==9){return_view=view;view=V_GLOBAL;global_page=0;}else if(p==10)view=V_MASK;else if(p==12)view=V_FX;else if(p==15)view=AC_VIEW_VIS;}
 else if(view==V_PATCH){if(p==0)view=V_CONFIRM;else if(p==1)view=V_HOME;}
 else if(view==V_G8){g8_sel=(g8_sel&48)+p;g8[4+g8_sel]=g8[4+g8_sel]?0:15;dirty=1;}
 else if(view==V_CONFIRM){if(p==0)load_preset(preset);if(p<2)view=V_PATCH;}
 else if(view==V_SEQUENCE){selected=lane*128+page*16+p;edit_pad=p;pad_edited=0;}}
void af_encoder(unsigned k,int d){if(af_patch_encoder(view,k,d))return;if(k>=8)return;if(shift)shift_used=1;if(d&&(view==V_SOUND||view==V_MOD||view==8||view==V_FX||view==V_MIXER))dirty=1;
 if(view==V_PATCH&&k==0){int n=(int)preset+d;preset=n<0?0:n>=(int)FP_COUNT?FP_COUNT-1:(unsigned)n;return;}
 if(view==V_SOUND){unsigned ix=bank*8+k;if(ix<12){unsigned p=sound_params[ix];float hi=p==FE_MOD&&edit_value(FE_MODE)==1?16:fe_max[p];float step=(hi-fe_min[p])/(shift?1000:100);if(p==FE_CW||p==FE_MW||p==FE_MODE)step=1;float v=edit_value(p)+d*step;if(v<fe_min[p])v=fe_min[p];if(v>hi)v=hi;vf_edit_param(p,v);}}
 else if(view==V_MASK){unsigned p=bank*8+k;if(p<FE_COUNT){if(d>0)mask|=1u<<p;else if(d<0)mask&=~(1u<<p);}}
 else if(view==V_G8&&d)g8_edit(k,d);
 else if((view==V_GRAIN||view==V_BUS)&&d)gr_edit((view==V_BUS?8:0)+k,d);
 else if(view==V_FX&&k<VF_FX_COUNT){int n=vf_fx_get(k)+d,lo=k==VF_PAN?-64:0,hi=k==VF_PAN?63:127;vf_fx_set(k,n<lo?lo:n>hi?hi:n);}
 else if(view==V_MIXER&&k<2){unsigned p=k?VF_PAN:VF_LEVEL;int v=vf_fx_get(p)+d;vf_fx_set(p,v< (k?-64:0)?(k?-64:0):v>(k?63:127)?(k?63:127):v);}
 else if(view==V_MOD&&k<4){unsigned p=mod_params[k];float hi=p==FE_MOD&&edit_value(FE_MODE)==1?16:fe_max[p];float v=edit_value(p)+d*(hi-fe_min[p])/(p==FE_FB&&shift?1000:100);vf_edit_param(p,v<fe_min[p]?fe_min[p]:v>hi?hi:v);}
 else if(view==8&&k<4){unsigned p=FE_A+k;float v=edit_value(p)+d;vf_edit_param(p,v<0?0:v>127?127:v);}
 else if(view==V_SEQUENCE&&edit_pad<16&&(pads&(1u<<edit_pad))){
  pad_edited=1;
  if(k==0){int n=(steps[selected]?steps[selected]:49)+d;if(n<1)n=1;if(n>128)n=128;steps[selected]=(uint8_t)n;}
  if(k==1){int n=(int)lock_param+d;lock_param=n<0?0:n>=FE_COUNT?FE_COUNT-1:(unsigned)n;if(lock_param==FE_FREQ)lock_param=d<0?FE_CW:FE_CD;}
  if(k==2){float params[FE_COUNT];fa_values(selected,engine.param,params);unsigned p=lock_param;float hi=p==FE_MOD&&params[FE_MODE]==1?16:fe_max[p];float inc=(hi-fe_min[p])/(shift?1000:100);if(p==FE_CW||p==FE_MW||p==FE_MODE)inc=1;float v=params[p]+d*inc;vf_lock_set(selected,p,v<fe_min[p]?fe_min[p]:v>hi?hi:v,1);}
  if(k==3&&d<0)vf_lock_set(selected,lock_param,0,0);
  if(k==4&&d<0)for(unsigned p=0;p<FE_COUNT;p++)vf_lock_set(selected,p,0,0);
 }
 else if(view==V_GLOBAL){if(global_page==0&&d&&k==3){g8[1]=d>0;dirty=1;}
 if(global_page==0&&d&&k==2){
  static const unsigned options[]={8,12,16,24};
  int i=0;while(i<3&&options[i]!=budget)i++;
  budget=options[d<=-i?0:d>=3-i?3:i+d];
 }
 if(global_page==0&&k==0){int m=(int)master+d;master=m<0?0:m>127?127:m;}else if(global_page==1&&k==0){int t=(int)tempo+d;tempo=t<30?30:t>300?300:t;step_frames=FE_RATE*60/tempo/4;}else if(global_page==2&&k==0){hold=d>0;gate();}else if(global_page==0&&k==1){int v=(int)polyphony+d;polyphony=v<1?1:v>8?8:v;engine.limit=polyphony;fe_release(&engine);}else if(global_page==2&&k==1){poly=d>0;engine.poly=poly;fe_release(&engine);}else if(global_page==3){if(k==0){int c=(int)midi_channel+d;midi_channel=c<0?0:c>15?15:(unsigned)c;}else if(k==1&&d){midi_clock=d>0;clock_wait=clock_acc=clock_ticks=0;}else if(k==2&&d)midi_transport=d>0;}}
}
void af_fader(unsigned f,unsigned v){if(view==V_SEQUENCE&&edit_pad<16&&f<4){pad_edited=1;vf_lock_set(selected,FE_A+f,v>127?127:v,1);return;}if(shift)shift_used=1;if((view==V_SOUND||view==8)&&f<4)dirty=1;else if(view==V_MIXER&&f==0)dirty=1;if((view==V_SOUND||view==8)&&f<4)vf_edit_param(FE_A+f,v>127?127:v);else if(view==V_MIXER&&f==0)vf_fx_set(VF_LEVEL,v>127?127:v);}
void af_wheel(unsigned wheel,int value){if(!wheel)engine.bend=value*(200.f/8192.f);else if(wheel==1)vf_edit_param(FE_INDEX,(value<0?0:value>127?127:value)*(3000.f/127.f));}
void af_render_q15(int32_t *out,unsigned frames){while(frames){unsigned n=frames>32?32:frames;
 if(playing&&!clock_wait){if(elapsed==0)for(unsigned l=0;l<8;l++){
 unsigned at=l*128+position;
 if(recording&&l==lane)for(unsigned p=0;p<FE_COUNT;p++)if(write_mask&(1u<<p))fa_set(at,p,write_values[p],1);
 float params[FE_COUNT];fa_values(at,engine.param,params);
 fe_off(&engine,256+l);unsigned note=steps[at];rng^=rng<<13;rng^=rng>>17;rng^=rng<<5;
 if(note&&(rng%10000)<(unsigned)(params[FE_PROB]*100))fe_on_params(&engine,256+l,note-1,params,fa_mask(at));
}if(elapsed>=step_frames/2)for(unsigned l=0;l<8;l++)fe_off(&engine,256+l);}
 engine.glide=vf_fx_get(VF_GLIDE)/127.f;fe_render(&engine,out,n);
 if(gr[GR_ON])gr_process(out,n);
 if(!g8[1])g8_process(out,n,step_frames);
 vf_fx_process(out,n,tempo);
 if(g8[1])g8_process(out,n,step_frames);
 if(master!=127)for(unsigned i=0;i<n*2;i++)out[i]=out[i]*(int32_t)master/127;
 af_visual_capture(out,n);clock_now+=n;if(playing){elapsed+=n;if(midi_clock){if(elapsed>step_frames*8)elapsed=step_frames*8;}else if(elapsed>=step_frames){elapsed=0;position=(position+1)%128;}}out+=n*2;frames-=n;}}
void af_render(unsigned frames){if(frames>256)frames=256;int32_t q[64];for(unsigned at=0;at<frames;){unsigned n=frames-at>32?32:frames-at;af_render_q15(q,n);for(unsigned i=0;i<n*2;i++)output[at*2+i]=q[i]/32768.f;at+=n;}}
float *af_output(void){return output;}
unsigned af_voice_count(void){return fe_count(&engine);}
unsigned af_control_get(unsigned i){switch(i){case 0:return view;case 1:return bank;case 2:return page;case 3:return shift;case 4:return playing;case 5:return position;case 6:return global_page;case 7:return lane;case 8:return recording;case 9:return lock_param;case 10:return edit_pad<16?selected:1024;default:return 0;}}
const int16_t *af_visual_data(void){return tlbx_visual_data();}const uint16_t *af_visual_bins(void){return tlbx_visual_bins();}
void af_hardware_metrics(unsigned c,unsigned l){cpu=c;late=l;hw_valid=1;}
void af_hardware_profile(unsigned r,unsigned i,unsigned o){render_us=r;irq_us=i;other_us=o;}
void af_hardware_worker(unsigned a,unsigned b,unsigned c){worker[0]=a;worker[1]=b;worker[2]=c;}
void af_hardware_overload(const uint32_t v[8]){for(unsigned i=0;i<8;i++)overload[i]=v[i];}
unsigned af_pad_lights(unsigned ms){if(view==V_G8){
 unsigned lit=0;for(unsigned j=0;j<16;j++)if(g8[4+(g8_sel&48)+j])lit|=1u<<j;
 return lit;
 }unsigned patchlights;if(af_patch_lights(view,ms,&patchlights))return patchlights;(void)ms;unsigned b=0;for(unsigned p=0;p<16;p++)if(steps[lane*128+page*16+p])b|=1u<<p;return b;}
unsigned af_button_lights(void){return(recording?(1u<<17):0)|(playing?(1u<<16):0)|(shift?(1u<<11):0)|(hold?(1u<<7):0);}
float vf_get(unsigned p){return p<FE_COUNT?engine.param[p]:0;}int vf_set(unsigned p,float v){return fe_set(&engine,p,v);}
unsigned vf_step(unsigned s){return s<1024?steps[s]:0;}int vf_set_step(unsigned s,unsigned v){if(s>=1024||v>128)return 0;steps[s]=(uint8_t)v;return 1;}
unsigned vf_setting(unsigned s){if(s==7)return budget;if(s>=8&&s<76)return g8[s-8];if(s>=76&&s<90)return gr[s-76];switch(s){case 0:return tempo;case 1:return hold;case 2:return poly;case 3:return mask;case 4:return master;case 5:return polyphony;default:return 0;}}
int vf_set_setting(unsigned s,unsigned v){
 if(s==7&&(v==8||v==12||v==16||v==24)){budget=v;return 1;}
 if(s>=8&&device_valid(s-8,v)){
  if(s<76)g8[s-8]=v;else {gr[s-76]=v;if(s==76&&!v)gr_reset();}
  return 1;
 }
 if(s==0&&v>=30&&v<=300){tempo=v;step_frames=FE_RATE*60/tempo/4;return 1;}if(s==1&&v<2){hold=v;gate();return 1;}if(s==2&&v<2){poly=v;engine.poly=v;fe_release(&engine);return 1;}if(s==3&&v<(1u<<FE_COUNT)){mask=v;return 1;}if(s==4&&v<=127){master=v;return 1;}if(s==5&&v>=1&&v<=8){polyphony=v;engine.limit=v;fe_release(&engine);return 1;}return 0;}

/* Screen layout follows Animate (header, label/value rows with position bars,
 * legend, footer, Shift shortcut overlay, numbered Home menu). */
static const char *const wave_names[4]={"SIN","TRI","SAW","SQR"};
/* Bar position for frequency rows: approximate log2 from the float exponent. */
static float ui_log2(float x){union{float f;uint32_t i;}u={x};float e=(float)((int)((u.i>>23)&255u)-127);u.i=(u.i&0x7fffffu)|0x3f800000u;return e+(u.f-1);}
static void param_row(unsigned row,unsigned p){char t[16];const char*value=t,*label=fe_labels[p];float v=edit_value(p),lo=fe_min[p],hi=fe_max[p];
 if(p==FE_CW||p==FE_MW)value=wave_names[(unsigned)v&3u];
 else if(p==FE_MODE)value=v?"RATIO":"HZ";
 else if(p==FE_FB)ui_fixed(t,v,shift?3:2);
 else if(p==FE_MOD&&edit_value(FE_MODE)==1){ui_fixed(t,v,2);hi=16;label="MOD RATIO";}
 else if(p==FE_DRIVE||p==FE_LEVEL)ui_format(t,(int)(v*100+.5f));
 else ui_format(t,(int)(v<0?v-.5f:v+.5f));
 if(p==FE_MOD&&edit_value(FE_MODE)!=1)label="MOD HZ";
 if(p==FE_FREQ||p==FE_MOD){v=ui_log2(v);lo=ui_log2(lo);hi=ui_log2(hi);}
 ui_row(row,label,value,v,lo,hi);}
static void fx_row(unsigned row,unsigned k,const char*label){char t[8];ui_format(t,vf_fx_get(k));ui_row(row,label,t,(float)vf_fx_get(k),k==VF_PAN?-64.f:0.f,k==VF_PAN?63.f:127.f);}
static void value_row(unsigned row,const char*label,int value,int valid){char t[16];if(valid)ui_format(t,value);ui_row(row,label,valid?t:"--",0,0,0);}
static void adsr_legend(void){ui_text(8,UI_LEGEND,192,UI_MUTED,"FADERS A D S R");for(unsigned k=0;k<4;k++)ui_number(8+k*58,UI_LEGEND2,56,UI_PURPLE,(int)engine.param[FE_A+k]);}
static void step_grid(void){for(unsigned k=0;k<16;k++){unsigned s=page*16+k,color=k%4?UI_SLATE:UI_BEAT;if(steps[lane*128+s])color=UI_PURPLE;if(playing&&s==position)color=UI_ORANGE;ui_rect(5+k%8*29,UI_LEGEND+k/8*15,25,10,color);}}
static void row(unsigned r,const char*label,float v,float lo,float hi){char text[24];ui_fixed(text,v,v==(float)(int)v?0:2);ui_row(r,label,text,v,lo,hi);}
void af_draw(void){if(af_patch_draw(view,playing))return;
 static const char*globals[6]={"AUDIO","TIMING","ENGINE","MIDI","ABOUT","OVERLOAD"};static const char*vis_names[3]={"OSCILLOSCOPE","SPECTRUM","VECTORSCOPE"};
 const char*title=view==V_SOUND?"SOUND":view==V_MASK?"RANDOM MASK":view==V_SEQUENCE?"SEQUENCER":view==V_G8?"G8":view==V_GRAIN?"GRANULATOR":view==V_BUS?"GRAIN BUS":view==V_FX?"EFFECTS":view==V_HOME?"FMMI":view==V_MIXER?"MIXER":view==V_MOD?"MODULATION":view==8?"AMP ENVELOPE":view==V_PATCH?"PRESETS":view==V_CONFIRM?"CONFIRM":view==AC_VIEW_VIS?"VISUALIZER":"GLOBAL";
 int overlay=shift&&!shift_used;
 ui_begin();ui_header(overlay?"SHIFT":title,overlay?UI_ORANGE:UI_INK,(int)lane,(int)page);if(dirty)ui_text(150,3,12,UI_ORANGE,"*");
 if(overlay){
  static const char*pk[8]={"GLOBE","P2","P3","P4","P5","P6","P8","P16"};
  static const char*pa[8]={"HOME","SEQ","SOUND","MIXER","ENV","MASK","MOD","VIS"};
  static const char*lk[3]={"ARP","REPEAT","ARROWS"};static const char*la[3]={"APPLY RANDOM","HOLD","SEQ LANE"};
  for(unsigned i=0;i<8;i++){unsigned x=i%2?126:8,y=UI_ROW0+(i/2)*UI_ROWH;unsigned kn=0;while(pk[i][kn])kn++;ui_text(x,y,kn*12,UI_ORANGE,pk[i]);ui_text(x+kn*12+6,y,108-kn*12,UI_INK,pa[i]);}
  for(unsigned i=0;i<3;i++){unsigned y=UI_ROW0+(5+i)*UI_ROWH,kn=0;while(lk[i][kn])kn++;ui_text(8,y,kn*12,UI_ORANGE,lk[i]);ui_text(8+kn*12+6,y,220-kn*12,UI_INK,la[i]);}
 }
 else if(view==V_HOME){
  ui_text(8,UI_ROW0,224,UI_INK,loaded<64?fp_presets[loaded].name:"USER PATCH");
  ui_text(8,UI_ROW0+20,108,hold?UI_PURPLE:UI_DIM,hold?"HOLD ON":"HOLD OFF");ui_text(124,UI_ROW0+20,108,poly?UI_MUTED:UI_ORANGE,poly?"POLY":"MONO");
  ui_rule(UI_ROW0+39);
  static const char*menu[16]={"SOUND","","","","MOD","","MIX","SEQ","PRESET","GLOBAL","MASK","","FX","","","VIS"};
  for(unsigned i=0;i<16;i++){if(!*menu[i])continue;unsigned col=i%2,y=78+(i/2)*17,x=col?124:8;char n[4];ui_format(n,(int)i+1);ui_text_right(x+24,y,24,UI_ORANGE,n);ui_text(x+30,y,84,UI_INK,menu[i]);}
 }
 else if(view==V_PATCH){const fp_preset*f=&fp_presets[preset];
  ui_text(8,UI_ROW0+4,160,preset==loaded?UI_ORANGE:UI_INK,f->name);
  ui_text(8,UI_ROW0+24,224,UI_MUTED,f->seq?"FACTORY + SEQUENCE":"FACTORY PRESET");
  ui_rule(UI_ROW0+46);
  ui_text(8,92,228,UI_MUTED,"ARROWS / K1 BROWSE");
  ui_text(8,118,60,UI_ORANGE,"PAD 1");ui_text(80,118,152,UI_INK,"LOAD");
  ui_text(8,138,60,UI_ORANGE,"PAD 2");ui_text(80,138,152,UI_INK,"HOME");
  char n[8],m[4];ui_format(n,(int)preset+1);ui_format(m,(int)FP_COUNT);unsigned at=0;while(n[at])at++;n[at++]='/';for(unsigned i=0;m[i];i++)n[at++]=m[i];n[at]=0;
  ui_text(8,UI_LEGEND,228,UI_DIM,"BROWSE KEEPS SOUND");ui_text_right(232,UI_ROW0+4,60,UI_ORANGE,n);
 }
 else if(view==V_CONFIRM){const fp_preset*f=&fp_presets[preset];
  ui_text(8,UI_ROW0+4,228,UI_ORANGE,f->seq?"LOAD PRESET + SEQ?":"LOAD PRESET?");
  ui_text(8,UI_ROW0+28,228,UI_INK,f->name);
  ui_text(8,UI_ROW0+56,228,UI_MUTED,f->seq?(dirty?"REPLACES EDITS+SEQ":"REPLACES SOUND+SEQ"):dirty?"REPLACES YOUR EDITS":"REPLACE SOUND");
  ui_rule(UI_ROW0+80);
  ui_text(8,128,228,UI_PURPLE,"PAD 1 / PARA: YES");ui_text(8,152,228,UI_DIM,"PAD 2 / LEFT: NO");
 }
 else if(view==V_SOUND){for(unsigned k=0;k<8;k++){unsigned ix=bank*8+k;if(ix<12)param_row(k,sound_params[ix]);}adsr_legend();ui_dots(208,UI_LEGEND,2,bank);}
 else if(view==V_MOD){for(unsigned k=0;k<4;k++)param_row(k,mod_params[k]);ui_text(8,UI_LEGEND,228,UI_MUTED,"FM MODULATION");}
 else if(view==8){for(unsigned k=0;k<4;k++)param_row(k,FE_A+k);ui_text(8,UI_ROW0+4*UI_ROWH+12,228,UI_DIM,"0-127: UP TO 2 SEC");adsr_legend();}
 else if(view==V_MASK){for(unsigned k=0;k<8;k++){unsigned p=bank*8+k;if(p<FE_COUNT)ui_row(k,fe_labels[p],mask&(1u<<p)?"ON":"OFF",0,0,0);}ui_text(8,UI_LEGEND,144,UI_MUTED,"MASK BANK");ui_dots(208,UI_LEGEND,2,bank);}
 else if(view==V_G8){
  ui_row(0,"G8",g8[0]?"ON":"OFF",0,0,0);
  row(1,"RATE X",1u<<g8[2],1,16);row(2,"SMOOTH MS",g8[3],0,100);
  row(3,"STEP",g8_sel+1,1,64);row(4,"GAIN",g8[4+g8_sel],0,15);
  ui_text(8,124,220,UI_MUTED,g8[1]?"POST FX":"PRE FX");
  for(unsigned j=0;j<16;j++){
   unsigned s=(g8_sel&48)+j,h=1+2*g8[4+s];
   ui_rect(8+j*14,176-h,11,h,s==g8_sel?UI_ORANGE:UI_INK);
   if(g8[0]&&s==g8_head)ui_rect(8+j*14,178,11,3,UI_ORANGE);
  }
  ui_dots(166,UI_LEGEND,4,g8_sel/16);
  ui_text(8,UI_LEGEND,148,UI_MUTED,"K6: PAGE");
 }else if(view==V_GRAIN||view==V_BUS){
  for(unsigned k=0;k<8;k++){
   unsigned i=k+(view==V_BUS?8:0);
   if(i>=GR_COUNT)break;
   int scale=i==GR_SIZE?2:1,offset=i==GR_PITCH?36:0;
   if(gr_max[i]==1)ui_row(k,gr_label[i],gr[i]?"ON":"OFF",0,0,0);
   else row(k,gr_label[i],gr[i]*scale-offset,(i==GR_SIZE?8:i==GR_RATE?1:0)-offset,gr_max[i]*scale-offset);
  }
 }else if(view==V_FX){for(unsigned k=0;k<VF_FX_COUNT;k++)fx_row(k,k,fx_labels[k]);ui_row(7,"--","",0,0,0);ui_text(8,UI_LEGEND,228,UI_MUTED,"TRACK FX");}
 else if(view==V_MIXER){fx_row(0,VF_LEVEL,"K1 LEVEL");fx_row(1,VF_PAN,"K2 PAN");ui_text(8,UI_LEGEND,228,UI_MUTED,"F1 LEVEL");}
 else if(view==V_SEQUENCE){
  if(edit_pad<16&&(pads&(1u<<edit_pad))){char t[8];unsigned st=steps[selected];if(st)ui_format(t,(int)st-1);ui_row(0,"K1 NOTE",st?t:"OFF",0,0,0);ui_row(1,"K2 PARAM",fe_labels[lock_param],0,0,0);char value[16];float current[FE_COUNT];fa_values(selected,engine.param,current);ui_fixed(value,current[lock_param],lock_param==FE_CW||lock_param==FE_MW||lock_param==FE_MODE?0:3);ui_row(2,"K3 VALUE",value,0,0,0);ui_row(3,"LOCK",fa_mask(selected)&(1u<<lock_param)?"ON":"BASE",0,0,0);ui_text(8,UI_LEGEND-16,224,UI_MUTED,"K4- CLEAR / K5- ALL");ui_text(8,UI_ROW0+4*UI_ROWH+12,144,UI_ORANGE,"EDIT STEP");ui_number(150,UI_ROW0+4*UI_ROWH+12,48,UI_INK,(int)(selected%128)+1);}
  else{ui_text(8,UI_ROW0+20,228,UI_INK,"PADS TOGGLE STEPS");ui_text(8,UI_ROW0+40,228,UI_MUTED,"HOLD PAD: NOTE / LOCKS");ui_text(8,UI_ROW0+76,228,UI_MUTED,"ARROWS: STEP PAGE");ui_text(8,UI_ROW0+94,228,UI_MUTED,recording?"REC ARMED: TURN PARAMS":"SHIFT ARROWS: LANE");
   for(unsigned k=0;k<8;k++){ui_rect(8+k*28,UI_ROW0+116,22,4,k==page?UI_ORANGE:UI_SLATE);ui_rect(8+k*28,UI_ROW0+126,22,4,k==lane?UI_PURPLE:UI_SLATE);}}
  step_grid();}
 else if(view==AC_VIEW_VIS){af_visual_prepare(visual);ui_text(8,UI_ROW0,180,UI_MUTED,vis_names[visual%3]);ui_dots(200,UI_ROW0,3,visual%3);ui_plot(visual%3,8,52,224,160,UI_PURPLE);}
 else{static const char*names[6][8]={{"MASTER","POLYPHONY","GRAIN BUDGET","G8 POSITION","AUDIO %","VOICES","LATE BUFFERS",""},{"TEMPO","LENGTH","DIVISION","HELD KEYS","SHED VOICES","RENDER US","IRQ US","OTHER US"},{"HOLD","POLY MODE","WHEELS","PRESET","","CPU1 ONLINE","CPU1 JOBS","CPU1 TIMEOUTS"},{"MIDI CHANNEL","MIDI CLOCK","TRANSPORT","","","","",""},{"","","","","","","",""},{"TOTAL US","RENDER US","SCAN US","USB US","OTHER US","VOICES BEFORE","LIMIT US","SCAN IRQS"}};
  unsigned g=global_page%6;
  for(unsigned i=0;i<8;i++){const char*label=names[g][i];if(!*label)continue;
   if(g==0&&i==3)ui_row(i,label,g8[1]?"POST FX":"PRE FX",0,0,0);
   else if(g==0)value_row(i,label,i==0?(int)master:i==1?(int)polyphony:i==2?(int)budget:i==4?(int)cpu:i==5?(int)af_voice_count():(int)late,i<4||i==5||hw_valid);
   else if(g==1){if(i==2)ui_row(i,label,"1/16",0,0,0);else value_row(i,label,i==0?(int)tempo:i==1?128:i==3?(int)held():i==4?0:i==5?(int)render_us:i==6?(int)irq_us:(int)other_us,i<5||hw_valid);}
   else if(g==2){if(i==0)ui_row(i,label,hold?"ON":"OFF",0,0,0);else if(i==1)ui_row(i,label,poly?"POLY":"MONO",0,0,0);else if(i==2)ui_row(i,label,"PB/INDEX",0,0,0);else if(i==3)value_row(i,label,(int)loaded+1,1);else value_row(i,label,(int)worker[i-5],hw_valid);}
   else if(g==3){if(i==0)value_row(i,label,(int)midi_channel+1,1);else if(i==1)ui_row(i,label,midi_clock?"MIDI IN":"INT",0,0,0);else ui_row(i,label,midi_transport?"ON":"OFF",0,0,0);}
   else value_row(i,label,(int)overload[i],hw_valid&&overload[6]);}
  if(g==4){static const char*about[11]={"TLBX-1 FMMI","VERSION " TLBX_VERSION,"BUILD 3","ID SMK-37_984","BY MMI STUDIOS","RICHARD BAKOS","BASED ON MELODEE","LEO KUROSHITA","SMK: CHANCETHEMAKER","LICENSE GPL-3.0","TLBX.MMISTUDIOS.IO"};for(unsigned k=0;k<11;k++)ui_text(8,UI_ROW0+k*14,228,k==0?UI_ORANGE:k<4?UI_INK:UI_MUTED,about[k]);}
  ui_text(8,UI_LEGEND,144,UI_MUTED,globals[g]);ui_dots(166,UI_LEGEND,6,g);}
 ui_rect(0,UI_FOOT-5,240,1,UI_SLATE);
 if(recording&&!overlay){ui_text(8,UI_FOOT,180,UI_ORANGE,playing?"REC MOTION - LANE":"REC ARMED - LANE");ui_number(204,UI_FOOT,28,UI_ORANGE,(int)lane+1);}
 else if(view==V_HOME&&!overlay)ui_text(8,UI_FOOT,228,dirty?UI_ORANGE:playing?UI_PURPLE:UI_MUTED,dirty?(playing?"PLAY - EDITED":"STOP - EDITED"):playing?"PLAY - PRESET CLEAN":"STOP - PRESET CLEAN");
 else if(view==V_MASK&&!overlay)ui_text(8,UI_FOOT,228,UI_MUTED,"SHIFT ARP: APPLY");
 else ui_text(8,UI_FOOT,228,playing?UI_ORANGE:hold?UI_PURPLE:UI_MUTED,hold?(playing?"HOLD  PLAY":"HOLD  STOP"):playing?"PLAY":"STOP");
}

#if defined(__wasm__)
/* Simulator access to the factory presets (browser preset menu). Loading behaves
 * as on the device: it replaces the sound (and a preset's sequence, if it has one). */
unsigned vf_preset_count(void){return FP_COUNT;}
const char *vf_preset_name(unsigned i){return i<FP_COUNT?fp_presets[i].name:"";}
int vf_preset_load(unsigned i){if(i>=FP_COUNT)return 0;int ok=load_preset(i);return ok;}
unsigned vf_preset_loaded(void){return loaded;}
#endif


int af_patch_factory_load(unsigned i){return load_preset(i);}
const char *af_patch_factory_name(unsigned i){return i<FP_COUNT?fp_presets[i].name:"";}

void af_patch_sound_loaded(unsigned i,int clean){loaded=i;dirty=clean?0:1;}
unsigned af_patch_sound_dirty(void){return dirty;}
unsigned af_patch_factory_sequence(unsigned i){return i<64;}
