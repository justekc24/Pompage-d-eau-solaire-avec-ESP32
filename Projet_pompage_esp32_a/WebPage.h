#pragma once
// =====================================================================
//  WebPage.h : page HTML de controle (incluse uniquement par WebUI.cpp)
// =====================================================================
#include <Arduino.h>

const char INDEX_HTML[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="fr">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<title>Controle Pompage ESP32</title>
<style>
  :root{
    --bg:#0b1220;
    --panel:#131d31;
    --panel-2:#1a2740;
    --text:#e6edf7;
    --muted:#94a3b8;
    --border:#263654;
    --accent:#38bdf8;
    --ok:#16a34a;
    --info:#0284c7;
    --warn:#dc2626;
    --notif-bg:rgba(245,158,11,0.12);
    --notif-bd:#f59e0b;
    --notif-tx:#fbbf24;
    --alert-bg:rgba(220,38,38,0.14);
    --alert-bd:#ef4444;
    --alert-tx:#fca5a5;
  }
  body.light{
    --bg:#f1f5f9;
    --panel:#ffffff;
    --panel-2:#f8fafc;
    --text:#0f172a;
    --muted:#475569;
    --border:#cbd5e1;
    --accent:#0284c7;
    --ok:#15803d;
    --info:#0369a1;
    --warn:#b91c1c;
    --notif-bg:#fef3c7;
    --notif-bd:#d97706;
    --notif-tx:#92400e;
    --alert-bg:#fee2e2;
    --alert-bd:#dc2626;
    --alert-tx:#991b1b;
  }
  *{box-sizing:border-box}
  body{
    font-family:system-ui,-apple-system,Segoe UI,Roboto,sans-serif;
    background:var(--bg);color:var(--text);margin:0;padding:18px;
    transition:background .2s ease,color .2s ease;
  }
  .wrap{max-width:1080px;margin:0 auto}
  .topbar{
    display:flex;flex-wrap:wrap;justify-content:space-between;align-items:center;
    gap:12px;background:var(--panel);border:1px solid var(--border);
    border-radius:14px;padding:14px 18px;margin-bottom:16px;
  }
  .title-group h2{margin:0;font-size:1.25rem;letter-spacing:.2px}
  .time-box{font-size:.85rem;color:var(--muted);margin-top:4px}
  .section-title{
    margin:18px 0 10px;font-size:.95rem;text-transform:uppercase;
    letter-spacing:.6px;color:var(--muted);font-weight:700;
  }
  .grid{display:grid;grid-template-columns:repeat(auto-fit,minmax(165px,1fr));gap:12px}
  .card{
    background:var(--panel);border-radius:12px;padding:14px;
    border:1px solid var(--border);
  }
  .label{font-size:.82rem;color:var(--muted)}
  .val{font-size:1.45rem;font-weight:700;color:var(--accent);margin-top:6px}
  .subval{font-size:.8rem;color:var(--muted);margin-top:4px}
  .btns{display:flex;flex-wrap:wrap;gap:10px;align-items:center}
  button{
    padding:10px 15px;border:none;border-radius:9px;font-weight:600;
    font-size:.9rem;color:#fff;background:#475569;cursor:pointer;
    transition:transform .08s ease,opacity .15s ease;
  }
  button:active{transform:scale(.98)}
  button.on{background:var(--ok)}
  button.info{background:var(--info)}
  button.warn{background:var(--warn)}
  button.ghost{
    background:var(--panel-2);color:var(--text);border:1px solid var(--border);
  }
  button:disabled{opacity:.38;cursor:not-allowed}
  .leds{display:flex;flex-wrap:wrap;gap:8px;margin-top:12px}
  .led{
    padding:6px 12px;border-radius:999px;background:var(--panel-2);
    border:1px solid var(--border);color:var(--muted);font-size:.82rem;font-weight:600;
  }
  .led.on{
    background:rgba(22,163,74,.16);border-color:var(--ok);color:var(--ok);
  }
  body:not(.light) .led.on{color:#4ade80}
  .lock-msg{margin:8px 0 0;font-size:.84rem;color:var(--muted)}
  .notif{
    background:var(--notif-bg);border:1px solid var(--notif-bd);color:var(--notif-tx);
    border-radius:10px;padding:11px 14px;margin-bottom:10px;font-size:.9rem;font-weight:500;
  }
  .alert{
    background:var(--alert-bg);border:1px solid var(--alert-bd);color:var(--alert-tx);
    border-radius:10px;padding:11px 14px;margin-bottom:10px;font-size:.9rem;font-weight:600;
  }
  .scroll{overflow-x:auto;margin-bottom:14px;border-radius:12px;border:1px solid var(--border)}
  table{width:100%;border-collapse:collapse;background:var(--panel);white-space:nowrap}
  th,td{padding:9px 11px;border-bottom:1px solid var(--border);text-align:left;font-size:.85rem}
  th{background:var(--panel-2);color:var(--muted);font-weight:700}
  tr:last-child td{border-bottom:none}
  .ota-row{display:flex;flex-wrap:wrap;gap:10px;align-items:center;margin-top:10px}
  input[type=file]{color:var(--muted);font-size:.85rem;max-width:100%}
  #historySection{
    display:none;margin-top:18px;padding:16px;background:var(--panel-2);
    border:1px solid var(--border);border-radius:14px;
  }
  .hist-head{
    display:flex;flex-wrap:wrap;justify-content:space-between;align-items:center;
    gap:10px;margin-bottom:12px;
  }
  .hist-head h3{margin:0;font-size:1.05rem}
</style>
</head>
<body>
<div class="wrap">
  <div class="topbar">
    <div class="title-group">
      <h2>Controle de Pompage - ESP32</h2>
      <div class="time-box" id="clockInfo">Date / Heure navigateur : synchronisation...</div>
    </div>
    <div class="btns">
      <button class="ghost" onclick="syncBrowserClock(true)">Synchro heure</button>
      <button id="bTheme" class="ghost" onclick="toggleTheme()">Mode clair</button>
    </div>
  </div>

  <div id="alerts"></div>

  <div class="card">
    <div class="btns">
      <button id="bMode" onclick="cmd('mode')">Mode : --</button>
      <button id="bStart" onclick="cmd('start')">Demarrer</button>
      <button id="bStop" class="warn" onclick="cmd('stop')">Arreter</button>
      <button id="bHistory" class="info" onclick="toggleHistory()">Historique</button>
      <button id="bReset" class="warn" onclick="cmd('reset_trip')" style="display:none">Acquitter le defaut</button>
    </div>
    <p id="lock" class="lock-msg"></p>
    <div class="leds">
      <span class="led" id="lAuto">Mode auto</span>
      <span class="led" id="lPump">Pompe</span>
      <span class="led" id="lWifi">Wi-Fi</span>
    </div>
  </div>

  <div class="section-title">Mesures en direct</div>
  <div class="grid">
    <div class="card"><div class="label">Tension batterie</div><div class="val" id="batt">--</div></div>
    <div class="card"><div class="label">Niveau d'eau</div><div class="val" id="level">--</div><div class="subval" id="distSub">Distance : --</div></div>
    <div class="card"><div class="label">Debit actuel</div><div class="val" id="flow">--</div></div>
    <div class="card"><div class="label">Intensite pompe</div><div class="val" id="curr">--</div></div>
    <div class="card"><div class="label">Puissance pompe</div><div class="val" id="pwr">--</div></div>
    <div class="card"><div class="label">Volume total pompe</div><div class="val" id="volTot">--</div></div>
  </div>

  <div id="historySection">
    <div class="hist-head">
      <h3 id="wTitle">Semaine en cours</h3>
      <div class="btns">
        <button class="info" onclick="refreshHistory()">Actualiser</button>
        <button class="warn" onclick="resetHistory()">Remettre a zero</button>
        <button class="ghost" onclick="toggleHistory()">Masquer</button>
      </div>
    </div>
    <div class="grid">
      <div class="card"><div class="label">Volume semaine</div><div class="val" id="wVol">--</div></div>
      <div class="card"><div class="label">Temps de marche</div><div class="val" id="wRun">--</div></div>
      <div class="card"><div class="label">Debit moyen</div><div class="val" id="wFlow">--</div></div>
      <div class="card"><div class="label">Intensite moyenne</div><div class="val" id="wCur">--</div></div>
      <div class="card"><div class="label">Puissance moyenne</div><div class="val" id="wPwr">--</div></div>
      <div class="card"><div class="label">Energie consommee</div><div class="val" id="wWh">--</div></div>
    </div>

    <div class="section-title">Detail de la semaine (Lun - Dim)</div>
    <div class="scroll"><table><thead></thead><tbody id="days"></tbody></table></div>

    <div class="section-title">Historique par semaine</div>
    <div class="scroll"><table><thead></thead><tbody id="weeks"></tbody></table></div>
  </div>

  <div class="section-title">Mise a jour Firmware</div>
  <div class="card">
    <div class="label">Selectionnez le fichier *.bin</div>
    <div class="ota-row">
      <input type="file" id="otaFile" accept=".bin">
      <button id="bOta" class="on" onclick="uploadOta()">Mettre a jour</button>
    </div>
    <p id="otaStatus" class="lock-msg"></p>
  </div>
</div>

<script>
const $ = id => document.getElementById(id);
const HEAD = ['Volume (L)','Marche','Debit moy (L/min)','I moy (A)','I max (A)','P moy (W)','P max (W)','Energie (Wh)'];
const DAY_NAMES = ['Lundi','Mardi','Mercredi','Jeudi','Vendredi','Samedi','Dimanche'];
let otaBusy = false;
let historyOpen = false;
let lastHist = null;
let clockSyncedOnce = false;

function formatLocalDateTime(now){
  const pad = n => String(n).padStart(2, '0');
  const dayName = DAY_NAMES[(now.getDay() + 6) % 7];
  return `${dayName} ${pad(now.getDate())}/${pad(now.getMonth()+1)}/${now.getFullYear()} - ${pad(now.getHours())}:${pad(now.getMinutes())}:${pad(now.getSeconds())}`;
}

async function syncBrowserClock(force){
  const now = new Date();
  const epochSec = Math.floor(now.getTime() / 1000);
  const tzOffsetSec = -now.getTimezoneOffset() * 60;
  if (!force && clockSyncedOnce) return;
  try {
    await fetch('/api/time', {
      method: 'POST',
      headers: {'Content-Type': 'application/x-www-form-urlencoded'},
      body: `epoch=${epochSec}&tz=${tzOffsetSec}`
    });
    clockSyncedOnce = true;
    $('clockInfo').textContent = 'Date / Heure navigateur : ' + formatLocalDateTime(now);
  } catch(e){}
}

function applyTheme(isLight){
  document.body.classList.toggle('light', isLight);
  $('bTheme').textContent = isLight ? 'Mode sombre' : 'Mode clair';
  try { localStorage.setItem('pumpTheme', isLight ? 'light' : 'dark'); } catch(e){}
}
function toggleTheme(){
  applyTheme(!document.body.classList.contains('light'));
}
(function initTheme(){
  let saved = null;
  try { saved = localStorage.getItem('pumpTheme'); } catch(e){}
  applyTheme(saved === 'light');
})();

function duree(s){
  const h = Math.floor(s/3600), m = Math.floor(s%3600/60);
  return (h ? h+' h ' : '') + m + ' min ' + Math.floor(s%60) + ' s';
}
function fillTable(id, titre, lignes){
  const body = $(id);
  body.parentNode.tHead.innerHTML = '<tr><th>'+titre+'</th>' + HEAD.map(h=>'<th>'+h+'</th>').join('') + '</tr>';
  body.innerHTML = lignes.map(([nom,s]) =>
    '<tr><td>'+nom+'</td><td>'+s.vol.toFixed(1)+'</td><td>'+duree(s.run)+'</td><td>'+s.flow.toFixed(2)+
    '</td><td>'+s.iAvg.toFixed(2)+'</td><td>'+s.iMax.toFixed(2)+'</td><td>'+s.pAvg.toFixed(1)+
    '</td><td>'+s.pMax.toFixed(1)+'</td><td>'+s.wh.toFixed(1)+'</td></tr>').join('');
}
function voyant(id, texte, actif){
  $(id).textContent = texte;
  $(id).className = id[0]=='l' ? (actif ? 'led on' : 'led') : (actif ? 'on' : '');
}
function renderHistory(d){
  if (!d || !historyOpen) return;
  const w = d.weeks[0];
  const curDayName = DAY_NAMES[d.dayIdx % 7] || 'Jour';
  $('wTitle').textContent = 'Semaine ' + d.week + ' (Jour actif : ' + curDayName + ' - ' + d.daysCount + '/7 j)';
  $('wVol').textContent = w.vol.toFixed(1) + ' L';
  $('wRun').textContent = duree(w.run);
  $('wFlow').textContent = w.flow.toFixed(2) + ' L/min';
  $('wCur').textContent = w.iAvg.toFixed(2) + ' A';
  $('wPwr').textContent = w.pAvg.toFixed(1) + ' W';
  $('wWh').textContent = w.wh.toFixed(1) + ' Wh';

  fillTable('days', 'Jour', d.days.map((s,i)=>[DAY_NAMES[i] + (i === d.dayIdx ? ' *' : ''), s]));
  fillTable('weeks', 'Semaine', d.weeks.slice(0, Math.min(d.week, d.weeks.length)).map((s,i)=>['Semaine '+(d.week-i), s]));
}
async function refreshHistory(){
  try {
    const d = await (await fetch('/api/state?full=1')).json();
    lastHist = d;
    if (historyOpen) renderHistory(d);
  } catch (e) {}
}
async function resetHistory(){
  if (!confirm("Remettre tout l'historique a zero ? Action irreversible.")) return;
  const total = confirm("Remettre aussi le volume total de la pompe a zero ?") ? 1 : 0;
  await fetch('/api/control?action=reset_history&total=' + total, {method:'POST'});
  lastHist = null;
  refreshHistory();
}
function toggleHistory(){
  historyOpen = !historyOpen;
  $('historySection').style.display = historyOpen ? 'block' : 'none';
  $('bHistory').textContent = historyOpen ? 'Fermer historique' : 'Historique';
  if (historyOpen) {
    if (lastHist) renderHistory(lastHist);
    refreshHistory();
  }
}
async function cmd(action){
  await fetch('/api/control?action=' + action, {method:'POST'});
  refreshLive();
}
async function uploadOta(){
  if (otaBusy) return;
  const f = $('otaFile').files[0];
  if (!f) {
    $('otaStatus').textContent = 'Veuillez choisir un fichier *.bin.';
    return;
  }
  otaBusy = true;
  $('bOta').disabled = true;
  $('otaStatus').textContent = 'Envoi du firmware en cours... ne coupez pas l\'alimentation.';
  const fd = new FormData();
  fd.append('update', f, f.name);
  try {
    const r = await fetch('/update', {method:'POST', body:fd});
    const txt = await r.text();
    $('otaStatus').textContent = txt;
  } catch (e) {
    $('otaStatus').textContent = 'Envoi termine ou redemarrage de l\'ESP32 en cours...';
  } finally {
    setTimeout(() => {
      otaBusy = false;
      $('bOta').disabled = false;
    }, 5000);
  }
}
async function refreshLive(){
  if (otaBusy) return;
  try{
    const d = await (await fetch('/api/state')).json();
    if (d.epoch && d.epoch > 1700000000) {
      const dtObj = new Date((d.epoch + (d.tzOffset || 0)) * 1000);
      const pad = n => String(n).padStart(2, '0');
      const dName = DAY_NAMES[(dtObj.getUTCDay() + 6) % 7];
      $('clockInfo').textContent = 'Date / Heure : ' + `${dName} ${pad(dtObj.getUTCDate())}/${pad(dtObj.getUTCMonth()+1)}/${dtObj.getUTCFullYear()} - ${pad(dtObj.getUTCHours())}:${pad(dtObj.getUTCMinutes())}:${pad(dtObj.getUTCSeconds())}`;
    } else {
      $('clockInfo').textContent = 'Date / Heure : en attente de connexion navigateur';
    }

    voyant('bMode', 'Mode : ' + (d.autoMode ? 'AUTO' : 'MANUEL'), d.autoMode);
    voyant('lAuto', 'Mode auto : ' + (d.autoMode ? 'ACTIF' : 'INACTIF'), d.autoMode);
    voyant('lPump', 'Pompe : ' + (d.pumpRunning ? 'EN MARCHE' : 'ARRETEE'), d.pumpRunning);
    voyant('lWifi', 'Wi-Fi : ACTIF', true);
    $('bStart').disabled = d.autoMode || d.pumpRunning || d.trip || d.dry || !d.inaOk;
    $('bStop').disabled = d.autoMode || !d.pumpRunning;
    $('lock').textContent = d.autoMode ? 'Mode auto : les commandes Demarrer / Arreter sont bloquees.' : '';
    $('bReset').style.display = (d.trip || d.dry) ? 'inline-block' : 'none';

    let a = '';
    if (d.trip) a += '<div class="alert">Pompe coupee : surintensite ' + d.tripA.toFixed(2) + ' A (nominal ' + d.nominalA.toFixed(2) + ' A)</div>';
    if (d.dry) a += '<div class="alert">Pompe coupee : marche a sec (aucun debit detecte)</div>';
    if (!d.inaOk) a += '<div class="alert">Capteur INA219 absent : pompe bloquee par securite</div>';
    if (d.badThreshold) a += '<div class="alert">Seuil trop eleve pour ce shunt : verifier NOMINAL_CURRENT_A et SHUNT_OHMS</div>';
    if (d.distanceCm < 0) a += '<div class="alert">Capteur ultrason sans reponse</div>';
    if (d.notifStart) a += '<div class="notif">Reservoir vide, veuillez demarrer la pompe</div>';
    if (d.notifStop) a += '<div class="notif">Reservoir plein, veuillez arreter la pompe</div>';
    $('alerts').innerHTML = a;

    $('batt').textContent = d.batteryV.toFixed(2) + ' V';
    $('level').textContent = d.distanceCm < 0 ? '--' : d.levelPct.toFixed(0) + ' %';
    $('distSub').textContent = 'Distance : ' + (d.distanceCm < 0 ? '--' : d.distanceCm.toFixed(1) + ' cm');
    $('flow').textContent = d.flowLpm.toFixed(2) + ' L/min';
    $('curr').textContent = d.currentA.toFixed(2) + ' A';
    $('pwr').textContent = d.powerW.toFixed(1) + ' W';
    $('volTot').textContent = d.totalL.toFixed(1) + ' L';
  }catch(e){
    voyant('lWifi', 'Wi-Fi : DECONNECTE', false);
  }
}
async function boucle(){
  await syncBrowserClock(false);
  await refreshLive();
  setTimeout(boucle, 2000);
}
syncBrowserClock(true);
boucle();
</script>
</body>
</html>
)rawliteral";
