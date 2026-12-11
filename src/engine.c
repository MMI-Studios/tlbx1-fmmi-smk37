/* SPDX-License-Identifier: GPL-3.0-only
 * Direct C transcription of TLBX FMMI's two-operator frequency-modulation path.
 * Frequency bounds, phase order, pre-envelope feedback, waveform polarity and
 * ADSR equations follow the desktop. Tables replace sin/tanh; coefficients are
 * calculated per block, not per sample. Host note-off replaces timed key gates.
 */
#include "engine.h"
#include "sine_table.h"
#include "saturation_table.h"
const float fe_defaults[FE_COUNT]={0,220,0,0,0,220,0,800,0,0,.5f,63,63,63,63,100};
const float fe_min[FE_COUNT]={0,10,-1200,0,0,.1f,-1200,0,0,0,0,0,0,0,0,0};
const float fe_max[FE_COUNT]={3,20000,1200,3,1,20000,1200,3000,1,1,1.5f,127,127,127,127,100};
const char *const fe_labels[FE_COUNT]={"CAR WAVE","CAR HZ","CAR CENTS","MOD WAVE","MOD MODE","MOD HZ/RATIO","MOD CENTS","INDEX HZ","FEEDBACK","DRIVE","LEVEL","ATTACK","DECAY","SUSTAIN","RELEASE","PROB %"};
static float bound(float x,float lo,float hi){return x<lo?lo:x>hi?hi:x;}
/* exp2 over [-1,1], sixth-order Taylor on its fractional exponent. */
static float ratio(float cents){float x=cents*(.69314718056f/1200.f);return 1+x*(1+x*(.5f+x*(.1666666667f+x*(.0416666667f+x*(.0083333333f+x*.0013888889f)))));}
float fe_note(unsigned n){float f=8.1757989f;for(unsigned i=0;i<n&&i<128;i++)f*=1.059463094f;return f;}
float fe_wave(unsigned w,float phase){if(w==0){float x=phase*512;unsigned i=(unsigned)x;return ve_sine[i]+(ve_sine[i+1]-ve_sine[i])*(x-i);}if(w==1){float x=phase-.5f;if(x<0)x=-x;return 1-4*x;}if(w==2)return 2*phase-1;if(w==3)return phase<.5f?1:-1;return 0;}
static float sat(float x){float sign=x<0?-1:1;x*=sign;if(x>=8)return sign;float t=x*128;unsigned i=(unsigned)t;return sign*(fe_tanh[i]+(fe_tanh[i+1]-fe_tanh[i])*(t-i));}
void fe_init(fe_engine *e){unsigned char*p=(unsigned char*)e;for(unsigned i=0;i<sizeof *e;i++)p[i]=0;for(unsigned i=0;i<FE_COUNT;i++)e->param[i]=fe_defaults[i];e->limit=4;e->poly=1;}
int fe_set(fe_engine *e,unsigned p,float v){if(p>=FE_COUNT||!(v>=fe_min[p]&&v<=fe_max[p]))return 0;if(p==FE_CW||p==FE_MW||p==FE_MODE)v=(float)(unsigned)v;if(p==FE_MOD&&e->param[FE_MODE]==1&&v>16)return 0;e->param[p]=v;if(p==FE_MODE&&v==1&&e->param[FE_MOD]>16)e->param[FE_MOD]=16;
 /* Live edits: sounding voices (held notes and sequenced lanes) take the new value
  * at their next 32-frame block. FE_FREQ stays per voice: it holds the note's pitch. */
 for(unsigned i=0;i<FE_VOICES;i++)if(e->v[i].stage){if(p!=FE_FREQ&&!(e->v[i].locked&(1u<<p)))e->v[i].p[p]=e->param[p];if(e->v[i].p[FE_MODE]==1&&e->v[i].p[FE_MOD]>16)e->v[i].p[FE_MOD]=16;}
 return 1;}
void fe_on_params(fe_engine *e,unsigned owner,unsigned note,const float *params,unsigned locks){unsigned count=e->poly?e->limit:1,idx=0;for(unsigned i=0;i<count;i++){if(!e->v[i].stage){idx=i;break;}if(e->v[i].env<e->v[idx].env||(e->v[i].env==e->v[idx].env&&e->v[i].clock<e->v[idx].clock))idx=i;}
 fe_voice*v=&e->v[idx];float previous=v->freq;unsigned was=v->stage;v->car=v->mod=v->last=v->env=0;v->stage=1;v->pos=0;v->owner=owner;v->clock=++e->clock;v->down=1;v->locked=locks;v->target=fe_note(note);v->freq=!e->poly&&was&&e->glide>0?previous:v->target;for(unsigned p=0;p<FE_COUNT;p++)v->p[p]=params[p];
 /* MIDI pitch replaces the base frequency, as in desktop keybed triggers. */
 v->p[FE_FREQ]=v->target;
}
void fe_on(fe_engine *e,unsigned owner,unsigned note){fe_on_params(e,owner,note,e->param,0);}
void fe_owner_params(fe_engine*e,unsigned owner,const float*p,unsigned mask){
 for(unsigned i=0;i<FE_VOICES;i++){fe_voice*v=&e->v[i];if(v->stage&&v->down&&v->owner==owner){
  v->locked=mask;for(unsigned k=0;k<FE_COUNT;k++)if(k!=FE_FREQ)v->p[k]=p[k];
 }}
}
void fe_off(fe_engine *e,unsigned owner){for(unsigned i=0;i<FE_VOICES;i++)if(e->v[i].owner==owner)e->v[i].down=0;}
void fe_release(fe_engine *e){for(unsigned i=0;i<FE_VOICES;i++){e->v[i].down=0;if(e->v[i].stage){e->v[i].stage=4;e->v[i].pos=0;}}}
unsigned fe_count(const fe_engine*e){unsigned n=0;for(unsigned i=0;i<FE_VOICES;i++)n+=e->v[i].stage!=0;return n;}
/* One voice's block. Locals keep the loop free of reloads through v (whose
 * floats could alias p); every arithmetic step matches the original order. */
