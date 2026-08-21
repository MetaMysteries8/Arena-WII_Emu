import fs from 'node:fs';import assert from 'node:assert/strict';import {WiiWebEmulator} from './core.js';
function run(name){const e=new WiiWebEmulator();e.loadDol(fs.readFileSync(`../homebrew/bin/${name}.dol`));return [e,e.run(1000)];}
let [e,s]=run('cpu_mailbox');assert.equal(s.instructions,9);assert.equal(s.mailbox,378);
[e,s]=run('memory_alias');assert.equal(s.instructions,12);assert.equal(s.mailbox,0xdecafbad);
[e,s]=run('gx_showcase');assert.equal(s.instructions,93);assert.equal(s.gx.drawCalls,2);assert.equal(s.gx.vertices,9);assert.equal(s.gx.triangles,2);assert.equal(s.gx.lines,4);assert.ok(e.gx.rgba.some(x=>x!==0));
console.log('WEB TEST: 3 DOLs executed; CPU, MEM1 aliases, GX canvas framebuffer PASS');
