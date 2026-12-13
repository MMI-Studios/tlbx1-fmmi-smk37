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
assert.equal(messages.find(m=>m.type==='meta').ranges[8][1],1);
const legacy=structuredClone(initial);legacy.version=1;delete legacy.locks;legacy.params[8]=600;
p.command(['load',legacy]);assert.equal(save().params[8],1);assert.equal(legacy.params[8],600);
p.command(['param',8,.125]);assert.equal(save().params[8],.125);
p.command(['param',8,2000]);assert.equal(save().params[8],.125);
p.command(['load',initial]);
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

// Automation round-trip, strict atomic rejection and legacy removal of stale locks.
p.command(['lock',1023,8,.637,1]);p.command(['lock',0,5,1.234,1]);
const motion=save();assert.equal(motion.version,2);assert.equal(motion.locks.length,2);
p.command(['load',initial]);assert.equal(save().locks.length,0);
p.command(['load',motion]);assert.deepEqual(save(),motion);
for(const locks of [[[1024,8,.1]],[[0,8,NaN]],[[0,4,.5]],[[0,8,.1],[0,8,.2]],[[0,1,440]]]){
 const before=save();p.command(['load',{...motion,locks}]);assert.equal(messages.at(-1).type,'error');assert.deepEqual(save(),before);
}
p.command(['load',legacy]);assert.equal(save().locks.length,0);assert.equal(save().params[8],1);
tap(2);assert(messages.at(-1).state.recording);assert(messages.at(-1).state.buttonLights&(1<<17));tap(2);
console.log('FMMI automation: v2 round-trip, invalid-lock atomic rejection, v1 migration and REC LED passed');


const {checkPatchStorage}=await import('./patch_worklet_check.mjs');
checkPatchStorage(p,messages);