static void fe_voice_render(const fe_engine*e,fe_voice*v,int32_t*out,unsigned frames){
 const float*p=v->p;
 float cr=ratio(p[FE_CD]+e->bend),mr=ratio(p[FE_MD]);
 unsigned a=(unsigned)(p[FE_A]*(88200.f/127.f)+.5f),d=(unsigned)(p[FE_D]*(88200.f/127.f)+.5f),r=(unsigned)(p[FE_R]*(88200.f/127.f)+.5f);if(!a)a=1;if(!d)d=1;if(!r)r=1;
 float ai=1.f/a,di=1.f/d,ri=1.f-1.f/r,s=p[FE_S]/127.f;
 if(e->glide>0)v->freq+=(v->target-v->freq)*bound(frames/(44.1f+e->glide*88200),0,1);else v->freq=v->target;
 float base=bound(v->freq*cr,.1f,19845),mf=bound((p[FE_MODE]==1?v->freq*p[FE_MOD]:p[FE_MOD])*mr,.1f,19845)/44100.f;
 const unsigned cw=(unsigned)p[FE_CW],mw=(unsigned)p[FE_MW],down=v->down;
 const float fb=p[FE_FB],index=p[FE_INDEX],drive=p[FE_DRIVE],gain=1+drive*20,level=p[FE_LEVEL];
 float car=v->car,mod=v->mod,last=v->last,env=v->env;unsigned stage=v->stage,pos=v->pos;
 for(unsigned k=0;k<frames;k++){
  if(stage==1){env=pos*ai;if(++pos>=a){stage=2;pos=0;env=1;}}
  else if(stage==2){env=1-(1-s)*pos*di;if(++pos>=d){stage=3;pos=0;env=s;}}
  else if(stage==3){env=s;if(!down){stage=4;pos=0;}}
  else if(stage==4){env*=ri;if(++pos>=r||env<=.0001f){stage=0;env=0;}}
  if(!stage)break;
  mod+=mf;if(mod>=1)mod-=1;
  float fm=(fe_wave(mw,mod)+fb*last)*index;
  car+=bound(base+fm,.1f,19845)*(1.f/44100.f);if(car>=1)car-=1;
  float sample=fe_wave(cw,car);last=sample;sample*=env;
  if(drive>0)sample=sat(sample*gain);
  /* Fixed 1/16 headroom; eight 1.5-level voices cannot exceed 0.75 FS. */
  int32_t q=(int32_t)(sample*level*2048);out[k*2]+=q;out[k*2+1]+=q;
 }
 v->car=car;v->mod=mod;v->last=last;v->env=env;v->stage=stage;v->pos=pos;
}
/* Parallel voices: the platform supplies the donor mailbox (audio_worker.h).
 * CPU1 renders every other sounding voice into its own buffer while CPU0
 * renders the rest; CPU0 joins before adding it. Integer sums make the result
 * identical to rendering alone. If CPU1 is retired, that block's CPU1 voices
 * are dropped once and CPU0 renders everything afterwards. */
static int (*fe_hook_submit)(void (*)(void *),void *);
static int (*fe_hook_join)(void);
void fe_worker_hooks(int (*submit)(void (*)(void *),void *),int (*join)(void)){fe_hook_submit=submit;fe_hook_join=join;}
typedef struct {const fe_engine*e;unsigned frames,mask;int32_t out[64];} fe_job;
static fe_job fe_pend;
static unsigned fe_jobs,fe_lost;
static void fe_worker(void *context){fe_job*j=context;for(unsigned k=0;k<j->frames*2;k++)j->out[k]=0;
 for(unsigned vi=0;vi<FE_VOICES;vi++)if(j->mask&(1u<<vi))fe_voice_render(j->e,(fe_voice*)&j->e->v[vi],j->out,j->frames);}
unsigned fe_worker_stats(unsigned which){return which?fe_lost:fe_jobs;}
void fe_render(fe_engine*e,int32_t*out,unsigned frames){
 for(unsigned k=0;k<frames*2;k++)out[k]=0;
 unsigned worker=0,count=0;
 if(fe_hook_submit&&frames<=32)for(unsigned vi=0;vi<FE_VOICES;vi++)if(e->v[vi].stage&&(count++&1))worker|=1u<<vi;
 if(worker){fe_pend.e=e;fe_pend.frames=frames;fe_pend.mask=worker;if(!fe_hook_submit(fe_worker,&fe_pend))worker=0;}
 for(unsigned vi=0;vi<FE_VOICES;vi++)if(e->v[vi].stage&&!(worker&(1u<<vi)))fe_voice_render(e,&e->v[vi],out,frames);
 if(worker){if(fe_hook_join()){++fe_jobs;for(unsigned k=0;k<frames*2;k++)out[k]+=fe_pend.out[k];}else ++fe_lost;}
}
