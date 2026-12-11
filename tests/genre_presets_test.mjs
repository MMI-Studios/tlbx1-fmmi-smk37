// SPDX-License-Identifier: GPL-3.0-only
import assert from 'node:assert/strict';
import fs from 'node:fs';
import {createHash} from 'node:crypto';
const e=new WebAssembly.Instance(new WebAssembly.Module(fs.readFileSync(new URL('../web/fmmi.wasm',import.meta.url)))).exports;
const hash=x=>createHash('sha256').update(JSON.stringify(x)).digest('hex');
const original=["f112ac46113da897ee9a53a62b0952933747a893a52bdc3ae87da8424eaebcaf","f216cf1a902b4aa0769ccb98d70291b87dd18210b773d80178d535d384a015c7","26badfb0737c19ae6953dd7876f2266edd7e8660407d1fafb22ca2c1acc3e445","f74412148ddd49e9b8dbbb7a9c5b1fb4f0b18dcd36d98e824faf634ab4779d15","e6580a0addb44783616b1b3b9878ec094e4703af92c0ce17179784b4420e86bc","bcf55b195e98674ff3fc61f5639970fc8c9509983a2c02afc3038d983e60e2d6","22a90f9b2441ccb6c31bc82c15a705c2980cd40a5c6f3a442bad036a1e23db5e","11c83a4d619721af907d3afcda7877e2effa4ff36b35c4048d6fb2e33b90d632","9180fecf29196ea9561251a47323188986f9454266b6ed8332b98fc1870127c6","37205ec359b633877f2221dc43648d5d9ae621e86e31727f790ed5acb27c03bd","77d84668eefe052470912ce141ea044b640423e0cee6100547e16cd5368b03fd","b2c2236bf23ae928684d075b3a142a9f42ce61151d639daacc1d2a6d53e9c652","7586bb24c09da2b26bf731a5395fa317e2d964d55ee2d9b53aec9aba42e88100","8dd6cb4eaebd3836414403f921cf27aa0cc198433f2c65bdab5ff2915e13569b","7337bd7d896339ec3fb9c2834519e423115572d70424b8a6bf52c18c86a19924","1228d073d6240433afe6f36feba86b75a011a0abc9f53e8a4cd72941346249cb"];
const tempos=[[128,132,126,136,130,124,134,128,138,132,126,140,130,136,124,134],[64,68,72,60,76,66,70,62,80,74,68,72,64,78,66,70],[132,136,138,128,140,134,142,130,136,138,132,144,128,140,134,138]];
const snapshot=()=>({p:Array.from({length:16},(_,k)=>e.vf_get(k)),fx:Array.from({length:7},(_,k)=>e.vf_fx_get(k)),poly:e.vf_setting(2),tempo:e.vf_setting(0),seq:Array.from({length:1024},(_,k)=>e.vf_step(k))});
for(let i=0;i<16;i++){e.af_init();e.vf_preset_load(i);const x=snapshot();if(i<10)x.seq.fill(0);assert.equal(hash(x),original[i],`Bank 1 base sound ${i+1} changed`);assert.ok(Array.from({length:1024},(_,s)=>e.vf_lock_mask(s)).some(Boolean));}
const patterns=new Set(),sounds=new Set();
for(let i=16;i<64;i++){
 e.af_init();assert.equal(e.vf_preset_load(i),1);assert.equal(e.af_control_get(4),0);
 const x=snapshot(),bank=Math.floor(i/16)-1,slot=i%16;
 assert.equal(x.tempo,tempos[bank][slot]);assert.ok(x.p[8]>=0&&x.p[8]<=1);
 sounds.add(hash(x.p));patterns.add(hash(x.seq));
 const root=[4,2,9][bank],scale=bank===1?[0,2,3,5,7,9,10]:[0,2,3,5,7,8,10];
 for(const n of x.seq)if(n)assert.ok(scale.includes((n-1-root+120)%12),`patch ${i}: note ${n-1}`);
 for(let page=0;page<8;page++)assert.ok(x.seq.some((n,k)=>n&&Math.floor((k%128)/16)===page));
 assert.ok(x.seq.some((n,k)=>k%128>=64&&n!==x.seq[k-64]));
 for(let step=0;step<128;step++)assert.ok(Array.from({length:8},(_,l)=>x.seq[l*128+step]).filter(Boolean).length<=3);
 e.af_button(1,1,0);e.af_button(1,0,0); // AC_PLAY
 if(!e.af_control_get(4))throw Error('PLAY test mapping incorrect');
 assert.equal(e.vf_preset_load(i),1);assert.equal(e.af_control_get(4),1);
 let energy=0,peak=0;
 for(let b=0;b<1500;b++){e.af_render(128);const audio=new Float32Array(e.memory.buffer,e.af_output(),256);for(const v of audio){assert.ok(Number.isFinite(v)&&Math.abs(v)<=1);energy+=v*v;peak=Math.max(peak,Math.abs(v));}}
 assert.ok(energy>0.001,`silent sequence ${i}`);
}
assert.equal(patterns.size,48);assert.equal(sounds.size,48);
console.log('FMMI: Bank 1 base-sound fingerprints, revised motion; 48 unique genre sounds/128-step patterns, keys, tempos, transport and rendered audio passed.');

