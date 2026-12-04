// SPDX-License-Identifier: GPL-3.0-only
import assert from 'node:assert/strict';
import fs from 'node:fs/promises';
const messages=[];let Processor;
globalThis.AudioWorkletProcessor=class{constructor(){this.port={postMessage:m=>messages.push(m)};}};
globalThis.registerProcessor=(name,type)=>{assert.equal(name,'fmmi');Processor=type;};
await import('../web/worklet.js');
const module=await WebAssembly.compile(await fs.readFile(new URL('../web/fmmi.wasm',import.meta.url)));
const p=new Processor({processorOptions:{module}});
const save=()=>{p.command(['save']);return messages.findLast(m=>m.type==='project').data;};
const tap=b=>{p.command(['button',b,1,0]);p.command(['button',b,0,0]);};
const initial=save(),changed=structuredClone(initial);
changed.params[4]=1;changed.params[5]=2;changed.params[11]=0;changed.params[12]=0;changed.params[13]=127;
changed.steps[1023]=70;changed.settings=[93,1,1,65535,100,8];changed.fx=[12,30,40,50,104,0,0];
p.command(['load',changed]);assert.deepEqual(save(),{...changed,params:changed.params.map(Math.fround)});
for(const bad of [{...changed,params:[NaN,...changed.params.slice(1)]},{...changed,settings:[93,1,1,65535,100,9]},{...changed,fx:[999,0,0,0,104,0,0]},{...changed,format:'void-seed-project'}]){const before=save();p.command(['load',bad]);assert.equal(messages.at(-1).type,'error');assert.deepEqual(save(),before);}
const out=[[new Float32Array(128),new Float32Array(128)]];let peak=0;
for(let i=0;i<8;i++)p.command(['key',48+i,100]);
for(let b=0;b<4000;b++){p.process([],out);for(const channel of out[0])for(const v of channel){assert(Number.isFinite(v)&&Math.abs(v)<=.75);peak=Math.max(peak,Math.abs(v));}}
assert(peak>.01);tap(10);assert.equal(messages.at(-1).state.knobLabels[0],'DISTORTION');tap(9);tap(15);assert.equal(messages.at(-1).state.knobLabels[0],'FEEDBACK');
p.command(['button',0,1,0]);tap(3);const first=save();tap(3);assert.notDeepEqual(save().params,first.params);p.command(['button',0,0,0]);
tap(11);p.command(['button',0,1,0]);tap(15);p.command(['button',0,0,0]);assert.equal(messages.at(-1).state.ui.lane,1);
tap(1);assert(messages.at(-1).state.buttonLights&(1<<16));tap(1);assert(!(messages.at(-1).state.buttonLights&(1<<16)));
console.log('FMMI WASM: bounded eight-note FX audio, project round-trip/rejection, lane/parameter navigation, LEDs and randomization passed');
