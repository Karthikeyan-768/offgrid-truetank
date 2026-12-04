#include <WiFi.h>
#include <WebServer.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <OneWire.h>
#include <DallasTemperature.h>

#define PULSE_PIN 4
#define ONE_WIRE_BUS 27

const char* apSSID = "TrueTank_v2";
const char* apPASS = "12345678";

WebServer server(80);
LiquidCrystal_I2C lcd(0x27, 16, 2);
OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature sensors(&oneWire);

volatile uint32_t pulseCount = 0;
float smoothFreq = 0;
float airBaseline = 0;
float currentTemp = 26.4;
String fuelStatus = "Calibrating";

const char INDEX_HTML[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<title>True Tank v2.0</title>
<style>
:root{color-scheme:dark;--bg:#0a0e12;--card:#11181e;--card2:#0c1217;--ink:#e3e9ee;--mut:#8a97a3;--line:#222d36;--brand:#f5a524;--ok:#22c55e;--bad:#ef4444;--c:#64748b;
--sans:Bahnschrift,"Segoe UI",Roboto,system-ui,sans-serif;--mono:Consolas,"SF Mono",Menlo,monospace;--e:cubic-bezier(.22,1,.36,1)}
*{box-sizing:border-box}
html,body{margin:0}
body{background:var(--bg);color:var(--ink);font:15px/1.5 var(--sans);min-height:100vh;overflow-x:hidden}
.bg{position:fixed;inset:0;z-index:-1;pointer-events:none;background-image:linear-gradient(rgba(255,255,255,.03) 1px,transparent 1px),linear-gradient(90deg,rgba(255,255,255,.03) 1px,transparent 1px);background-size:32px 32px}
.bg i{position:absolute;left:-10vmax;top:-18vmax;width:60vmax;height:50vmax;border-radius:50%;background:var(--c);opacity:.16;filter:blur(80px);transition:background 1s;animation:drift 20s ease-in-out infinite alternate}
@keyframes drift{to{transform:translate(14vmax,10vmax) scale(1.1)}}
header{position:sticky;top:0;z-index:5;background:rgba(10,14,18,.8);backdrop-filter:blur(12px);-webkit-backdrop-filter:blur(12px);border-bottom:1px solid var(--line)}
.top{max-width:1180px;margin:0 auto;padding:12px 16px;display:flex;flex-wrap:wrap;gap:10px 18px;align-items:center}
.brand{display:flex;align-items:center;gap:12px;margin-right:auto}
.brand b{display:block;font-size:23px;letter-spacing:.12em;line-height:1}
.brand b span{color:var(--brand)}
.brand b em{font-style:normal;font-size:13px;letter-spacing:.05em;color:var(--mut);margin-left:4px;font-family:var(--mono)}
.brand small{display:block;font-size:11px;letter-spacing:.16em;text-transform:uppercase;color:var(--mut);margin-top:4px}
.logo{width:32px;height:38px;flex:none}
.logo .sh{fill:none;stroke:var(--ink);stroke-width:2}
.logo .rd{stroke:var(--brand);stroke-width:2;stroke-linecap:round}
.fill{fill:var(--c);transition:fill .8s}
.lw{animation:lw 2.6s linear infinite}
@keyframes lw{to{transform:translateX(-20px)}}
.sw{display:flex;align-items:center;gap:9px;cursor:pointer;font-size:14px;color:var(--mut);user-select:none}
.sw input{position:absolute;opacity:0;width:1px;height:1px}
.tr{width:42px;height:24px;border-radius:99px;background:#1b252d;border:1px solid var(--line);position:relative;transition:background .3s}
.tr:after{content:"";position:absolute;left:3px;top:3px;width:16px;height:16px;border-radius:50%;background:var(--mut);transition:transform .35s var(--e),background .3s}
.sw input:checked+.tr{background:color-mix(in srgb,var(--brand) 35%,#1b252d)}
.sw input:checked+.tr:after{transform:translateX(18px);background:var(--brand)}
.sw input:focus-visible+.tr{outline:2px solid var(--brand);outline-offset:2px}
.pill{display:inline-flex;align-items:center;gap:8px;padding:6px 12px;border-radius:99px;font-size:13px;font-weight:600;white-space:nowrap;border:1px solid}
.pill i{width:9px;height:9px;border-radius:50%;background:currentColor;animation:pulse 1.4s infinite}
.pill.ok{color:var(--ok);background:rgba(34,197,94,.1);border-color:rgba(34,197,94,.35)}
.pill.bad{color:var(--bad);background:rgba(239,68,68,.1);border-color:rgba(239,68,68,.4)}
.pill.bad i{animation:blink 1s steps(2) infinite}
.pill.demo{color:var(--brand);background:rgba(245,165,36,.1);border-color:rgba(245,165,36,.4)}
@keyframes pulse{0%{box-shadow:0 0 0 0 currentColor}70%,100%{box-shadow:0 0 0 7px transparent}}
@keyframes blink{50%{opacity:.25}}
main{max-width:1180px;margin:0 auto;padding:16px;display:grid;gap:16px;grid-template-columns:repeat(12,minmax(0,1fr))}
.card{grid-column:span 12;background:var(--card);border:1px solid var(--line);border-radius:18px;padding:18px;min-width:0;animation:rise .7s var(--e) both;animation-delay:calc(var(--i,0)*70ms)}
@keyframes rise{from{opacity:0;transform:translateY(20px)}}
.card h2{margin:0 0 12px;font-size:12px;letter-spacing:.16em;text-transform:uppercase;color:var(--mut);font-weight:600}
.s4{grid-column:span 4}.s7{grid-column:span 7}.s5{grid-column:span 5}
@media(max-width:900px){.s4,.s7,.s5{grid-column:span 12}}
.stale .live{opacity:.5;filter:saturate(.4);transition:opacity .4s,filter .4s}
.alarm{grid-column:span 12;display:none;align-items:center;gap:12px;padding:14px 18px;border-radius:14px;background:rgba(239,68,68,.16);border:1px solid var(--bad);color:#fecaca;font-weight:600;animation:alarm 1.2s ease-in-out infinite}
.alarm.on{display:flex}
.alarm b{font-size:22px;line-height:1}
@keyframes alarm{50%{background:rgba(239,68,68,.34);box-shadow:0 0 28px rgba(239,68,68,.45)}}
.hero{display:grid;grid-template-columns:140px minmax(0,1fr);gap:20px 28px;align-items:center;padding:24px 28px;background:linear-gradient(120deg,color-mix(in srgb,var(--c) 16%,transparent),transparent 60%),var(--card);border-color:color-mix(in srgb,var(--c) 45%,var(--line));transition:border-color .8s}
@media(max-width:560px){.hero{grid-template-columns:1fr;justify-items:center;text-align:center;padding:20px}.hero .row{justify-content:center}}
.eb{font-size:12px;letter-spacing:.2em;text-transform:uppercase;color:var(--c);font-weight:700;margin-bottom:6px;transition:color .8s}
#st{display:block;font-size:clamp(34px,7vw,64px);font-weight:700;line-height:1;letter-spacing:.02em;text-transform:uppercase;color:var(--c);transition:color .8s;word-break:break-word;text-shadow:0 0 30px color-mix(in srgb,var(--c) 40%,transparent)}
#st.sw2{animation:swap .55s var(--e)}
@keyframes swap{from{opacity:.2;transform:translateY(12px);filter:blur(6px)}}
#sd{color:var(--mut);margin:10px 0 0}
.row{display:flex;flex-wrap:wrap;gap:8px;align-items:center;margin-top:12px}
.tag{font-size:12px;padding:4px 10px;border-radius:99px;background:#19232b;color:var(--mut);font-family:var(--mono)}
.tank{width:140px;height:186px}
.tank .gl{fill:none;stroke:var(--mut);stroke-width:2.5;opacity:.6}
.tank .pr{stroke:#c27a3e;stroke-width:4;stroke-linecap:round}
#lq{transition:transform 1.3s var(--e);transform:translateY(150px)}
.w1{animation:wv 3s linear infinite}.w2{animation:wv 5s linear infinite reverse;opacity:.45}
@keyframes wv{to{transform:translateX(-60px)}}
.bb{fill:#fff;opacity:0;animation:bb 3.4s ease-in infinite}
.bb:nth-of-type(2){animation-delay:1.2s}.bb:nth-of-type(3){animation-delay:2.2s}
@keyframes bb{15%{opacity:.6}to{transform:translateY(-110px);opacity:0}}
.dry .bb{display:none}
.k{font-size:13px;color:var(--mut)}
.v{font-family:var(--mono);font-size:34px;font-weight:700;line-height:1.15;margin:4px 0 2px;font-variant-numeric:tabular-nums}
.v small{font-size:15px;color:var(--mut);font-weight:500;margin-left:4px}
.ibar{height:12px;border-radius:99px;background:#19232b;overflow:hidden;margin:10px 0 6px;position:relative}
.ibar i{position:absolute;inset:0 auto 0 0;width:0;border-radius:99px;background:linear-gradient(90deg,#10b981,#f59e0b 55%,#ef4444);background-size:var(--bw,100%) 100%;transition:width .8s var(--e)}
.scale{display:flex;justify-content:space-between;font-size:11px;color:var(--mut)}
canvas{display:block;width:100%;height:260px}
.btn{font:inherit;font-weight:600;cursor:pointer;border-radius:10px;padding:9px 16px;border:1px solid var(--line);background:#19232b;color:var(--ink);transition:transform .18s var(--e),box-shadow .2s}
.btn:hover{transform:translateY(-2px);box-shadow:0 8px 18px rgba(0,0,0,.4)}
.btn:active{transform:scale(.96)}
.btn.p{background:var(--brand);color:#1c1200;border-color:transparent}
.cal{display:grid;grid-template-columns:1fr 1fr;gap:10px;margin:12px 0}
.box{background:var(--card2);border:1px solid var(--line);border-radius:12px;padding:10px 12px}
.box .v{font-size:22px}
table{width:100%;border-collapse:collapse;font-size:14px}
th,td{text-align:left;padding:8px 6px;border-bottom:1px solid var(--line)}
th{font-size:12px;color:var(--mut);font-weight:600}
td.m{font-family:var(--mono)}
tbody tr:first-child{animation:slin .4s var(--e)}
@keyframes slin{from{opacity:0;transform:translateX(-8px)}}
.dot{display:inline-block;width:9px;height:9px;border-radius:50%;margin-right:7px}
.note{font-size:13px;color:var(--mut);margin:10px 0 0}
footer{max-width:1180px;margin:0 auto;padding:16px 16px 30px;color:var(--mut);font-size:13px;display:flex;flex-wrap:wrap;justify-content:space-between;gap:6px}
#toast{position:fixed;left:50%;bottom:22px;transform:translate(-50%,90px);opacity:0;background:var(--ink);color:var(--bg);padding:10px 16px;border-radius:12px;font-size:14px;transition:transform .4s var(--e),opacity .3s;max-width:calc(100% - 32px)}
#toast.on{transform:translate(-50%,0);opacity:1}
@media(prefers-reduced-motion:reduce){,:before,*:after{animation:none!important;transition:none!important}}
</style>
</head>
<body>
<div class="bg"><i></i></div>
<header><div class="top">
  <div class="brand">
    <svg class="logo" viewBox="0 0 34 40" aria-hidden="true"><defs><clipPath id="lc"><rect x="3" y="7" width="28" height="30" rx="6"/></clipPath></defs><g clip-path="url(#lc)"><path class="fill lw" d="M0 21Q5 18 10 21T20 21T30 21T40 21T50 21T60 21V40H0Z"/></g><rect class="sh" x="3" y="7" width="28" height="30" rx="6"/><line class="rd" x1="13" y1="2" x2="13" y2="31"/><line class="rd" x1="21" y1="2" x2="21" y2="31"/></svg>
    <div><b>TRUE <span>TANK</span><em>v2.0</em></b><small>Fuel quality &amp; ethanol blend analyzer</small></div>
  </div>
  <label class="sw"><input type="checkbox" id="demo"><span class="tr"></span>Demo Simulation Mode</label>
  <span class="pill bad" id="pill" role="status"><i></i><span id="pt">Disconnected / Reconnecting...</span></span>
</div></header>

<main id="main">
  <div class="alarm" id="alarm" role="alert"><b>⚠️</b><span>WATER DETECTED. Do not use this fuel. Drain the tank and inspect it before refuelling.</span></div>

  <section class="card hero live" style="--i:0" aria-live="polite">
    <svg class="tank dry" id="tank" viewBox="0 0 120 170" aria-hidden="true">
      <defs><clipPath id="tc"><rect x="12" y="14" width="96" height="148" rx="16"/></clipPath></defs>
      <g clip-path="url(#tc)"><g id="lq">
        <path class="fill w2" d="M0 14Q15 4 30 14T60 14T90 14T120 14T150 14T180 14T210 14V220H0Z"/>
        <path class="fill w1" d="M0 18Q15 10 30 18T60 18T90 18T120 18T150 18T180 18T210 18V220H0Z"/>
        <circle class="bb" cx="40" cy="140" r="3"/><circle class="bb" cx="66" cy="150" r="2.2"/><circle class="bb" cx="84" cy="135" r="2.6"/>
      </g></g>
      <rect class="gl" x="12" y="14" width="96" height="148" rx="16"/>
      <line class="pr" x1="50" y1="2" x2="50" y2="138"/><line class="pr" x1="70" y1="2" x2="70" y2="138"/>
    </svg>
    <div>
      <div class="eb">Fuel status</div>
      <span id="st">Waiting…</span>
      <p id="sd">Waiting for the first reading from the ESP32.</p>
      <div class="row" id="tags"></div>
    </div>
  </section>

  <section class="card s4 live" style="--i:1">
    <div class="k">Capacitance frequency</div>
    <div class="v"><span id="fq">--</span><small>Hz</small></div>
    <div class="k" id="fqn">NE555 output, counted by the ESP32</div>
  </section>
  <section class="card s4 live" style="--i:2">
    <div class="k">Fuel temperature</div>
    <div class="v"><span id="tp">--</span><small>°C</small></div>
    <div class="k" id="tpn">Probe temperature sensor</div>
  </section>
  <section class="card s4 live" style="--i:3">
    <div class="k">Ethanol / contamination index (estimated)</div>
    <div class="v"><span id="ix">--</span><small>%</small></div>
    <div class="ibar"><i id="ib"></i></div>
    <div class="scale"><span>Pure</span><span>E20 range</span><span>Water</span></div>
    <div class="k" id="ixn" style="margin-top:6px">Set the air baseline to enable</div>
  </section>

  <section class="card s7 live" style="--i:4">
    <h2>Frequency, last 40 readings</h2>
    <canvas id="cv" aria-label="Line chart of the last 40 frequency readings"></canvas>
  </section>

  <section class="card s5" style="--i:5">
    <h2>Calibration / tare</h2>
    <div class="k">Hold the clean, dry probe in air, then press <b>Set Air Baseline</b>. Each liquid you dip is then shown as a drop from that baseline.</div>
    <div class="cal">
      <div class="box"><div class="k">Air baseline</div><div class="v" id="bs">--</div></div>
      <div class="box"><div class="k">Drop now</div><div class="v" id="dr">--</div></div>
    </div>
    <div class="row" style="margin-top:0">
      <button class="btn p" id="tare">Set Air Baseline</button>
      <button class="btn" id="clr">Clear</button>
    </div>
    <table style="margin-top:14px"><thead><tr><th>Time</th><th>Sample</th><th>Hz</th><th>Drop</th></tr></thead><tbody id="smp"><tr><td colspan="4" class="k">Dipped samples appear here.</td></tr></tbody></table>
  </section>
</main>
<footer><span><b>TRUE TANK v2.0</b> · ESP32 + NE555 capacitive probe</span><span>Runs offline from the ESP32</span></footer>
<div id="toast" role="status"></div>

<script>
(function(){
'use strict';
var $=function(i){return document.getElementById(i)};
var RM=window.matchMedia&&matchMedia('(prefers-reduced-motion: reduce)').matches;
var POLL=500,TIMEOUT=1500,N=40;
var PETROL_DROP=45,WATER_DROP=90;
var K={
 air:{c:'#64748b',d:'Probe is in open air or the tank is dry.'},
 petrol:{c:'#10b981',d:'Clean petrol. Safe to use.'},
 e20:{c:'#f59e0b',d:'Petrol blended with about 20% ethanol. Check that the vehicle supports E20.'},
 water:{c:'#ef4444',d:'Water contamination detected. Do not use this fuel.'},
 other:{c:'#38bdf8',d:'Status reported by the ESP32.'}
};
function kind(s){s=String(s||'').toLowerCase();
 if(/water/.test(s))return'water';if(/e\s?20|ethanol|blend/.test(s))return'e20';
 if(/petrol|gasoline/.test(s))return'petrol';if(/air|dry/.test(s))return'air';return'other'}
function ls(k,v){try{if(v===undefined)return localStorage.getItem(k);if(v===null)localStorage.removeItem(k);else localStorage.setItem(k,v)}catch(e){}return null}

var st={demo:false,fails:0,busy:false,hist:[],at:0,last:null,kind:'',status:'',cur:null,samples:[],base:null};
function baseKey(){return st.demo?'tt2.base.demo':'tt2.base'}
function loadBase(){var b=parseFloat(ls(baseKey()));st.base=b>0?b:(st.demo?7600:null);showBase()}
function toast(m){var t=$('toast');t.textContent=m;t.classList.add('on');clearTimeout(toast.h);toast.h=setTimeout(function(){t.classList.remove('on')},2600)}

function tween(el,to,dp){
 if(to==null||!isFinite(to)){el._v=null;el.textContent='--';return}
 var from=el._v==null?to:el._v;el._v=to;
 if(RM||from===to){el.textContent=to.toFixed(dp);return}
 var t0=performance.now();cancelAnimationFrame(el._r);
 (function f(n){var k=Math.min(1,(n-t0)/400),e=1-Math.pow(1-k,3);el.textContent=(from+(to-from)*e).toFixed(dp);if(k<1)el._r=requestAnimationFrame(f)})(t0)}

function conn(ok){
 var p=$('pill');
 if(st.demo){p.className='pill demo';$('pt').textContent='Demo simulation'}
 else if(ok){p.className='pill ok';$('pt').textContent='Connected'}
 else{p.className='pill bad';$('pt').textContent='Disconnected / Reconnecting...'}
 $('main').classList.toggle('stale',!ok&&!st.demo&&st.last!=null)}

function get(){
 if(st.demo)return Promise.resolve(sim());
 var c=new AbortController(),t=setTimeout(function(){c.abort()},TIMEOUT);
 return fetch('/data',{cache:'no-store',signal:c.signal}).then(function(r){clearTimeout(t);if(!r.ok)throw new Error('HTTP '+r.status);return r.json()},function(e){clearTimeout(t);throw e})}
function tick(){
 if(st.busy)return;st.busy=true;
 get().then(function(d){
  var f=Number(d&&d.freq);if(!isFinite(f))throw new Error('bad data');
  st.fails=0;conn(true);render(f,d.temp==null?null:Number(d.temp),String(d.status||'Unknown'));
 }).catch(function(){st.fails++;if(st.fails>=2||!st.last)conn(false)})
 .then(function(){st.busy=false})}

var D={i:0,t:0,f:7600,tp:27.6,s:'Air / Dry'};
var SEQ=[['Air / Dry',7600],['Pure Petrol',3825],['Air / Dry',7600],['E20 Blend',2600],['Air / Dry',7600],['Water Detected',700]];
function sim(){
 var n=Date.now();if(!D.t)D.t=n;
 if(n-D.t>6000){D.i=(D.i+1)%SEQ.length;D.t=n}
 var s=SEQ[D.i];D.f+=(s[1]-D.f)*.6;
 D.s=D.f>6000?'Air / Dry':D.f>3200?'Pure Petrol':D.f>1700?'E20 Blend':'Water Detected';
 D.tp+=(28.4-D.tp)*.05+(Math.random()-.5)*.1;
 return{freq:Math.round(D.f*(1+(Math.random()-.5)*.006)),temp:+D.tp.toFixed(1),status:D.s}}

function drop(f){return st.base?(st.base-f)/st.base*100:null}
function render(f,temp,status){
 st.last=f;var k=kind(status),c=K[k];
 if(status!==st.status){
  st.status=status;var e=$('st');e.textContent=status;
  e.classList.remove('sw2');void e.offsetWidth;e.classList.add('sw2');
  $('sd').textContent=c.d;
 }
 if(k!==st.kind){st.kind=k;document.documentElement.style.setProperty('--c',c.c)}
 $('alarm').classList.toggle('on',k==='water');
 var lvl=k==='air'?0:k==='water'?.85:.7;
 $('lq').style.transform='translateY('+(148*(1-lvl)-2)+'px)';$('tank').classList.toggle('dry',lvl===0);

 tween($('fq'),f,0);tween($('tp'),temp,1);
 var dr=drop(f);
 $('dr').textContent=dr==null?'--':dr.toFixed(1)+'%';
 var tags=$('tags');tags.innerHTML='';
 if(dr!=null)addTag(tags,'Drop '+dr.toFixed(1)+'% from air');
 if(temp!=null)addTag(tags,temp.toFixed(1)+' °C');
 if(dr==null||k==='air'){tween($('ix'),dr==null?null:0,0);setBar(0);$('ixn').textContent=dr==null?'Set the air baseline to enable':'No liquid on the probe'}
 else{
  var ix=Math.max(0,Math.min(100,(dr-PETROL_DROP)/(WATER_DROP-PETROL_DROP)*100));
  tween($('ix'),ix,0);setBar(ix);
  $('ixn').textContent=ix<15?'Clean fuel':ix<35?'Low ethanol content':ix<75?'Ethanol blend range':'Water / heavy contamination';
 }
 sample(k,status,f);
 st.hist.push(f);if(st.hist.length>N)st.hist.shift();st.at=performance.now();
}
function addTag(p,t){var s=document.createElement('span');s.className='tag';s.textContent=t;p.appendChild(s)}
function setBar(p){var i=$('ib');i.style.width=p+'%';i.style.setProperty('--bw',(p>0?10000/p:100)+'%')}

function sample(k,status,f){
 if(k==='air'){st.cur=null;st.pn=0;return}
 if(st.ps!==status){st.ps=status;st.pn=0}
 if(++st.pn<3&&(!st.cur||st.cur.s!==status))return;
 if(!st.cur||st.cur.s!==status){st.cur={s:status,k:k,v:[],t:new Date().toLocaleTimeString()};st.samples.unshift(st.cur);if(st.samples.length>6)st.samples.pop()}
 st.cur.v.push(f);if(st.cur.v.length>60)st.cur.v.shift();drawSamples()}
function med(a){var s=a.slice().sort(function(x,y){return x-y}),m=s.length>>1;return s.length%2?s[m]:(s[m-1]+s[m])/2}
function drawSamples(){
 var tb=$('smp');tb.innerHTML='';
 if(!st.samples.length){tb.innerHTML='<tr><td colspan="4" class="k">Dipped samples appear here.</td></tr>';return}
 st.samples.forEach(function(s){
  var a=med(s.v),d=drop(a),tr=document.createElement('tr');
  var c1=document.createElement('td');c1.className='m';c1.textContent=s.t;
  var c2=document.createElement('td'),dot=document.createElement('span');dot.className='dot';dot.style.background=K[s.k].c;c2.appendChild(dot);c2.appendChild(document.createTextNode(s.s));
  var c3=document.createElement('td');c3.className='m';c3.textContent=Math.round(a);
  var c4=document.createElement('td');c4.className='m';c4.textContent=d==null?'--':d.toFixed(1)+'%';
  tr.appendChild(c1);tr.appendChild(c2);tr.appendChild(c3);tr.appendChild(c4);tb.appendChild(tr)})}
function showBase(){$('bs').textContent=st.base?Math.round(st.base)+' Hz':'Not set'}

var cv=$('cv'),g=cv.getContext('2d'),yl=null,yh=null;
function frame(now){
 var dpr=window.devicePixelRatio||1,w=cv.clientWidth,h=cv.clientHeight;
 if(w&&h){
  if(cv.width!==Math.round(w*dpr)||cv.height!==Math.round(h*dpr)){cv.width=Math.round(w*dpr);cv.height=Math.round(h*dpr)}
  g.setTransform(dpr,0,0,dpr,0,0);g.clearRect(0,0,w,h);draw(now,w,h)}
 requestAnimationFrame(frame)}
function draw(now,w,h){
 var H=st.hist,col=getComputedStyle(document.documentElement).getPropertyValue('--c').trim()||'#64748b';
 g.font='11px '+getComputedStyle(document.body).getPropertyValue('--mono');
 if(!H.length){g.fillStyle='#8a97a3';g.textAlign='center';g.fillText('Waiting for readings'+'...'.slice(0,1+Math.floor(now/400)%3),w/2,h/2);return}
 var lo=Math.min.apply(null,H),hi=Math.max.apply(null,H);
 if(st.base){lo=Math.min(lo,st.base);hi=Math.max(hi,st.base)}
 var pad=Math.max(50,(hi-lo)*.15);lo-=pad;hi+=pad;
 if(yl==null||RM){yl=lo;yh=hi}else{yl+=(lo-yl)*.12;yh+=(hi-yh)*.12}
 var L=50,R=12,T=10,B=10,pw=w-L-R,ph=h-T-B,step=pw/(N-1);
 var p=RM?1:Math.min(1,(now-st.at)/POLL),sh=(1-(1-Math.pow(1-p,3)))*step;
 var X=function(i){return L+pw-(H.length-1-i)*step+sh},Y=function(v){return T+ph*(1-(v-yl)/(yh-yl))};
 g.strokeStyle='#222d36';g.fillStyle='#8a97a3';g.textAlign='right';g.lineWidth=1;
 for(var k=0;k<=4;k++){var v=yl+(yh-yl)*k/4,y=Y(v);g.beginPath();g.moveTo(L,y);g.lineTo(w-R,y);g.stroke();g.fillText(Math.round(v),L-8,y+4)}
 if(st.base){var by=Y(st.base);g.setLineDash([6,5]);g.strokeStyle='#f5a524';g.beginPath();g.moveTo(L,by);g.lineTo(w-R,by);g.stroke();g.setLineDash([]);g.fillStyle='#f5a524';g.textAlign='left';g.fillText('Air baseline',L+6,by-6)}
 g.save();g.beginPath();g.rect(L,0,pw,h);g.clip();
 var pts=H.map(function(v,i){return[X(i),Y(v)]});
 function path(){g.moveTo(pts[0][0],pts[0][1]);
  for(var i=1;i<pts.length-1;i++){var mx=(pts[i][0]+pts[i+1][0])/2,my=(pts[i][1]+pts[i+1][1])/2;g.quadraticCurveTo(pts[i][0],pts[i][1],mx,my)}
  if(pts.length>1){var e=pts[pts.length-1];g.lineTo(e[0],e[1])}}
 var gr=g.createLinearGradient(0,T,0,h);gr.addColorStop(0,col+'55');gr.addColorStop(1,col+'00');
 g.beginPath();path();g.lineTo(pts[pts.length-1][0],h);g.lineTo(pts[0][0],h);g.closePath();g.fillStyle=gr;g.fill();
 g.beginPath();path();g.strokeStyle=col;g.lineWidth=2.5;g.lineJoin='round';g.stroke();
 var hd=pts[pts.length-1],q=RM?0:(now%1400)/1400;
 g.beginPath();g.arc(hd[0],hd[1],4+q*12,0,7);g.fillStyle=col+Math.round(90*(1-q)).toString(16).padStart(2,'0');g.fill();
 g.beginPath();g.arc(hd[0],hd[1],4.5,0,7);g.fillStyle=col;g.fill();
 g.restore()}
requestAnimationFrame(frame);

$('demo').onchange=function(){
 st.demo=this.checked;st.fails=0;st.hist=[];st.samples=[];st.cur=null;st.last=null;st.status='';st.kind='';yl=null;
 D.i=0;D.t=0;D.f=7600;D.s='Air / Dry';
 loadBase();drawSamples();conn(st.demo);tick()};
$('tare').onclick=function(){
 if(st.last==null){toast('No reading yet. Connect to the ESP32 or turn on demo mode.');return}
 st.base=st.last;ls(baseKey(),String(st.base));showBase();drawSamples();
 toast('Air baseline set to '+Math.round(st.base)+' Hz')};
$('clr').onclick=function(){st.base=null;ls(baseKey(),null);showBase();drawSamples();$('dr').textContent='--';toast('Baseline cleared')};

loadBase();conn(false);tick();setInterval(tick,POLL);
})();
</script>
</body>
</html>
)rawliteral";

void IRAM_ATTR countPulse() {
  pulseCount++;
}

uint32_t readStableFreqHz() {
  uint32_t samples[5];
  for (int i = 0; i < 5; i++) {
    uint32_t startMicros = micros();
    noInterrupts();
    pulseCount = 0;
    interrupts();

    delay(20);

    noInterrupts();
    uint32_t count = pulseCount;
    uint32_t elapsed = micros() - startMicros;
    interrupts();

    samples[i] = (uint32_t)((count * 1000000ULL) / elapsed);
  }

  for (int i = 0; i < 4; i++) {
    for (int j = i + 1; j < 5; j++) {
      if (samples[j] < samples[i]) {
        uint32_t tmp = samples[i];
        samples[i] = samples[j];
        samples[j] = tmp;
      }
    }
  }
  return samples[2];
}

String classifyByDrop(float dropHz) {
  if (dropHz < 800)   return "Air / Dry";
  if (dropHz < 4500)  return "Pure Petrol";
  if (dropHz < 12000) return "E20 Blend";
  return "Water Detected";
}

void handleRoot() {
  server.send_P(200, "text/html", INDEX_HTML);
}

void handleData() {
  int drop = (int)(airBaseline - smoothFreq);
  String json = "{";
  json += "\"freq\":" + String((int)smoothFreq) + ",";
  json += "\"base\":" + String((int)airBaseline) + ",";
  json += "\"drop\":" + String(drop) + ",";
  json += "\"temp\":" + String(currentTemp, 1) + ",";
  json += "\"status\":\"" + fuelStatus + "\"";
  json += "}";
  server.send(200, "application/json", json);
}

void setup() {
  Serial.begin(115200);

  Wire.begin(21, 22);
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Keep Probe Dry!");
  lcd.setCursor(0, 1);
  lcd.print("Zeroing Air...");

  sensors.begin();

  pinMode(PULSE_PIN, INPUT);
  attachInterrupt(digitalPinToInterrupt(PULSE_PIN), countPulse, RISING);

  delay(500);
  float sum = 0;
  for (int i = 0; i < 10; i++) {
    sum += readStableFreqHz();
  }
  airBaseline = sum / 10.0;
  smoothFreq = airBaseline;

  WiFi.softAP(apSSID, apPASS);
  server.enableCORS(true);
  server.on("/", HTTP_GET, handleRoot);
  server.on("/data", HTTP_GET, handleData);
  server.begin();

  lcd.clear();
}

void loop() {
  server.handleClient();

  static unsigned long lastRead = 0;
  if (millis() - lastRead >= 400) {
    lastRead = millis();

    uint32_t rawHz = readStableFreqHz();
    float candidate = (0.2 * rawHz) + (0.8 * smoothFreq);
    if (abs(candidate - smoothFreq) > 25) {
      smoothFreq = candidate;
    }

    detachInterrupt(digitalPinToInterrupt(PULSE_PIN));
    sensors.requestTemperatures();
    float t = sensors.getTempCByIndex(0);
    attachInterrupt(digitalPinToInterrupt(PULSE_PIN), countPulse, RISING);
    if (t != DEVICE_DISCONNECTED_C) currentTemp = t;

    float dropHz = airBaseline - smoothFreq;
    fuelStatus = classifyByDrop(dropHz);

    lcd.setCursor(0, 0);
    lcd.print(fuelStatus + "        ");

    lcd.setCursor(0, 1);
    lcd.print("D:");
    lcd.print((int)dropHz);
    lcd.print(" T:");
    lcd.print(currentTemp, 1);
    lcd.print("C   ");
  }
}