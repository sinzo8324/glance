#pragma once

// Settings markup is streamed from flash on both devices.
static const char SETTINGS_PAGE[] PROGMEM = R"HTML(<!doctype html>
<html lang="ko">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<meta name="theme-color" content="#111a28">
<title>Glance 설정</title>
<style>
:root{color-scheme:light;--bg:#f1f2f0;--paper:#fff;--ink:#182333;--muted:#505d6b;--line:#dce1e4;--accent:#a05212;--wash:#fff2e1;--night:#111a28;font:16px/1.5 system-ui,"Malgun Gothic",sans-serif}
*,*::before,*::after{box-sizing:border-box}
body{margin:0;background:var(--bg);color:var(--ink)}
main{width:min(100% - 32px,940px);margin:28px auto 40px}
h1,h2,p,dl,dd{margin:0}
.hero{background:radial-gradient(ellipse at 100% 0%,#293c55 0%,transparent 60%),var(--night);color:#fff;border-radius:21px;padding:30px 32px 25px}
.brand{display:flex;align-items:center;gap:12px}
.mark{display:inline-flex;align-items:center;justify-content:center;width:54px;height:28px;flex:none}
.mark svg{width:100%;height:100%;display:block}
.product{color:#ffd497;font-size:.94rem;font-weight:750;letter-spacing:.07em}
h1{font-size:clamp(1.75rem,5vw,2.5rem);line-height:1.22;letter-spacing:-.035em}
.hero dl{display:grid;grid-template-columns:1.2fr 1.45fr 1fr;gap:12px;margin-top:22px;padding-top:17px;border-top:1px solid #405063}
.hero dt{color:#c1cede;font-size:.8rem}
.hero dd{font-size:.96rem;font-weight:680;overflow-wrap:anywhere}
.ip{font-variant-numeric:tabular-nums}
.saved{background:#e0f4e8;border:1px solid #b6ddc4;color:#204d34;border-radius:12px;padding:10px 14px;margin:14px 0}
.layout{display:grid;grid-template-columns:minmax(0,1fr) minmax(0,1fr);gap:14px;margin:14px 0}
.stack{display:grid;align-content:start;gap:14px;min-width:0}
.card{background:var(--paper);border:1px solid var(--line);border-radius:17px;padding:21px}
h2{font-size:1.12rem;letter-spacing:-.025em}
.help{font-size:.88rem;color:var(--muted)}
.card>h2+.help{margin-top:4px;margin-bottom:15px}
fieldset{padding:0;border:0;margin:0 0 15px;min-width:0}
legend,.caption{font-size:.87rem;font-weight:720}
legend{margin:0 0 6px;padding:0}
.mode{display:flex;align-items:center;gap:8px;border:1px solid var(--line);border-radius:10px;min-height:42px;padding:7px 11px;font-size:.9rem;font-weight:620;cursor:pointer;transition:border-color .15s,background .15s}
.mode:hover{border-color:#c6cfd8}
.modes{display:grid;grid-template-columns:repeat(auto-fit,minmax(116px,1fr));gap:7px}
.mode:has(:checked){border-color:#bd772f;background:var(--wash)}
input{accent-color:var(--accent);font:inherit}
input[type=radio],input[type=checkbox]{width:17px;height:17px;margin:0;flex:none}
.field{display:grid;gap:5px;min-width:0}
.field+.field{margin-top:11px}
.field input:not([type=range]){width:100%;min-width:0;min-height:42px;border:1px solid #bfc8d1;border-radius:9px;background:#fbfcfc;color:var(--ink);padding:8px 10px;font-variant-numeric:tabular-nums}
.field input.mono{font-family:ui-monospace,SFMono-Regular,Consolas,monospace;font-size:.84rem}
.pair{display:grid;grid-template-columns:minmax(0,1fr) minmax(0,1fr);gap:9px;margin-top:12px}
.pair .field+.field{margin:0}
.agent{grid-template-columns:minmax(0,2fr) minmax(0,1fr)}
.range-label{display:flex;align-items:center;justify-content:space-between;gap:8px}
output{color:#7d410e;background:var(--wash);border-radius:6px;padding:2px 7px;font-size:.85rem;font-weight:720;font-variant-numeric:tabular-nums}
input[type=range]{width:100%;min-height:38px;margin:0}
.toggle{display:flex;align-items:center;gap:10px;min-height:42px;padding:3px 0;font-size:.92rem;font-weight:620}
.night-options{margin-top:8px;border-top:1px solid var(--line);padding-top:7px}
.actions{display:flex;justify-content:flex-end;margin:14px 0}
.button{display:inline-flex;justify-content:center;align-items:center;min-height:44px;padding:8px 15px;border:1px solid transparent;border-radius:10px;font:inherit;font-weight:670;text-decoration:none;cursor:pointer}
.primary{background:var(--night);color:#fff;min-width:134px}
.secondary{border-color:#bbc5d0;color:var(--ink);background:#fff}
.danger{border-color:#e3bdbb;color:#a53736;background:#fff}
:focus-visible{outline:3px solid #1764b5;outline-offset:2px}
.tools{display:grid;gap:12px;margin-top:12px}
.tool{display:flex;align-items:center;justify-content:space-between;gap:12px}
.tool+.tool{border-top:1px solid var(--line);padding-top:12px}
.tool form{margin:0;flex:none}
@media(max-width:760px){.modes{grid-template-columns:1fr}}
@media(max-width:650px){main{width:calc(100% - 24px);margin-top:12px}.hero{padding:20px}.hero dl{grid-template-columns:1fr 1fr}.hero dl div:nth-child(2){grid-column:1/-1;grid-row:2}.layout{grid-template-columns:1fr;gap:10px}.stack{gap:10px}.card{padding:17px}.actions .primary{width:100%}}
@media(max-width:365px){.tool{align-items:flex-start;flex-direction:column;gap:8px}}
</style>
</head>
<body>
<main>
  <header class="hero">
    <div class="brand"><span class="mark" aria-hidden="true"><svg viewBox="0 0 120 58" fill="none"><rect x="3" y="3" width="114" height="52" rx="10" stroke="#d77012" stroke-width="5"/><polyline points="15,43 32,34 50,38 68,22 86,28 103,11" stroke="#ff4d3d" stroke-width="6.5" stroke-linecap="round" stroke-linejoin="round"/><polyline points="93,11 103,11 103,21" stroke="#ff4d3d" stroke-width="6.5" stroke-linecap="round" stroke-linejoin="round"/></svg></span><span class="product">GLANCE</span></div>
    <h1>기기 설정</h1>
    <dl>
      <div><dt>모델</dt><dd>~model~</dd></div>
      <div><dt>기기 이름</dt><dd>~name~</dd></div>
      <div><dt>IP 주소</dt><dd class="ip">~ip~</dd></div>
    </dl>
  </header>
  <p class="saved" role="status" ~saved~>설정을 저장했습니다.</p>
  <form method="post" action="/save">
    <div class="layout">
      <div class="stack">
        <section class="card" aria-labelledby="display-title">
          <h2 id="display-title">화면</h2>
          <p class="help">LCD에 표시할 화면과 갱신 주기를 설정합니다.</p>
          <fieldset>
            <legend>표시 모드</legend>
            <div class="modes">
              <label class="mode"><input type="radio" name="md" value="0" ~market~ required> 시장 시세</label>
              <label class="mode"><input type="radio" name="md" value="1" ~monitor~> Raspberry Pi</label>
              <label class="mode"><input type="radio" name="md" value="2" ~clock~> 큰 시계</label>
              <label class="mode"><input type="radio" name="md" value="3" ~subway~> 지하철</label>
              <label class="mode"><input type="radio" name="md" value="4" ~bus~> 버스</label>
            </div>
          </fieldset>
          <div class="field">
            <div class="range-label"><label class="caption" for="br">기본 밝기</label><output for="br" id="br-value">~brightnessPercent~%</output></div>
            <input id="br" name="br" type="range" min="0" max="255" value="~br~">
          </div>
          <div class="pair">
            <label class="field"><span class="caption">페이지 전환 (초)</span><input name="ps" type="number" min="2" max="60" value="~ps~" required></label>
            <label class="field"><span class="caption">데이터 갱신 (초)</span><input name="fs" type="number" min="15" max="600" value="~fs~" required></label>
          </div>
        </section>
        <section class="card" aria-labelledby="agent-title">
          <h2 id="agent-title">Raspberry Pi 연결</h2>
          <p class="help">로컬 모니터링 에이전트 주소를 입력합니다.</p>
          <div class="pair agent">
            <label class="field"><span class="caption">호스트 이름 또는 IP</span><input name="ph" value="~ph~" maxlength="23" placeholder="192.168.0.20" autocomplete="off" autocapitalize="off" spellcheck="false"></label>
            <label class="field"><span class="caption">포트</span><input name="pp" type="number" min="1" max="65535" value="~pp~" required></label>
          </div>
        </section>
      </div>
      <div class="stack">
        <section class="card" aria-labelledby="night-title">
          <h2 id="night-title">야간 모드</h2>
          <p class="help">시작과 종료를 같은 시각으로 설정하면 야간 모드가 꺼집니다.</p>
          <div class="pair">
            <label class="field"><span class="caption">시작 (0–23시)</span><input name="ns" type="number" min="0" max="23" value="~ns~" required></label>
            <label class="field"><span class="caption">종료 (0–23시)</span><input name="nd" type="number" min="0" max="23" value="~nd~" required></label>
          </div>
          <div class="night-options">
            <label class="toggle"><input name="dm" type="checkbox" ~dm~> 밤에 화면 어둡게</label>
            <div class="field">
              <div class="range-label"><label class="caption" for="nb">야간 밝기</label><output for="nb" id="nb-value">~nightPercent~%</output></div>
              <input id="nb" name="nb" type="range" min="0" max="255" value="~nb~">
            </div>
            <label class="toggle"><input name="nc" type="checkbox" ~nc~> 밤에 큰 시계 표시</label>
          </div>
        </section>
        <section class="card" aria-labelledby="transit-title">
          <h2 id="transit-title">교통 (초월역 · 버스)</h2>
          <p class="help">정류장은 5자리 번호 또는 9자리 stationId를 입력할 수 있습니다.</p>
          <div class="field">
            <span class="caption">서울 지하철 API 키</span>
            <input class="mono" name="sk" value="~sk~" maxlength="47" placeholder="data.seoul.go.kr 인증키" autocomplete="off" autocapitalize="off" spellcheck="false">
          </div>
          <div class="field">
            <span class="caption">경기도 버스 API 키</span>
            <input class="mono" name="bk" value="~bk~" maxlength="127" placeholder="data.go.kr 인증키" autocomplete="off" autocapitalize="off" spellcheck="false">
          </div>
          <div class="pair">
            <label class="field"><span class="caption">정류장 1 (집 앞)</span><input class="mono" name="bs1" value="~bs1~" maxlength="15" placeholder="38341" autocomplete="off" spellcheck="false"></label>
            <label class="field"><span class="caption">정류장 2 (역 건너편)</span><input class="mono" name="bs2" value="~bs2~" maxlength="15" placeholder="38340" autocomplete="off" spellcheck="false"></label>
          </div>
          <label class="field" style="margin-top:11px"><span class="caption">교통 갱신 주기 (초)</span><input name="ts" type="number" min="15" max="600" value="~ts~" required><span class="help">1대 24시간 기준 90초 이상 권장 (일 1,000회 한도)</span></label>
        </section>
      </div>
    </div>
    <div class="actions"><button class="button primary" type="submit">설정 저장</button></div>
  </form>
  <section class="card" aria-labelledby="maintenance-title">
    <h2 id="maintenance-title">기기 관리</h2>
    <div class="tools">
      <div class="tool"><p class="help">기기에 새 펌웨어 파일을 설치합니다.</p><a class="button secondary" href="/update">펌웨어 업데이트</a></div>
      <div class="tool">
        <p class="help">저장된 Wi‑Fi를 지우고 초기 연결 모드로 돌아갑니다.</p>
        <form method="post" action="/wifi" onsubmit="return confirm('저장된 Wi-Fi를 지우고 기기를 재시작할까요?')"><button class="button danger" type="submit">Wi‑Fi 초기화</button></form>
      </div>
    </div>
  </section>
</main>
<script>
for (const id of ['br','nb']) {
  const slider = document.getElementById(id);
  const output = document.getElementById(id + '-value');
  function update() {
    const percent = Math.round(Number(slider.value) * 100 / 255) + '%';
    output.value = percent;
    slider.setAttribute('aria-valuetext', percent);
  }
  slider.addEventListener('input', update);
  update();
}
</script>
</body>
</html>
)HTML";
