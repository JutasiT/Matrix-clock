#include "web.h"
#include "config.h"
#include "settings.h"
#include "app.h"
#include "display.h"
#include "sensors.h"
#include "weather.h"
#include "online.h"
#include "faces.h"
#include "anim.h"
#include <WiFi.h>
#include <WebServer.h>
#include <HTTPUpdateServer.h>
#include <ArduinoJson.h>

static WebServer server(80);
static HTTPUpdateServer updater;   // firmware upload at /update (also used by the page)

// ---------------------------------------------------------------- page
// One self-contained page (no internet needed): live preview, apps, faces,
// modes, timer, messages, settings and firmware update with progress.
static const char PAGE[] PROGMEM = R"HTML(<!DOCTYPE html>
<html><head><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1">
<title>Matrix clock</title>
<style>
:root{--bg:#0e0f12;--card:#181a20;--line:#2a2d36;--ink:#e9eaee;--mut:#9aa0ab;--acc:#ff9a3c}
*{box-sizing:border-box}body{font:15px system-ui,sans-serif;background:var(--bg);color:var(--ink);margin:0}
main{max-width:720px;margin:0 auto;padding:12px}
h1{font-size:19px;margin:4px 0 10px;display:flex;justify-content:space-between;align-items:baseline}h1 small{color:var(--mut);font-size:12px;font-weight:400}
.card{background:var(--card);border:1px solid var(--line);border-radius:10px;padding:12px;margin:0 0 12px}
.card h2{font-size:13px;text-transform:uppercase;letter-spacing:.06em;color:var(--mut);margin:0 0 8px}
canvas{width:100%;image-rendering:pixelated;background:#000;border-radius:6px;display:block}
.row{display:flex;flex-wrap:wrap;gap:6px}
button{font:inherit;padding:9px 12px;border:1px solid var(--line);border-radius:8px;background:#23262e;color:var(--ink);cursor:pointer}
button.on{background:var(--acc);border-color:var(--acc);color:#111;font-weight:600}
button.big{font-size:20px;min-width:56px}
input,select{font:inherit;background:#101216;color:var(--ink);border:1px solid var(--line);border-radius:6px;padding:6px;width:120px}
input[type=checkbox]{width:auto}input[type=range]{width:100%}
label{display:flex;justify-content:space-between;align-items:center;gap:8px;padding:5px 0;border-bottom:1px solid #20232a}
details summary{cursor:pointer;color:var(--acc);padding:6px 0}
#st{font-size:13px;color:var(--mut);line-height:1.6;margin-top:8px}
.bar{height:10px;background:#101216;border-radius:5px;overflow:hidden;margin:8px 0}.bar i{display:block;height:100%;width:0;background:var(--acc)}
.note{font-size:12px;color:var(--mut)}
</style></head><body><main>
<h1>Matrix clock <small id="ver"></small></h1>

<div class="card"><canvas id="cv" width="480" height="160"></canvas><div id="st">loading...</div></div>

<div class="card"><h2>App (knob 1)</h2><div class="row" id="apps"></div>
<h2 style="margin-top:12px">App control (knob 2) <span id="detail" style="text-transform:none;color:var(--ink)"></span></h2>
<div class="row"><button class="big" onclick="ctl('turn=-1')">&#9664;</button><button class="big" onclick="ctl('press=1')">&#9679;</button><button class="big" onclick="ctl('turn=1')">&#9654;</button></div>
<div id="extra"></div></div>

<div class="card"><h2>Mode</h2><div class="row" id="modes"></div>
<h2 style="margin-top:12px">Brightness offset <span id="bov"></span></h2>
<input id="bo" type="range" min="-8" max="8" oninput="bov.textContent=this.value" onchange="post('/api/bright?offset='+this.value)"></div>

<div class="card"><h2>Event animations (preview)</h2><div class="row">
<button onclick="post('/api/anim?s=0')">Rain</button><button onclick="post('/api/anim?s=1')">Sparkle</button><button onclick="post('/api/anim?s=2')">Ripple</button>
<button onclick="post('/api/anim?s=3')">Wipe</button><button onclick="post('/api/anim?s=4')">Sunrise</button><button onclick="post('/api/anim?s=5')">TV off</button><button onclick="post('/api/anim?s=6')">Sleepy</button></div>
<p class="note">Played automatically when someone arrives (rain, sparkle, ripple, wipe), the light goes on (sunrise, sparkle, ripple) or off (TV off, sleepy). Never in movie or night mode.</p></div>

<div class="card"><h2>Message on the clock</h2>
<div class="row"><input id="msg" style="flex:1;min-width:160px" maxlength="60" placeholder="e.g. Dinner is ready"><input id="mcol" type="color" value="#ffc040" style="width:50px">
<label style="border:0"><input id="mst" type="checkbox"> keep</label><button onclick="send()">Send</button><button onclick="post('/api/dismiss')">Dismiss all</button></div></div>

<div class="card"><h2>Settings</h2><form id="sf" onsubmit="return false"></form>
<div class="row" style="margin-top:10px"><button class="on" onclick="save()">Save settings</button>
<button onclick="post('/api/test?on=1')">Test pattern on</button><button onclick="post('/api/test?on=0')">off</button>
<button onclick="post('/api/weather')">Refresh weather</button></div></div>

<div class="card"><h2>Firmware update (over Wi-Fi)</h2>
<p class="note">Build in Arduino IDE with <i>Sketch &gt; Export Compiled Binary</i>, then pick <b>matrix_clock.ino.bin</b> here. The clock restarts when done. Never plug in USB while the 5 V supply is on.</p>
<div class="row"><input id="fw" type="file" accept=".bin" style="flex:1;width:auto"><button onclick="upload()">Upload</button></div>
<div class="bar"><i id="pb"></i></div><div id="us" class="note"></div>
<details><summary>System</summary><div class="row"><button onclick="if(confirm('Restart the clock?'))post('/api/restart')">Restart</button>
<button onclick="if(confirm('Erase ALL settings incl. Wi-Fi?'))post('/api/factory')">Factory reset</button></div>
<p class="note" id="sys"></p></details></div>

<script>
const W=%W%,H=%H%;
const APPS=['Clock','Weather','Indoor','Timer','Stopwatch','Music','Metro','Stocks','Air','Countdown','Life','Auto'];
const FACES=['Classic','Full','Cut-out','Fill','Orbit','Info','Detail'],THEMES=['Custom','Ice','Mint','Berry','Rainbow'];
const WV=['Now','12 hours','Forecast'],IV=['Now','12 h graph'],MS=['Bars','Mirror','Waterfall'],MP=['Classic','Ocean','Sunset','Rainbow'];
const MODES=['auto','active','movie','night','off'];
const F=[
['Wi-Fi & place'],["ssid","Wi-Fi name","t"],["pass","Wi-Fi password (blank = keep)","p"],["lat","Latitude","n"],["lon","Longitude","n"],["tz","Time zone (POSIX)","t"],["lang","Language","s",["English","Magyar (no accents)"]],["otaPass","Update password (blank = keep, - = none)","p"],
['Look'],["colTime","Clock colour (Custom theme)","c"],["colText","Text colour","c"],["colMovie","Movie colour","c"],["colNight","Night colour","c"],
['Brightness & power'],["briMin","Active, dark room (1-255)","n"],["briMax","Active, bright room","n"],["briMovie","Movie","n"],["briNight","Night","n"],["maxMilliamps","Current cap mA (max 8000)","n"],
['Automatic modes'],["awayDelayS","Off after nobody seen (s)","n"],["autoMovie","Auto movie mode","b"],["movieLuxOn","Movie below lux","n"],["movieLuxOff","Leave movie above lux","n"],
["autoNight","Auto night mode","b"],["nightStartT","Night from","h"],["nightEndT","Night until","h"],["micPresence","Sound counts as presence","b"],["animations","Animations (arrive, lights on/off)","b"],["rainAlert","Rain soon alert","b"],
['Auto app carousel (seconds, 0 = skip)'],["pgClock","Clock","n"],["pgWeather","Weather now","n"],["pgForecast","Weather 12 h","n"],["pgIndoor","Indoor","n"],["pgDate","Info (date)","n"],
['Apps on the left knob'],["am1","Weather","b"],["am2","Indoor","b"],["am3","Timer","b"],["am4","Stopwatch","b"],["am5","Music","b"],["am6","Metro / transit","b"],["am7","Stocks","b"],["am8","Air quality","b"],["am9","Countdown","b"],["am10","Game of Life","b"],["am11","Auto carousel","b"],
['Sound (optional buzzer)'],["sound","Sound on","b"],["buzVol","Volume","s",["Off","Quiet","Medium","Loud"]],["keyClick","Click on knob turns","b"],
['Metro / transit (BKK FUTAR)'],["bkkKey","API key (free, opendata.bkk.hu; blank = keep, - = remove)","p"],["bkkStop","Stop ID","t"],["bkkFilter","Only headsigns containing","t"],["bkkLabel","Badge text","t"],
['Stocks (Finnhub)'],["fhKey","API key (free, finnhub.io; blank = keep, - = remove)","p"],["stocks","Symbols, comma separated","t"],
['Countdown'],["cdName","Name","t"],["cdMonth","Month","n"],["cdDay","Day","n"],
['Indoor sensor'],["tempOffset","Temperature correction (C)","n"],
['Panel layout (use the test pattern)'],["colMajor","Pixels run in columns","b"],["serpentine","Zigzag wiring","b"],["flipX","Flip X","b"],["flipY","Flip Y","b"],["chainRev","Data enters right panel","b"],["altFlip","Every 2nd panel rotated","b"]];
const hex=v=>'#'+(v>>>0).toString(16).padStart(6,'0');
const hm=m=>String(Math.floor(m/60)).padStart(2,'0')+':'+String(m%60).padStart(2,'0');
let S={},last={};
async function post(u){await fetch(u,{method:'POST'});tick()}
function ctl(q){post('/api/ctl?'+q)}
function view(k,v){post('/api/view?'+k+'='+v)}
function btns(list,cur,fn){return list.map((n,i)=>'<button class="'+(i==cur?'on':'')+'" onclick="'+fn+'('+i+')">'+n+'</button>').join('')}
async function load(){S=await (await fetch('/api/settings')).json();let h='';
 F.forEach((r,ix)=>{if(r.length==1){h+='<details><summary>'+r[0]+'</summary>';return}
  const [k,l,t,o]=r;let v=S[k];if(t=='h')v=hm(S[k.slice(0,-1)]);if(k.startsWith('am'))v=(S.appMask>>>(+k.slice(2)))&1;
  h+='<label>'+l+(t=='b'?'<input type=checkbox name='+k+(v?' checked':'')+'>':t=='c'?'<input type=color name='+k+' value='+hex(v)+'>':
  t=='s'?'<select name='+k+'>'+o.map((x,i)=>'<option value='+i+(i==v?' selected':'')+'>'+x+'</option>').join('')+'</select>':
  '<input name='+k+(t=='p'?' type=password':t=='h'?' type=time':'')+' value="'+(v??'')+'">')+'</label>';
  const nx=F[ix+1];if(!nx||nx.length==1)h+='</details>'});
 sf.innerHTML=h;bo.value=S.briOffset;bov.textContent=S.briOffset}
async function save(){const p=new URLSearchParams();let am=1;for(const r of F){if(r.length==1)continue;const [k,l,t]=r;const e=sf.elements[k];
 if(k.startsWith('am')){if(e.checked)am|=1<<(+k.slice(2));continue}
 if(t=='h'){const [a,b]=e.value.split(':');p.append(k.slice(0,-1),(+a)*60+(+b));continue}
 p.append(k,t=='b'?(e.checked?1:0):t=='c'?parseInt(e.value.slice(1),16):e.value)}
 p.append('appMask',am>>>0);const r=await fetch('/api/settings',{method:'POST',body:p});alert(await r.text());load()}
function send(){if(!msg.value)return;post('/api/notify?text='+encodeURIComponent(msg.value)+'&color='+mcol.value.slice(1)+'&sticky='+(mst.checked?1:0));msg.value=''}
function vb(k,list,cur){return '<div class="row">'+list.map((n,i)=>'<button class="'+(i==cur?'on':'')+'" onclick="view(\''+k+'\','+i+')">'+n+'</button>').join('')+'</div>'}
const h2=t=>'<h2 style="margin-top:12px">'+t+'</h2>';
function extraHtml(s){
 if(s.app==0)return h2('Face')+vb('face',FACES,s.face)+h2('Colour')+vb('theme',THEMES,s.theme);
 if(s.app==1)return h2('View')+vb('wView',WV,s.wView);
 if(s.app==2)return h2('View')+vb('iView',IV,s.iView);
 if(s.app==3)return h2('Timer')+'<div class="row">'+[1,3,5,10,15,30,60].map(m=>'<button onclick="post(\'/api/timer?min='+m+'\')">'+m+' min</button>').join('')+
  '<button onclick="post(\'/api/timer?action=pause\')">Start / pause</button><button onclick="post(\'/api/timer?action=stop\')">Stop</button></div>';
 if(s.app==4)return h2('Stopwatch')+'<div class="row"><button onclick="post(\'/api/sw?action=start\')">Start / stop</button><button onclick="post(\'/api/sw?action=lap\')">Lap</button><button onclick="post(\'/api/sw?action=reset\')">Reset</button></div>';
 if(s.app==5)return h2('Style')+vb('mStyle',MS,s.mStyle)+h2('Palette')+vb('mPal',MP,s.mPal);
 if(s.app==6)return '<p class="note">Next 3 departures. Needs a free BKK API key (Settings &gt; Metro). Knob 2 press = refresh.</p>';
 if(s.app==7)return '<p class="note">Turn knob 2 for the next symbol. Needs a free Finnhub key (Settings &gt; Stocks).</p>';
 if(s.app==8)return '<p class="note">European air quality index and PM2.5 from open-meteo, every 30 min.</p>';
 if(s.app==9)return '<p class="note">Days until the date under Settings &gt; Countdown.</p>';
 if(s.app==10)return '<p class="note">Conway\'s Game of Life. Knob 2: turn = speed, press = new random start.</p>';
 return '<p class="note">Rotates clock, weather, indoor and date. Durations are under Settings.</p>'}
async function tick(){try{const s=await (await fetch('/api/state')).json();
 const key=[s.app,s.sw,s.face,s.theme,s.wView,s.iView,s.mStyle,s.mPal].join();
 if(key!=last.key){apps.innerHTML=btns(APPS,s.app,'selApp');extra.innerHTML=extraHtml(s);last.key=key}
 modes.innerHTML=MODES.map(m=>'<button class="'+(s.force==m?'on':'')+'" onclick="post(\'/api/mode?m='+m+'\')">'+m+'</button>').join('');
 detail.textContent=s.detail;ver.textContent='v'+s.fw;
 st.innerHTML='Mode <b>'+s.mode+'</b> ('+s.force+') · '+(s.present?'someone here':'nobody')+(s.radar?'':' (no radar)')+
 ' · light '+(s.lux<0?'n/a':s.lux.toFixed(1)+' lx')+' · sound '+s.db.toFixed(0)+' dB'+
 (s.tin!=null?' · inside '+s.tin.toFixed(1)+'°C '+(s.hin??0).toFixed(0)+'%':'')+
 '<br>Outside '+(s.wOk?s.wTemp.toFixed(1)+'°C':'no weather yet')+' · brightness '+s.bri+' · alerts '+s.alerts+
 (s.swMs?' · stopwatch '+(s.swMs/1000).toFixed(1)+' s':'')+(s.timer?' · timer '+Math.floor(s.timer/60)+':'+String(s.timer%60).padStart(2,'0')+(s.tPaused?' (paused)':''):'');
 sys.textContent=s.ip+' · '+s.climate+' sensor · free heap '+s.heap+' B · up '+Math.floor(s.up/3600)+' h';
 const fr=await (await fetch('/api/frame')).text();const c=cv.getContext('2d');const px=cv.width/W;
 c.fillStyle='#000';c.fillRect(0,0,cv.width,cv.height);
 for(let y=0;y<H;y++)for(let x=0;x<W;x++){const v=fr.substr((y*W+x)*6,6);if(v!='000000'){c.fillStyle='#'+v;c.fillRect(x*px+1,y*px+1,px-2,px-2)}}
}catch(e){}}
function selApp(i){post('/api/app?i='+i)}
function upload(){const f=fw.files[0];if(!f){us.textContent='Pick a .bin file first';return}
 const fd=new FormData();fd.append('update',f,f.name);const x=new XMLHttpRequest();
 x.upload.onprogress=e=>{pb.style.width=(e.loaded/e.total*100)+'%';us.textContent='Uploading '+Math.round(e.loaded/e.total*100)+'%'};
 x.onload=()=>{us.textContent=x.status==200?'Done. The clock restarts; this page reloads in 15 s.':'Failed: '+x.status+' '+x.responseText;if(x.status==200)setTimeout(()=>location.reload(),15000)};
 x.onerror=()=>us.textContent='Upload failed (connection lost)';
 const pw=S.otaSet?prompt('Update password'):null;x.open('POST','/update',true,pw?'admin':undefined,pw||undefined);x.send(fd)}
load();tick();setInterval(tick,1000);
</script></main></body></html>)HTML";

// ---------------------------------------------------------------- helpers
static void ok(const char* msg = "ok") { server.send(200, "text/plain", msg); }
static bool argBool(const char* n) { return server.arg(n) == "1" || server.arg(n) == "on" || server.arg(n) == "true"; }

static void handleSettingsPost() {
  bool wifiChanged = false, otaChanged = false;
  if (server.hasArg("ssid") && server.arg("ssid") != cfg.ssid) { cfg.ssid = server.arg("ssid"); wifiChanged = true; }
  if (server.hasArg("pass") && server.arg("pass").length() && server.arg("pass") != cfg.pass) { cfg.pass = server.arg("pass"); wifiChanged = true; }
  if (server.hasArg("otaPass") && server.arg("otaPass").length()) {
    cfg.otaPass = server.arg("otaPass") == "-" ? "" : server.arg("otaPass");
    otaChanged = true;
  }
  if (server.hasArg("tz")) { cfg.tz = server.arg("tz"); setenv("TZ", cfg.tz.c_str(), 1); tzset(); }
#define NUM(n, lo, hi) if (server.hasArg(#n)) cfg.n = constrain(server.arg(#n).toFloat(), lo, hi);
#define BOOL(n) if (server.hasArg(#n)) cfg.n = argBool(#n);
#define COL(n) if (server.hasArg(#n)) cfg.n = (uint32_t)strtoul(server.arg(#n).c_str(), nullptr, 10) & 0xFFFFFF;
  NUM(lat, -90, 90) NUM(lon, -180, 180) NUM(lang, 0, 1)
  NUM(maxMilliamps, 500, PSU_HARD_LIMIT_MA)
  NUM(briMin, 1, 255) NUM(briMax, 1, 255) NUM(briMovie, 1, 255) NUM(briNight, 1, 255)
  NUM(awayDelayS, 10, 65000) NUM(movieLuxOn, 0, 5000) NUM(movieLuxOff, 0, 5000)
  NUM(nightStart, 0, 1439) NUM(nightEnd, 0, 1439)
  NUM(pgClock, 0, 255) NUM(pgWeather, 0, 255) NUM(pgForecast, 0, 255) NUM(pgIndoor, 0, 255) NUM(pgDate, 0, 255)
  NUM(tempOffset, -20, 20) NUM(buzVol, 0, 3) NUM(cdMonth, 1, 12) NUM(cdDay, 1, 31)
  if (server.hasArg("appMask")) cfg.appMask = strtoul(server.arg("appMask").c_str(), nullptr, 10) | 1;
#define STR(n) if (server.hasArg(#n)) { cfg.n = server.arg(#n); cfg.n.trim(); }
  STR(bkkStop) STR(bkkFilter) STR(bkkLabel) STR(stocks) STR(cdName)
#undef STR
  if (server.hasArg("bkkKey") && server.arg("bkkKey").length()) cfg.bkkKey = server.arg("bkkKey") == "-" ? "" : server.arg("bkkKey");
  if (server.hasArg("fhKey") && server.arg("fhKey").length()) cfg.fhKey = server.arg("fhKey") == "-" ? "" : server.arg("fhKey");
  cfg.cdName.toUpperCase(); cfg.bkkLabel.toUpperCase();
  BOOL(sound) BOOL(keyClick)
  BOOL(autoMovie) BOOL(autoNight) BOOL(micPresence) BOOL(animations) BOOL(rainAlert)
  BOOL(colMajor) BOOL(serpentine) BOOL(flipX) BOOL(flipY) BOOL(chainRev) BOOL(altFlip)
  COL(colTime) COL(colText) COL(colMovie) COL(colNight)
#undef NUM
#undef BOOL
#undef COL
  settingsSave();
  weatherRefreshNow();
  onlineRefreshNow();
  if (wifiChanged) {
    ok("Saved. Restarting to join the new Wi-Fi...");
    delay(500);
    ESP.restart();
  }
  ok(otaChanged ? "Saved. Restart the clock to apply the update password." : "Saved.");
}

static void handleSettingsGet() {
  JsonDocument d;
  d["ssid"] = cfg.ssid; d["pass"] = ""; d["otaPass"] = ""; d["otaSet"] = cfg.otaPass.length() > 0;
  d["lat"] = cfg.lat; d["lon"] = cfg.lon; d["tz"] = cfg.tz; d["lang"] = cfg.lang;
  d["maxMilliamps"] = cfg.maxMilliamps;
  d["briMin"] = cfg.briMin; d["briMax"] = cfg.briMax; d["briMovie"] = cfg.briMovie; d["briNight"] = cfg.briNight;
  d["briOffset"] = cfg.briOffset;
  d["colTime"] = cfg.colTime; d["colText"] = cfg.colText; d["colMovie"] = cfg.colMovie; d["colNight"] = cfg.colNight;
  d["awayDelayS"] = cfg.awayDelayS; d["movieLuxOn"] = cfg.movieLuxOn; d["movieLuxOff"] = cfg.movieLuxOff;
  d["nightStart"] = cfg.nightStart; d["nightEnd"] = cfg.nightEnd;
  d["autoMovie"] = cfg.autoMovie; d["autoNight"] = cfg.autoNight; d["micPresence"] = cfg.micPresence;
  d["animations"] = cfg.animations;
  d["pgClock"] = cfg.pgClock; d["pgWeather"] = cfg.pgWeather; d["pgForecast"] = cfg.pgForecast;
  d["pgIndoor"] = cfg.pgIndoor; d["pgDate"] = cfg.pgDate; d["tempOffset"] = cfg.tempOffset;
  d["rainAlert"] = cfg.rainAlert;
  d["colMajor"] = cfg.colMajor; d["serpentine"] = cfg.serpentine; d["flipX"] = cfg.flipX; d["flipY"] = cfg.flipY;
  d["chainRev"] = cfg.chainRev; d["altFlip"] = cfg.altFlip;
  d["sound"] = cfg.sound; d["buzVol"] = cfg.buzVol; d["keyClick"] = cfg.keyClick; d["appMask"] = cfg.appMask;
  d["bkkKey"] = ""; d["bkkStop"] = cfg.bkkStop; d["bkkFilter"] = cfg.bkkFilter; d["bkkLabel"] = cfg.bkkLabel;
  d["fhKey"] = ""; d["stocks"] = cfg.stocks; d["cdName"] = cfg.cdName; d["cdMonth"] = cfg.cdMonth; d["cdDay"] = cfg.cdDay;
  String s;
  serializeJson(d, s);
  server.send(200, "application/json", s);
}

static void handleState() {
  JsonDocument d;
  Weather w = weatherGet();
  d["mode"] = modeName(appMode());
  d["force"] = forceName(appForce());
  d["app"] = cfg.app;
  d["detail"] = appDetail();
  d["face"] = cfg.face; d["theme"] = cfg.theme; d["wView"] = cfg.wView; d["iView"] = cfg.iView;
  d["mStyle"] = cfg.mStyle; d["mPal"] = cfg.mPal;
  d["present"] = sens.present;
  d["radar"] = sens.radarOk;
  d["dist"] = sens.distanceCm;
  d["lux"] = sens.lux;
  d["db"] = sens.soundDb;
  if (!isnan(sens.tempC)) { d["tin"] = sens.tempC; d["hin"] = sens.humidity; }
  d["climate"] = climateName();
  d["wOk"] = w.valid;
  d["wTemp"] = w.temp;
  d["bri"] = displayBrightness();
  d["alerts"] = appAlertCount();
  d["timer"] = appTimerLeft();
  d["tPaused"] = appTimerPaused();
  d["swMs"] = appSwMs(); d["sw"] = appSwRunning();
  d["ip"] = WiFi.isConnected() ? WiFi.localIP().toString() : WiFi.softAPIP().toString();
  d["fw"] = FW_VERSION;
  d["heap"] = ESP.getFreeHeap();
  d["up"] = millis() / 1000;
  String s;
  serializeJson(d, s);
  server.send(200, "application/json", s);
}

static void handleFrame() {
  const Frame& f = displayLastFrame();
  String s;
  s.reserve(MATRIX_W * MATRIX_H * 6 + 1);
  char b[7];
  for (int y = 0; y < MATRIX_H; y++)
    for (int x = 0; x < MATRIX_W; x++) {
      const CRGB& c = f.px[y][x];
      snprintf(b, sizeof(b), "%02x%02x%02x", c.r, c.g, c.b);
      s += b;
    }
  server.send(200, "text/plain", s);
}

void webBegin() {
  server.on("/", HTTP_GET, [] {
    String p = FPSTR(PAGE);
    p.replace("%W%", String(MATRIX_W));
    p.replace("%H%", String(MATRIX_H));
    server.send(200, "text/html", p);
  });
  server.on("/api/state", HTTP_GET, handleState);
  server.on("/api/frame", HTTP_GET, handleFrame);
  server.on("/api/settings", HTTP_GET, handleSettingsGet);
  server.on("/api/settings", HTTP_POST, handleSettingsPost);
  server.on("/api/mode", HTTP_POST, [] {
    String m = server.arg("m");
    Force f = m == "active" ? F_ACTIVE : m == "movie" ? F_MOVIE : m == "night" ? F_NIGHT : m == "off" ? F_OFF : F_AUTO;
    appSetForce(f);
    ok();
  });
  server.on("/api/app", HTTP_POST, [] { appSelect(server.arg("i").toInt()); ok(); });
  server.on("/api/ctl", HTTP_POST, [] {   // same as knob 2
    if (server.hasArg("turn")) appControlTurn(constrain(server.arg("turn").toInt(), -10, 10));
    if (argBool("press")) appControlPress();
    ok();
  });
  server.on("/api/view", HTTP_POST, [] {  // direct choice of face / theme / views
#define V(n, max) if (server.hasArg(#n)) cfg.n = constrain(server.arg(#n).toInt(), 0, max - 1);
    V(face, CLOCK_FACES) V(theme, CLOCK_THEMES) V(wView, WEATHER_VIEWS) V(iView, INDOOR_VIEWS)
    V(mStyle, MUSIC_STYLES) V(mPal, MUSIC_PALS)
#undef V
    appSaveSoon();
    ok();
  });
  server.on("/api/bright", HTTP_POST, [] {
    cfg.briOffset = constrain(server.arg("offset").toInt(), -8, 8);
    appSaveSoon();
    ok();
  });
  server.on("/api/timer", HTTP_POST, [] {
    String a = server.arg("action");
    if (a == "pause") {
      if (appTimerRunning() || appTimerPaused()) appTimerPause();
      else appStartTimer(cfg.timerMin * 60UL);
    } else if (a == "stop") appStartTimer(0);
    else if (server.hasArg("min")) {
      int m = constrain(server.arg("min").toInt(), 0, 600);
      if (m > 0 && m <= 180) cfg.timerMin = m;
      appStartTimer(m * 60UL);
    }
    ok();
  });
  server.on("/api/sw", HTTP_POST, [] {
    String a = server.arg("action");
    if (a == "start") appSwStartStop(); else if (a == "lap") appSwLap(); else if (a == "reset") appSwReset();
    ok();
  });
  // e.g. curl -X POST "http://matrixclock.local/api/notify?text=Washer%20done&color=00ff00&sticky=1"
  server.on("/api/notify", HTTP_POST, [] {
    String t = server.arg("text");
    if (!t.length()) { server.send(400, "text/plain", "text missing"); return; }
    uint32_t c = server.hasArg("color") ? strtoul(server.arg("color").c_str(), nullptr, 16) : 0xFFC040;
    appNotify(t.c_str(), c, argBool("sticky"));
    ok();
  });
  server.on("/api/anim", HTTP_POST, [] { animPlay(server.arg("s").toInt()); ok(); });
  server.on("/api/dismiss", HTTP_POST, [] { appDismiss(); ok(); });
  server.on("/api/test", HTTP_POST, [] { appTestPattern(argBool("on")); ok(); });
  server.on("/api/weather", HTTP_POST, [] { weatherRefreshNow(); ok(); });
  server.on("/api/restart", HTTP_POST, [] { ok("restarting"); delay(300); ESP.restart(); });
  server.on("/api/factory", HTTP_POST, [] { settingsReset(); ok("erased, restarting"); delay(300); ESP.restart(); });
  server.onNotFound([] {   // captive portal in setup mode: send everything to the page
    server.sendHeader("Location", "/", true);
    server.send(302, "text/plain", "");
  });
  if (cfg.otaPass.length()) updater.setup(&server, "/update", "admin", cfg.otaPass.c_str());
  else updater.setup(&server, "/update");
  server.begin();
}

void webLoop() { server.handleClient(); }
