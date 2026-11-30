#pragma once
#include <Arduino.h>

// Self-contained UTF-8 page in flash; no internet/CDN/filesystem needed.
static const char WEB_PAGE[] PROGMEM = R"ELEVATOR(<!doctype html>
<html lang="ko">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<meta name="theme-color" content="#132d33">
<title>엘리베이터 대기 안내</title>
<style>
:root{color-scheme:light;--ink:#142e34;--muted:#657478;--paper:#f4f5f0;--line:#dce2dc;--teal:#16705a;--soft:#e5f0e9}
*{box-sizing:border-box}body{margin:0;background:var(--paper);color:var(--ink);font-family:"Malgun Gothic","Apple SD Gothic Neo",sans-serif;line-height:1.5}button{font:inherit}main{max-width:1240px;margin:auto;padding:32px 40px 24px}.top{display:flex;justify-content:space-between;align-items:center;gap:16px;border-bottom:1px solid var(--line);padding-bottom:22px}.brand{display:flex;align-items:center;gap:12px;font-weight:700;font-size:15px}.mark{width:36px;height:36px;display:grid;place-items:center;background:var(--ink);border-radius:11px;color:white;font-size:20px}.tools{display:flex;align-items:center;gap:20px}.status{font-size:13px;color:var(--muted);display:flex;align-items:center;gap:8px}.dot{width:7px;height:7px;border-radius:50%;background:#9ba6a4;flex-shrink:0}.status.live .dot{background:#16825f;box-shadow:0 0 0 4px #16825f12}.status.lost .dot{background:#b26934}button{background:transparent;border:1px solid #cbd5cf;color:var(--ink);padding:8px 13px;border-radius:8px;font-size:12px;cursor:pointer}button:hover{background:#e7ece6}button:focus-visible{outline:3px solid #2e927c;outline-offset:3px}.intro{padding:37px 0 28px;display:flex;justify-content:space-between;align-items:flex-end;gap:20px}.eyebrow{font-size:11px;letter-spacing:.17em;font-weight:700;color:#708078;margin:0 0 8px}.intro h1{font-size:clamp(28px,3.8vw,44px);line-height:1.25;letter-spacing:-.055em;margin:0 0 12px}.intro p{margin:0;color:var(--muted);font-size:14px}.destination{white-space:nowrap;font-size:13px;padding-bottom:3px}.destination strong{font-size:26px;margin-left:8px}.cards{display:grid;grid-template-columns:1fr 1fr;gap:20px}.card{background:#fff;border:1px solid var(--line);border-radius:18px;padding:26px 28px 22px;position:relative;overflow:hidden;transition:border-color .2s}.card.selected{border-color:#438b70;box-shadow:0 0 0 1px #438b7025}.card-top{display:flex;align-items:flex-start;justify-content:space-between;gap:8px}.card h2{font-size:27px;letter-spacing:-.04em;margin:0;line-height:1.2}.floor{font-size:12px;color:var(--muted);margin:7px 0 0}.tag{font-size:11px;color:#718078;border:1px solid #e1e7e1;background:#f5f7f3;border-radius:30px;padding:4px 10px;white-space:nowrap}.tag.recommended{color:#116747;background:#e8f3ec;border-color:#cae1d2}.wait-label{color:var(--muted);font-size:13px;margin:29px 0 0}.time{font-variant-numeric:tabular-nums;display:flex;align-items:baseline;gap:6px;min-height:94px;white-space:nowrap;letter-spacing:-.06em}.number{font-size:68px;line-height:1.3;font-weight:700}.unit{font-size:17px;font-weight:400;color:#73817c;margin-right:9px;letter-spacing:0}.card-bottom{border-top:1px solid #edf0eb;padding-top:17px;margin-top:15px;display:flex;justify-content:space-between;gap:15px;font-size:13px;color:var(--muted)}.card-bottom strong{color:var(--ink);font-weight:700}.rec{margin-top:22px;background:#183b36;color:#fff;border-radius:17px;padding:24px 28px;display:flex;justify-content:space-between;gap:25px;align-items:center}.rec[data-route="STAIRS"]{background:#5a4931}.rec[data-route="UNKNOWN"]{background:#485b5a}.rec-overline{color:#bed6cb;font-size:11px;letter-spacing:.08em;margin:0 0 5px}.rec h2{font-size:25px;line-height:1.4;letter-spacing:-.04em;margin:0 0 4px}.rec p{font-size:13px;color:#d0e1d9;margin:0}.rec-arrow{font-size:31px;font-weight:400;color:#c9dfd4}.explain{display:flex;justify-content:space-between;gap:25px;padding:18px 2px 25px;font-size:12px;color:var(--muted);border-bottom:1px solid var(--line)}.explain p{margin:0}.footer{display:flex;justify-content:space-between;align-items:center;gap:15px;padding-top:18px;font-size:11px;color:#738078}.footer b{color:#4c6459;font-weight:600}.notice{margin:0 0 18px;padding:12px 16px;border-radius:9px;background:#fff1dd;color:#7b5428;font-size:13px}.notice[hidden]{display:none}.muted{color:#92a09c}.card.unavailable .time{opacity:.45}.visually-hidden{position:absolute;width:1px;height:1px;overflow:hidden;clip:rect(0,0,0,0)}
@media(min-width:1500px){main{max-width:1420px;padding-top:46px}.intro{padding-top:55px;padding-bottom:36px}.card{padding:32px 36px}.number{font-size:88px}.time{min-height:115px}.rec{padding:29px 36px}.rec h2{font-size:30px}}
@media(max-width:700px){main{padding:20px}.top{padding-bottom:17px}.brand{font-size:13px}.tools{gap:10px}.status{font-size:11px}.tools button{display:none}.intro{padding:27px 0 22px}.intro p{font-size:12px}.destination{font-size:11px}.destination strong{font-size:23px}.cards{grid-template-columns:1fr;gap:14px}.card{padding:22px}.wait-label{margin-top:20px}.number{font-size:62px}.time{min-height:82px}.rec{padding:22px;margin-top:16px}.rec h2{font-size:22px}.rec-arrow{display:none}.explain{flex-direction:column;gap:8px}.footer{align-items:flex-start;flex-direction:column;gap:5px}.card-bottom{font-size:12px}}
@media(prefers-reduced-motion:reduce){*{transition:none!important}}
</style>
</head>
<body>
<main>
  <header class="top">
    <div class="brand"><span class="mark" aria-hidden="true">↕</span>신공학관 · 엘리베이터 안내</div>
    <div class="tools"><div id="connection" class="status" role="status"><span class="dot"></span><span id="connection-text">보드에 연결 중</span></div><button id="fullscreen" type="button">전체 화면 ↗</button></div>
  </header>
  <section class="intro"><div><p class="eyebrow">ELEVATOR WAIT GUIDE</p><h1>지금, 어떤 길이 빠를까요?</h1><p>대기줄을 확인하고 9층까지 빠른 동선을 안내합니다.</p></div><div class="destination">목적지<strong>9F</strong></div></section>
  <p class="notice" id="notice" role="status" hidden></p>
  <div class="cards">
    <section class="card unavailable" id="card-ev1" aria-labelledby="title-ev1">
      <div class="card-top"><div><h2 id="title-ev1">EV1</h2><p class="floor">오른쪽 · 1층 / 9층 운행</p></div><span id="tag-ev1" class="tag">연결 확인 중</span></div>
      <p class="wait-label">예상 대기시간</p><div class="time" id="wait-ev1" aria-label="데이터 없음"><span class="number">—</span></div>
      <div class="card-bottom"><span>추정 대기 인원 <strong id="people-ev1">—</strong></span><span>9층 도착까지 <strong id="arrival-ev1">—</strong></span></div>
    </section>
    <section class="card unavailable" id="card-ev2" aria-labelledby="title-ev2">
      <div class="card-top"><div><h2 id="title-ev2">EV2</h2><p class="floor">왼쪽 · 1층 / 4층 / 9층 운행</p></div><span id="tag-ev2" class="tag">측정 준비 중</span></div>
      <p class="wait-label">예상 대기시간</p><div class="time" id="wait-ev2" aria-label="데이터 없음"><span class="number">—</span></div>
      <div class="card-bottom"><span>추정 대기 인원 <strong id="people-ev2">—</strong></span><span>9층 도착까지 <strong id="arrival-ev2">—</strong></span></div>
    </section>
  </div>
  <section class="rec" id="recommendation" data-route="UNKNOWN" aria-live="polite" aria-atomic="true">
    <div><p class="rec-overline">9층 도착시간으로 비교한 추천 동선</p><h2 id="recommend-title">측정값을 기다리고 있어요</h2><p id="recommend-detail">보드에 연결되면 안내가 자동으로 시작됩니다.</p></div><span class="rec-arrow" aria-hidden="true">↗</span>
  </section>
  <div class="explain"><p>대기시간은 탑승 전까지, 도착시간은 탑승 후 이동까지 포함합니다.</p><p>계단 1층 → 9층 기준 <b id="stairs-reference">—</b></p></div>
  <footer class="footer"><span>전자전시회 · 초음파 센서 기반 대기시간 추정</span><span id="updated">최신 측정값 확인 중</span></footer>
</main>
<script>
'use strict';
const $ = id => document.getElementById(id);
const conn = $('connection');
const pretty = sec => `${Math.floor(sec / 60)}분 ${String(sec % 60).padStart(2, '0')}초`;
let lastSuccess = 0;

function lift(id, data, selected, missingLabel) {
  const available = data && data.available === true;
  $('card-' + id).classList.toggle('unavailable', !available);
  $('card-' + id).classList.toggle('selected', available && selected);
  const tag = $('tag-' + id);
  tag.textContent = available ? (selected ? '추천 동선' : '측정 중') : missingLabel;
  tag.classList.toggle('recommended', available && selected);
  const time = $('wait-' + id);
  if (available) {
    const sec = data.wait_sec;
    time.innerHTML = `<span class="number">${Math.floor(sec / 60)}</span><span class="unit">분</span><span class="number">${String(sec % 60).padStart(2, '0')}</span><span class="unit">초</span>`;
    time.setAttribute('aria-label', pretty(sec));
    $('people-' + id).textContent = `${data.people}명`;
    $('arrival-' + id).textContent = pretty(data.arrival_sec);
  } else {
    time.innerHTML = '<span class="number">—</span>';
    time.setAttribute('aria-label', '데이터 없음');
    $('people-' + id).textContent = '—';
    $('arrival-' + id).textContent = '—';
  }
}

function setRecommendation(route, title, detail) {
  $('recommendation').dataset.route = route;
  // Do not make screen readers repeat unchanged advice on every poll.
  if ($('recommend-title').textContent !== title) $('recommend-title').textContent = title;
  if ($('recommend-detail').textContent !== detail) $('recommend-detail').textContent = detail;
}

function validate(data) {
  const nonnegativeInt = x => Number.isSafeInteger(x) && x >= 0;
  if (!data || data.schema !== 1 || !nonnegativeInt(data.scan_id) ||
      !Number.isSafeInteger(data.stairs_sec) || data.stairs_sec <= 0 ||
      !['EV1', 'EV2', 'STAIRS', 'UNKNOWN'].includes(data.recommendation)) throw Error('format');
  for (const key of ['ev1', 'ev2']) {
    const x = data[key];
    if (!x || typeof x.available !== 'boolean') throw Error('format');
    if (x.available) {
      if (!['people', 'wait_sec', 'arrival_sec'].every(k => nonnegativeInt(x[k])) || x.arrival_sec < x.wait_sec) throw Error('format');
    } else if (['people', 'wait_sec', 'arrival_sec'].some(k => x[k] !== null)) throw Error('format');
  }
  if (data.scan_id > 0 ? !nonnegativeInt(data.scan_age_ms) : data.scan_age_ms !== null || data.ev2.available) throw Error('format');
  if (data.recommendation === 'EV1' && !data.ev1.available ||
      data.recommendation === 'EV2' && !data.ev2.available ||
      (data.recommendation === 'UNKNOWN') !== (!data.ev1.available && !data.ev2.available)) throw Error('format');
  return data;
}

function render(data) {
  const stale = data.scan_id > 0 && data.scan_age_ms > 5000;
  if (stale) { showLost('센서 갱신을 기다리는 중'); return; }
  conn.className = 'status live';
  $('connection-text').textContent = '보드 연결됨 · 자동 갱신';
  $('stairs-reference').textContent = pretty(data.stairs_sec);
  const route = data.recommendation;
  lift('ev1', data.ev1, route === 'EV1', 'A 데이터 없음');
  lift('ev2', data.ev2, route === 'EV2', '측정 준비 중');
  let notice = '';
  if (!data.ev1.available && data.ev2.available) notice = 'EV1 데이터가 없어 EV2와 계단만 비교하고 있습니다.';
  if (data.ev1.available && !data.ev2.available) notice = 'EV2 측정 준비 중입니다. 현재 EV1과 계단만 비교하고 있습니다.';
  $('notice').textContent = notice;
  $('notice').hidden = !notice;
  if (route === 'STAIRS') {
    setRecommendation(route, '지금은 계단이 더 빨라요', `9층까지 ${pretty(data.stairs_sec)} · 확인된 엘리베이터보다 빠릅니다.`);
  } else if (route === 'EV1' || route === 'EV2') {
    const x = route === 'EV1' ? data.ev1 : data.ev2;
    setRecommendation(route, `${route} 이용을 추천해요`, `예상 9층 도착까지 ${pretty(x.arrival_sec)} · 대기 ${pretty(x.wait_sec)} 포함`);
  } else setRecommendation('UNKNOWN', '측정값을 기다리고 있어요', '아직 비교할 수 있는 엘리베이터 데이터가 없습니다.');
  $('updated').textContent = data.scan_id > 0 ? `측정 ${Math.floor(data.scan_age_ms / 1000)}초 전 · 화면 ${new Date().toLocaleTimeString('ko-KR', {hour12:false})} 갱신` : '첫 측정 준비 중';
}

function showLost(message = '보드 연결을 다시 확인하는 중') {
  conn.className = 'status lost';
  $('connection-text').textContent = message;
  lift('ev1', null, false, '연결 확인 중');
  lift('ev2', null, false, '연결 확인 중');
  $('notice').hidden = false;
  $('notice').textContent = '보드의 Wi-Fi 연결과 전원을 확인해 주세요. 연결되면 자동으로 다시 표시됩니다.';
  setRecommendation('UNKNOWN', '실시간 안내가 잠시 멈췄어요', '이전 측정값으로 추천하지 않습니다. 연결을 다시 시도하고 있습니다.');
  $('updated').textContent = lastSuccess ? `마지막 수신 ${new Date(lastSuccess).toLocaleTimeString('ko-KR', {hour12:false})}` : '측정값을 받지 못했습니다';
}

async function poll() {
  const controller = new AbortController();
  const timeout = setTimeout(() => controller.abort(), 4000);
  try {
    const response = await fetch('/api/status', {cache:'no-store', signal:controller.signal});
    if (!response.ok) throw Error('http');
    const data = validate(await response.json());
    lastSuccess = Date.now();
    render(data);
  } catch (_) { showLost(); }
  finally { clearTimeout(timeout); setTimeout(poll, 1200); }
}

$('fullscreen').addEventListener('click', async () => {
  try {
    if (document.fullscreenElement) await document.exitFullscreen();
    else await document.documentElement.requestFullscreen();
  } catch (_) { $('fullscreen').textContent = 'F11로 전체 화면'; }
});
document.addEventListener('fullscreenchange', () => { $('fullscreen').textContent = document.fullscreenElement ? '전체 화면 종료 ↙' : '전체 화면 ↗'; });
poll();
</script>
</body>
</html>
)ELEVATOR";
