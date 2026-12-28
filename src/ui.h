#pragma once
#include <Arduino.h>

const char INDEX_HTML[] PROGMEM = R"RAW(<!DOCTYPE html>
<html lang="en"><head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1,maximum-scale=1,user-scalable=no">
<meta name="theme-color" content="#080c10">
<meta name="apple-mobile-web-app-capable" content="yes">
<title>S3-Flipper</title>
<style>
*{box-sizing:border-box;-webkit-tap-highlight-color:transparent}
html,body{margin:0;padding:0}
body{background:#080c10;color:#d9e4ef;font:14px/1.55 -apple-system,BlinkMacSystemFont,"Segoe UI",Roboto,sans-serif;padding-bottom:84px}
.hdr{position:sticky;top:0;z-index:20;display:flex;align-items:center;gap:11px;padding:13px 15px 11px;background:linear-gradient(180deg,#0d151d,#080c10);border-bottom:1px solid #16222d}
.logo{width:36px;height:36px;border-radius:11px;display:flex;align-items:center;justify-content:center;font-weight:800;font-size:13px;color:#04120c;background:linear-gradient(135deg,#35e0a1,#4d9bff)}
.hdr .t{font-size:15px;font-weight:700}
.hdr .s{font-size:11px;color:#7d93a6;font-family:ui-monospace,Menlo,Consolas,monospace}
.pill{margin-left:auto;font-size:10px;padding:5px 9px;border-radius:20px;border:1px solid rgba(53,224,161,.35);color:#35e0a1;background:rgba(53,224,161,.08)}
.pill.off{border-color:#3a4a58;color:#7d93a6;background:rgba(125,147,166,.08)}
.tabs{position:fixed;left:0;right:0;bottom:0;z-index:20;display:flex;background:rgba(10,16,22,.94);border-top:1px solid #16222d;padding-bottom:env(safe-area-inset-bottom)}
.tab{flex:1;border:0;background:none;color:#6f8496;font-size:11px;padding:9px 0 11px;display:flex;flex-direction:column;align-items:center;gap:3px;font-family:inherit;cursor:pointer}
.tab b{font-size:17px;font-weight:400;line-height:1}
.tab.on{color:#35e0a1}
main{padding:14px 14px 8px;max-width:760px;margin:0 auto}
.pane{display:none}
.pane.on{display:block}
.card{background:#0f1822;border:1px solid #1a2833;border-radius:16px;padding:14px;margin-bottom:12px}
.card h3{margin:0 0 10px;font-size:13px;font-weight:600;color:#a9bccd;display:flex;align-items:center;gap:7px}
.card h3 i{width:6px;height:6px;border-radius:50%;background:#35e0a1;display:inline-block}
.grid{display:grid;grid-template-columns:repeat(2,1fr);gap:9px}
.kv{background:#0b131a;border:1px solid #16232e;border-radius:11px;padding:10px 11px}
.kv .k{font-size:10px;color:#6f8496;text-transform:uppercase}
.kv .v{font-size:16px;font-weight:600;font-family:ui-monospace,Menlo,Consolas,monospace;margin-top:2px}
.kv .v small{font-size:10px;color:#6f8496;font-weight:400}
.row{display:flex;gap:8px;flex-wrap:wrap}
.row>*{flex:1 1 120px}
input,select,textarea{width:100%;background:#0a1218;border:1px solid #1d2c38;color:#dbe6f0;border-radius:10px;padding:10px 11px;font-size:13px;font-family:inherit;outline:none}
textarea{min-height:74px;resize:vertical;font-family:ui-monospace,Menlo,Consolas,monospace;font-size:12px}
label.lb{display:block;font-size:11px;color:#7d93a6;margin:0 0 5px}
button{font-family:inherit;cursor:pointer;border-radius:11px;border:1px solid #22323f;background:#152130;color:#cfe0ef;font-size:13px;padding:10px 13px}
button.pri{background:linear-gradient(135deg,#35e0a1,#24b98a);color:#04120c;border:0;font-weight:700}
button.dg{background:rgba(255,95,109,.12);border-color:rgba(255,95,109,.4);color:#ff8d97}
button.bl{background:rgba(77,155,255,.12);border-color:rgba(77,155,255,.35);color:#8dbdff}
.mini{padding:6px 9px;font-size:11px;border-radius:9px}
.tbl{width:100%;border-collapse:collapse}
.tbl td{padding:8px 6px;border-bottom:1px solid #14202a;vertical-align:middle;font-size:12px}
.nm{font-size:13px;color:#e2ecf6;font-weight:500;word-break:break-all}
.m{font-size:10px;color:#6f8496;font-family:ui-monospace,monospace;margin-top:1px;word-break:break-all}
.r{text-align:right;font-family:ui-monospace,monospace;color:#9fb4c6;white-space:nowrap;font-size:11px}
.act{text-align:right;white-space:nowrap}
.act button{margin-left:4px}
.empty{color:#5a6f81;font-size:12px;text-align:center;padding:16px 0}
pre{background:#060a0e;border:1px solid #16232e;border-radius:12px;padding:11px;font-size:11px;line-height:1.5;color:#9fd0b8;max-height:44vh;overflow:auto;font-family:ui-monospace,monospace;margin:0}
.toast{position:fixed;left:50%;bottom:96px;transform:translate(-50%,14px);background:#132030;color:#e4eefa;border:1px solid #24384a;padding:9px 16px;border-radius:12px;font-size:12px;opacity:0;pointer-events:none;transition:.2s;z-index:50}
.toast.on{opacity:1;transform:translate(-50%,0)}
.badge{display:inline-block;font-size:9px;padding:2px 6px;border-radius:6px;background:rgba(77,155,255,.16);color:#8dbdff;font-family:ui-monospace,monospace;margin-left:4px}
.badge.r{background:rgba(255,95,109,.15);color:#ff8d97}
.hint{font-size:11px;color:#63788a;line-height:1.5;margin:8px 0 0}
.hr{height:1px;background:#14202a;margin:12px 0}
</style></head>
<body>

<div class="hdr">
  <div class="logo">S3</div>
  <div>
    <div class="t">S3-Flipper</div>
    <div class="s" id="hsub">192.168.4.1</div>
  </div>
  <div class="pill off" id="pill">LINK</div>
</div>

<nav class="tabs">
  <button class="tab on" data-t="home">Overview</button>
  <button class="tab" data-t="wifi">Wi-Fi</button>
  <button class="tab" data-t="ble">Bluetooth</button>
  <button class="tab" data-t="portal">Portal</button>
  <button class="tab" data-t="tools">Tools</button>
  <button class="tab" data-t="term">Terminal</button>
</nav>

<main>
  <section id="home" class="pane on">
    <div class="grid">
      <div class="kv"><div class="k">Uptime</div><div class="v" id="k_up">--</div></div>
      <div class="kv"><div class="k">Free Heap</div><div class="v" id="k_heap">--<small> KB</small></div></div>
      <div class="kv"><div class="k">Clients</div><div class="v" id="k_cli">--</div></div>
      <div class="kv"><div class="k">AP</div><div class="v" id="k_ap" style="font-size:12px">--</div></div>
    </div>
    <div class="card">
      <h3><i></i>Status</h3>
      <div id="statelist" class="hint">—</div>
    </div>
    <div class="card">
      <h3><i></i>Quick Actions</h3>
      <div class="row">
        <button class="pri" onclick="q('/api/scan/start');toast('Wi-Fi scan started')">Scan Wi-Fi</button>
        <button class="bl" onclick="q('/api/ble/scan/start?sec=12');toast('BLE scanning 12s')">Scan BLE</button>
      </div>
      <div class="row" style="margin-top:8px">
        <button class="dg" onclick="q('/api/deauth/stop');q('/api/beacon/stop');q('/api/ble/spam/stop');q('/api/ble/scan/stop');q('/api/sniff/stop');toast('All stopped')">Stop All</button>
        <button onclick="if(confirm('Reboot device?'))q('/api/reboot')">Reboot</button>
      </div>
      <p class="hint">ESP32-S3 has a single 2.4G radio shared by Wi-Fi and BLE; the page may briefly lag during attacks.</p>
    </div>
  </section>

  <section id="wifi" class="pane">
    <div class="card">
      <h3><i></i>Nearby APs <span class="badge" id="scanst">Idle</span></h3>
      <button class="pri" style="width:100%" onclick="q('/api/scan/start')">Scan Networks</button>
      <table class="tbl"><tbody id="aprows"><tr><td class="empty">No scan results yet</td></tr></tbody></table>
      <p class="hint">Deauth sends deauth frames to this AP; Sniff locks to its channel and saves EAPOL handshakes to pcap.</p>
    </div>
    <div class="card">
      <h3><i></i>Deauth</h3>
      <div class="grid">
        <div><label class="lb">Target BSSID</label><input id="d_bssid" placeholder="aa:bb:cc:dd:ee:ff"></div>
        <div><label class="lb">Channel</label><input id="d_ch" type="number" value="1" min="1" max="14"></div>
        <div><label class="lb">Target Client (optional)</label><input id="d_mac" placeholder="empty = broadcast"></div>
        <div><label class="lb">Frames (0 = unlimited)</label><input id="d_cnt" type="number" value="0"></div>
      </div>
      <div class="row" style="margin-top:10px">
        <button class="dg" onclick="startDeauth()">Start</button>
        <button class="dg" onclick="startDeauthAll()">🔥 Deauth All</button>
        <button onclick="q('/api/deauth/stop');toast('Stopped')">Stop</button>
      </div>
      <p class="hint" id="d_stat">Sent 0 frames</p>
    </div>
    <div class="card">
      <h3><i></i>Beacon Flood</h3>
      <label class="lb">SSID list (one per line)</label>
      <textarea id="b_ssids">Free_WiFi
Starbucks
CMCC-Free
Airport_WiFi
FreeWiFi_5G
Guest_Network</textarea>
      <div class="row" style="margin-top:9px">
        <div><label class="lb">Interval ms</label><input id="b_delay" type="number" value="5" min="1" max="500"></div>
      </div>
      <div class="row" style="margin-top:9px">
        <button class="pri" onclick="startBeacon()">Start Broadcast</button>
        <button onclick="q('/api/beacon/stop');toast('Stopped')">Stop</button>
      </div>
      <p class="hint" id="b_stat">Sent 0 beacons</p>
    </div>
    <div class="card">
      <h3><i></i>EAPOL / Handshake Sniff</h3>
      <div class="row">
        <div><label class="lb">Channel</label><input id="s_ch" type="number" value="1" min="1" max="14"></div>
      </div>
      <div class="row" style="margin-top:9px">
        <button class="pri" onclick="q('/api/sniff/start?ch='+val('s_ch')).then(r=>toast(r.ok?'Sniff started':'Start failed'))">Start Sniff</button>
        <button onclick="q('/api/sniff/stop');toast('Sniff stopped')">Stop</button>
      </div>
      <p class="hint" id="s_stat">0 pkts / EAPOL 0</p>
      <div class="hr"></div>
      <label class="lb">Files</label>
      <div id="fslist" class="hint">—</div>
    </div>
  </section>

  <section id="ble" class="pane">
    <div class="card">
      <h3><i></i>BLE Scan <span class="badge" id="blest">Idle</span></h3>
      <div class="row">
        <button class="pri" onclick="q('/api/ble/scan/start?sec=15');toast('Scanning 15s')">Scan 15s</button>
        <button onclick="q('/api/ble/scan/start?sec=0');toast('Continuous scan')">Continuous</button>
        <button onclick="q('/api/ble/scan/stop');toast('Stopped')">Stop</button>
      </div>
      <table class="tbl"><tbody id="blerows"><tr><td class="empty">No devices yet</td></tr></tbody></table>
      <p class="hint">Tagged <span class="badge r">tracker</span> are Apple Find My devices. Click <b>Learn</b> to save the raw advertisement and spam it.</p>
    </div>
    <div class="card">
      <h3><i></i>Advertisement Flood</h3>
      <div class="row" style="margin-top:9px">
        <button class="dg" onclick="spamGo('all')">🌐 All Devices</button>
        <button class="dg" onclick="spamGo('apple-conn')">⚡ Earbuds (connectable)</button>
      </div>
      <div class="row" style="margin-top:8px">
        <button class="dg" onclick="spamGo('apple')">🎧 Earbuds (broadcast only)</button>
        <button class="dg" onclick="spamGo('apple-action')">📺 TV / Action</button>
      </div>
      <div class="row" style="margin-top:8px">
        <button onclick="q('/api/ble/spam/stop');toast('Stopped')">Stop</button>
      </div>
      <p class="hint" id="sp_stat">Sent 0 packets</p>
      <div class="hr"></div>
      <div class="row">
        <div><label class="lb">Type</label>
          <select id="sp_set">
            <option value="all">🌐 All Devices (Apple + Android + Samsung + Xiaomi + Windows)</option>
            <option value="apple-conn">Earbuds · Connectable</option>
            <option value="apple">Earbuds · Broadcast only</option>
            <option value="apple-action">TV / Action popup</option>
            <option value="apple-all">Earbuds + AirTag</option>
            <option value="windows">Windows Swift Pair</option>
            <option value="google">Google Fast Pair</option>
            <option value="samsung">Samsung Buds/Watch</option>
            <option value="xiaomi">Xiaomi MiBeacon</option>
          </select></div>
      </div>
      <div class="row" style="margin-top:9px">
        <div><label class="lb">Adv window ms</label><input id="sp_adv" type="number" value="60" min="20" max="400"></div>
        <div><label class="lb">Gap ms</label><input id="sp_gap" type="number" value="20" min="3" max="500"></div>
      </div>
      <div class="row" style="margin-top:9px">
        <button class="dg" onclick="spamGo(val('sp_set'))">Start</button>
        <button onclick="q('/api/ble/spam/stop');toast('Stopped')">Stop</button>
      </div>
      <p class="hint">"All Devices" cycles automatically between Apple, Google Fast Pair, Samsung, Xiaomi and Windows. Try 60/20 first.</p>
    </div>
    <div class="card">
      <h3><i></i>Custom Advertisement</h3>
      <label class="lb">Device Name</label>
      <input id="adv_name" value="AirPods Pro" maxlength="26">
      <div class="row" style="margin-top:9px">
        <button class="bl" onclick="q('/api/ble/adv/start?name='+encodeURIComponent(val('adv_name')));toast('Start Advertising')">Advertise</button>
        <button onclick="q('/api/ble/adv/stop');toast('Stopped')">Stop</button>
      </div>
    </div>
  </section>

  <section id="portal" class="pane">
    <div class="card">
      <h3><i></i>Captive Portal / Evil Twin</h3>
      <label class="lb">AP Name (set to target Wi-Fi name for evil twin)</label>
      <input id="p_ssid" value="Free_WiFi">
      <div class="row" style="margin-top:9px">
        <button class="pri" onclick="startPortal()">Start Portal</button>
        <button onclick="q('/api/portal/stop');toast('Portal stopped')">Stop</button>
      </div>
      <p class="hint">After starting, the AP is renamed. Reconnect your phone and open http://192.168.4.1; other clients are redirected to the portal page.</p>
    </div>
    <div class="card">
      <h3><i></i>Captured Credentials <span class="badge" id="p_cnt">0</span></h3>
      <table class="tbl"><tbody id="prows"><tr><td class="empty">None</td></tr></tbody></table>
      <div class="row" style="margin-top:9px">
        <button onclick="window.location='/api/fs/get?f=/creds.txt'">Download creds.txt</button>
        <button class="dg" onclick="if(confirm('Clear credentials?'))q('/api/portal/creds/clear').then(()=>refreshCreds())">Clear</button>
      </div>
    </div>
  </section>

  <section id="tools" class="pane">
    <div class="card">
      <h3><i></i>BadUSB Keyboard Injection</h3>
      <label class="lb">Script (STRING / DELAY ms / ENTER / GUI r / CTRL c)</label>
      <textarea id="bs_body" style="min-height:120px">DELAY 900
GUI r
DELAY 700
STRING notepad
ENTER
DELAY 900
STRING hello from S3-Flipper
ENTER</textarea>
      <div class="row" style="margin-top:9px">
        <div><label class="lb">Save as</label><input id="bs_name" value="demo.duck"></div>
      </div>
      <div class="row" style="margin-top:9px">
        <button class="bl" onclick="bsSave()">Save Script</button>
        <button class="dg" onclick="q('/api/badusb/run?name='+encodeURIComponent(val('bs_name'))).then(r=>toast(r.ok?'Injecting…':'Failed'))">Run</button>
        <button onclick="q('/api/badusb/stop');toast('Stopped')">Stop</button>
      </div>
      <p class="hint" id="bs_list">—</p>
      <p class="hint">Use the board's <b>native USB port</b> (not CH343); it will appear as a keyboard.</p>
    </div>
    <div class="card">
      <h3><i></i>IR Transmit (38kHz NEC)</h3>
      <div id="ir_btns" style="display:flex;flex-wrap:wrap;gap:8px;margin-bottom:6px"></div>
      <div class="row" style="margin-top:9px">
        <div><label class="lb">Address addr (hex)</label><input id="ir_addr" value="0x07"></div>
        <div><label class="lb">Command cmd (hex)</label><input id="ir_cmd" value="0x02"></div>
      </div>
      <div class="row" style="margin-top:9px">
        <button class="dg" onclick="irSend()">Send Custom NEC</button>
      </div>
      <p class="hint">Wiring: GPIO4 → 100Ω → IR LED anode, cathode → GND.</p>
    </div>
  </section>

  <section id="term" class="pane">
    <div class="card">
      <h3><i></i>Logs</h3>
      <pre id="logbox">—</pre>
    </div>
    <div class="card">
      <h3><i></i>Filesystem</h3>
      <pre id="fsbox">—</pre>
      <div class="row" style="margin-top:9px">
        <button onclick="loadFs()">Refresh</button>
        <button class="dg" onclick="if(confirm('Delete all capture files?'))q('/api/fs/clean');loadFs()">Clear Captures</button>
      </div>
    </div>
  </section>
</main>
<div class="toast" id="toast"></div>

<script>
var $=function(s){return document.querySelector(s)};
function val(id){return $('#'+id).value}
function esc(s){return String(s).replace(/[&<>"']/g,function(c){return {'&':'&amp;','<':'&lt;','>':'&gt;','"':'&quot;',"'":'&#39;'}[c]})}
var tt=null;
function toast(m){var e=$('#toast');e.textContent=m;e.classList.add('on');clearTimeout(tt);tt=setTimeout(function(){e.classList.remove('on')},1600)}
async function q(p){try{var r=await fetch(p,{cache:'no-store'});var j=await r.json();return j}catch(e){return {ok:false}}}
async function qq(p){var j=await q(p);toast(j.ok?'Done':'Failed');return j}

document.querySelectorAll('.tab').forEach(function(b){b.onclick=function(){
  document.querySelectorAll('.tab').forEach(function(x){x.classList.remove('on')});
  document.querySelectorAll('.pane').forEach(function(x){x.classList.remove('on')});
  b.classList.add('on');$('#'+b.dataset.t).classList.add('on');
}});

document.addEventListener('click',function(e){
  var b=e.target.closest('button');if(!b)return;
  if(b.dataset.bssid){$('#d_bssid').value=b.dataset.bssid;$('#d_ch').value=b.dataset.ch;startDeauth();return;}
  if(b.dataset.sniff){
    $('#s_ch').value=b.dataset.sniff;
    q('/api/sniff/start?ch='+b.dataset.sniff).then(function(r){toast(r.ok?'Sniffing ch'+b.dataset.sniff:'Start failed')});
    return;
  }
  if(b.dataset.learn!==undefined){
    q('/api/ble/spam/learn?i='+b.dataset.learn+'&delay=25').then(function(r){
      toast(r.ok?'Learning & spamming':'No adv data / busy');
    });
    return;
  }
  if(b.dataset.ir!==undefined){
    q('/api/ir/preset?n='+b.dataset.ir).then(function(r){toast(r.ok?'IR sent':'Send failed')});
    return;
  }
});

function startDeauth(){
  var b=$('#d_bssid').value.trim();
  if(!/^([0-9a-fA-F]{2}:){5}[0-9a-fA-F]{2}$/.test(b)){toast('Invalid BSSID format');return}
  q('/api/deauth?bssid='+b+'&ch='+val('d_ch')+'&target='+encodeURIComponent(val('d_mac'))+
    '&count='+val('d_cnt')+'&delay=20').then(function(r){toast(r.ok?'Deauth running':'Start failed')});
}
function startDeauthAll(){
  q('/api/deauth/all?count='+val('d_cnt')+'&delay=20').then(function(r){
    toast(r.ok?'Deauth All running':'Start failed (scan first)');
  });
}
function startBeacon(){
  var ss=$('#b_ssids').value.split('\n').map(function(s){return s.trim()}).filter(Boolean).join('|');
  if(!ss){toast('Enter SSID first');return}
  q('/api/beacon?ssids='+encodeURIComponent(ss)+'&delay='+val('b_delay')).then(function(r){toast(r.ok?'Beacon flood started':'Start failed')});
}
function spamGo(set){
  var a=val('sp_adv'), g=val('sp_gap');
  q('/api/ble/spam/start?set='+encodeURIComponent(set)+'&adv='+a+'&gap='+g).then(function(r){
    toast(r.ok?('Started: '+set):'Start failed');
  });
}
function startPortal(){
  q('/api/portal/start?ssid='+encodeURIComponent(val('p_ssid'))).then(function(r){
    toast(r.ok?'Portal started':'Start failed');setTimeout(refreshCreds,800);
  });
}

function sig(r){return r>=-55?'Strong':r>=-70?'Medium':'Weak'}
function renderAps(j){
  var st=$('#scanst');
  if(j.state===1){st.textContent='Scanning';return}
  st.textContent=j.state===2?(j.aps.length+' found'):j.state===3?'Failed':'Idle';
  if(!j.aps||!j.aps.length){$('#aprows').innerHTML='<tr><td class="empty">No results</td></tr>';return}
  $('#aprows').innerHTML=j.aps.map(function(a){
    return '<tr><td><div class="nm">'+esc(a.ssid)+'</div><div class="m">'+a.bssid+' · ch'+a.ch+
      (a.enc?'':' · <span style="color:#59e3b0">OPEN</span>')+'</div></td>'+
      '<td class="r">'+a.rssi+'dBm<div class="m">'+sig(a.rssi)+'</div></td>'+
      '<td class="act"><button class="mini dg" data-bssid="'+a.bssid+'" data-ch="'+a.ch+'">Deauth</button>'+
      '<button class="mini" data-sniff="'+a.ch+'">Sniff</button></td></tr>';
  }).join('');
}
function renderBle(j){
  $('#blest').textContent=j.scan?'Scanning':(j.dev.length+' found');
  if(!j.dev.length){$('#blerows').innerHTML='<tr><td class="empty">No devices</td></tr>';return}
  $('#blerows').innerHTML=j.dev.map(function(d,i){
    return '<tr><td><div class="nm">'+(d.name?esc(d.name):'<span style="color:#5a6f81">Unnamed</span>')+
      (d.t?'<span class="badge r">tracker</span>':'')+'</div><div class="m">'+d.mac+'</div></td>'+
      '<td class="r">'+d.rssi+'dBm<div class="m">x'+d.seen+'</div></td>'+
      '<td class="act"><button class="mini bl" data-learn="'+i+'">Learn</button></td></tr>';
  }).join('');
}
async function refreshCreds(){
  var j=await q('/api/portal/creds');
  if(!j.list)return;
  $('#p_cnt').textContent=j.list.length;
  if(!j.list.length){$('#prows').innerHTML='<tr><td class="empty">None</td></tr>';return}
  $('#prows').innerHTML=j.list.map(function(c){
    return '<tr><td><div class="nm" style="font-size:12px">'+esc(c.d)+'</div><div class="m">'+c.ip+' · '+c.t+'</div></td></tr>';
  }).join('');
}
async function loadFs(){
  var j=await q('/api/fs/list');
  if(!j.files)return;
  var t=j.files.map(function(f){return f.n+'  '+(f.sz/1024).toFixed(1)+' KB'}).join('\n');
  $('#fsbox').textContent=t||'Empty';
  var c=j.files.filter(function(f){return /\.pcap$/.test(f.n)});
  $('#fslist').innerHTML=c.length?c.map(function(f){
    return '<a style="color:#8dbdff" href="/api/fs/get?f=/'+f.n+'">'+f.n+'</a> '+(f.sz/1024).toFixed(0)+'KB'
  }).join('<br>'):'No capture files';
}
async function loadIr(){
  var j=await q('/api/ir/presets');
  if(!j.list)return;
  var box=$('#ir_btns');if(!box)return;
  box.innerHTML=j.list.map(function(n,i){
    return '<button class="mini bl" data-ir="'+i+'">'+esc(n)+'</button>';
  }).join('');
}
function irSend(){
  var a=val('ir_addr'), c=val('ir_cmd');
  q('/api/ir/nec?addr='+encodeURIComponent(a)+'&cmd='+encodeURIComponent(c)+'&rep=2').then(function(){toast('Sent')});
}
function bsSave(){
  var p=new URLSearchParams();p.append('name',val('bs_name'));p.append('body',$('#bs_body').value);
  fetch('/api/badusb/save',{method:'POST',body:p}).then(function(r){return r.json()}).then(function(j){
    toast(j.ok?'Saved':'Save failed');loadBs();
  });
}
async function loadBs(){
  var j=await q('/api/badusb/list');
  if(!j.files)return;
  var box=$('#bs_list');if(!box)return;
  box.textContent=j.files.length?('Saved scripts: '+j.files.map(function(f){return f.n}).join(' · ')):'No scripts yet, save one above';
}
async function refresh(){
  var s=await q('/api/status');
  if(!s.fw){$('#pill').classList.add('off');$('#pill').textContent='OFF';return}
  $('#pill').classList.remove('off');$('#pill').textContent='ONLINE';
  $('#hsub').textContent=s.ip;
  $('#k_up').textContent=(s.up/60|0)+'m '+(s.up%60)+'s';
  $('#k_heap').innerHTML=(s.heap/1024).toFixed(0)+'<small> KB</small>';
  $('#k_cli').textContent=s.cli;
  $('#k_ap').textContent=s.ap;

  var arr=[];
  arr.push(s.portal?'<span style="color:#59e3b0">● Portal running</span>':'○ Portal off');
  arr.push(s.deauth.run?'<span style="color:#ff8d97">● Deauth '+s.deauth.sent+' frames</span>':'○ Deauth stopped');
  if(s.deauth.all){
    arr.push('<span style="color:#ff8d97">● Deauth All '+s.deauth.allsent+' frames</span>');
  }
  arr.push(s.beacon.run?'<span style="color:#ff8d97">● Beacon '+s.beacon.sent+'</span>':'○ Beacon stopped');
  arr.push(s.sniff.run?'<span style="color:#8dbdff">● Sniff ch'+s.sniff.ch+' '+s.sniff.pkt+' pkts / EAPOL '+s.sniff.eapol+'</span>':'○ Sniff stopped');
  arr.push(s.ble.spam?'<span style="color:#ff8d97">● BLE spam '+s.ble.sent+' pkts · '+s.ble.rate+'/s</span>':'○ BLE spam stopped');
  arr.push(s.ble.scan?'<span style="color:#8dbdff">● BLE scanning</span>':'○ BLE idle');
  $('#statelist').innerHTML=arr.join('<br>');
  $('#d_stat').textContent='Sent '+s.deauth.sent+' frames'+(s.deauth.all?' · DeauthAll '+s.deauth.allsent:'');
  $('#b_stat').textContent='Sent '+s.beacon.sent+' beacons';
  $('#s_stat').textContent=s.sniff.pkt+' pkts / EAPOL '+s.sniff.eapol;
  $('#sp_stat').textContent='Sent '+s.ble.sent+' pkts · '+s.ble.rate+' pkt/s';

  var sr=await q('/api/scan/result');if(sr.aps)renderAps(sr);
  var bl=await q('/api/ble/list');if(bl.dev)renderBle(bl);

  var lg=await q('/api/log');
  var box=$('#logbox');
  if(lg.log!==undefined){box.textContent=lg.log||'—';box.scrollTop=box.scrollHeight}
}
refresh();refreshCreds();loadFs();loadIr();loadBs();
setInterval(refresh,1500);
setInterval(refreshCreds,4000);
</script>
</body></html>)RAW";
