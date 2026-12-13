/* SPDX-License-Identifier: GPL-3.0-only */
#include "automation.h"
#ifdef AF_HARDWARE
#define POOL __attribute__((section(".pool")))
#else
#define POOL
#endif
static uint16_t values[1024][FE_COUNT] POOL;
static uint16_t masks[1024] POOL;
void fa_reset(void){for(unsigned i=0;i<1024;i++)masks[i]=0;}
unsigned fa_mask(unsigned s){return s<1024?masks[s]:0;}
float fa_get(unsigned s,unsigned p){
 if(s>=1024||p>=FE_COUNT)return 0;
 float t=values[s][p]/65535.f;
 if(p==FE_MOD)return t<=.5f?.1f+t*31.8f:16+(t-.5f)*39968;
 if(p==FE_CW||p==FE_MW||p==FE_MODE)return (float)values[s][p];
 return fe_min[p]+t*(fe_max[p]-fe_min[p]);
}
int fa_set(unsigned s,unsigned p,float v,int enabled){
 if(s>=1024||p>=FE_COUNT||p==FE_FREQ)return 0;
 if(!enabled){masks[s]&=~(1u<<p);return 1;}
 if(!(v>=fe_min[p]&&v<=fe_max[p]))return 0;
 if((p==FE_CW||p==FE_MW||p==FE_MODE)&&v!=(float)(unsigned)v)return 0;
 float t=(v-fe_min[p])/(fe_max[p]-fe_min[p]);
 if(p==FE_MOD)t=v<=16?(v-.1f)/31.8f:.5f+(v-16)/39968;
 values[s][p]=(uint16_t)(t*65535+.5f);
 if(p==FE_CW||p==FE_MW||p==FE_MODE)values[s][p]=(uint16_t)v;
 masks[s]|=1u<<p;return 1;
}
void fa_values(unsigned s,const float*base,float*out){
 unsigned mask=fa_mask(s);
 for(unsigned p=0;p<FE_COUNT;p++)out[p]=mask&(1u<<p)?fa_get(s,p):base[p];
 if(out[FE_MODE]==1&&out[FE_MOD]>16)out[FE_MOD]=16;
}
