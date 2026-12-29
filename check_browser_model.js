const assert = require('node:assert/strict');
const fs = require('node:fs');
const path = require('node:path');
const vm = require('node:vm');
const root = __dirname;
const html = fs.readFileSync(path.join(root, 'simulator.html'), 'utf8');
const read = id => html.match(new RegExp('<script id="'+id+'">([\\s\\S]*?)</script>'))[1];
const lines = vm.runInNewContext(read('model')+`
  const test = model();
  'time_ms,adc,raw_mv,mean_mv,alarm\\n' +
    SEQUENCE.map((n,i)=>{const a=test(n);return [i*100,n,a.raw,a.mean,a.alarm].join(',')}).join('\\n')+'\\n'`);
assert.equal(lines,fs.readFileSync(path.join(root, 'demo.csv'),'utf8'));
const elements = {}, classes = new Set(), clicks = {};
const doc={getElementById(id){return elements[id] ||= {value:'',textContent:'',classList:{toggle:(k,on)=>on?classes.add(k):classes.delete(k)},addEventListener:(event,fn)=>{clicks[id+'-'+event]=fn;}}; }};
let tick, exported;
const cx={document:doc,setInterval:fn=>{tick=fn},URL:{createObjectURL:blob=>{exported=blob;return 'blob:test';},revokeObjectURL(){}},Blob,setTimeout:fn=>fn()};
doc.createElement=()=>({click(){}});
vm.runInNewContext(read('model')+read('ui'),cx);
assert.equal(elements.alarm.textContent,'AUS');
clicks['demo-click']();
const demo=lines.trim().split('\n').slice(1);
for(const row of demo){tick();assert.equal(elements.alarm.textContent,row.endsWith(',1')?'AN':'AUS');}
assert.match(elements.plot.innerHTML,/<polyline/);
clicks['reset-click']();
elements.knob.value=1700;
clicks['knob-input']();
for(let i=0;i<5;i++)tick();
assert.equal(elements.alarm.textContent,'AN');
clicks['export-click']();
(async()=>{assert.match(await exported.text(),/^time_ms,adc,raw_mv,mean_mv,alarm\n/);console.log('PASS: replay matches C++; demo, slider, indicator, plot, CSV and reset.');})().catch(err=>{console.error(err);process.exit(1);});
