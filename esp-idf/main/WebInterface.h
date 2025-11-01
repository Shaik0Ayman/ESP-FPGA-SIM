#ifndef WEBINTERFACE_H
#define WEBINTERFACE_H
const char MAIN_HTML[] = R"rawliteral(
<!DOCTYPE html>
<html lang="en">

<head>
    <meta charset="utf-8">
    <meta name="viewport" content="width=device-width,initial-scale=1">
    <title>ESP FPGASim</title>
    <link rel="stylesheet" href="/style.css">
</head>

<body>
    <header>
        <h1>ESP FPGASim</h1>
        <p class="subtitle">Learn Digital Logic and VHDL Using a ESP</p>
    </header>

    <main>
        <section id="left">
            <h2> Logic Rules</h2>
            <div id="logic-rules" class="rules"></div>
            <div class="controls">
                <button id="add-rule">Add Rule</button>
                <button id="upload-rules">Send Rules</button>
            </div>

            <h3> Inputs (simulate)</h3>
            <div id="input-pins" class="pins-grid"></div>
        </section>

        <section id="right">
            <h2> VHDL Translator</h2>
            <p>Paste concurrent signal assignments (e.g. <code>P19 &lt;= (A and B) or not C;</code>)</p>
            <textarea id="vhdl-input" placeholder="Paste VHDL here..." spellcheck="false"></textarea>
            <div class="vhdl-actions">
                <button id="translate-vhdl">Translate</button>
                <button id="upload-vhdl">Translate & Send</button>
                <button id="clear-vhdl" class="secondary">Clear</button>
            </div>

            <h3> Placement and Routing</h3>
            <div id="parsed-rules"></div>

            <h3> Pin Status</h3>
            <div class="pins">
                <div>
                    <h4>Inputs</h4>
                    <div id="input-state" class="pins-grid small"></div>
                </div>
                <div>
                    <h4>Outputs</h4>
                    <div id="output-pins" class="pins-grid small"></div>
                </div>
            </div>

            <h3> VHDL → Logic Notes</h3>
            <p class="muted">Supported: <code>and / or / xor / not / nand / nor / xnor</code>. Multi-bit vectors and
                sequential code are not parsed <b> only simple concurrent assignments.</b></p>
        </section>
    </main>

    <footer>
        <p>LogicX 2025 | Built by Ayman</p>
    </footer>

    <script src="/script.js"></script>
</body>

</html>
:root {
    --bg: #0b0f14;
    --card: #0f1720;
    --accent: #1f6feb;
    --muted: #9aa4b2;
    --good: #2ea043;
    --danger: #ff5a5a;
    --space: 18px;
    --glass: rgba(255, 255, 255, 0.03);
}

* {
    box-sizing: border-box;
    font-family: Inter, system-ui, Segoe UI, Roboto, Arial;
}

body {
    margin: 0;
    background: linear-gradient(180deg, #06070a, var(--bg));
    color: #e6eef8;
}

header {
    padding: 18px 20px;
    border-bottom: 1px solid rgba(255, 255, 255, 0.03);
    display: flex;
    align-items: center;
    justify-content: space-between;
    gap: 12px;
}

header h1 {
    margin: 0;
    font-size: 20px
}

.subtitle {
    margin: 6px 0 0;
    color: var(--muted)
}

main {
    display: flex;
    gap: var(--space);
    padding: 18px;
    max-width: 1200px;
    margin: 18px auto;
}

section {
    background: var(--card);
    padding: 14px;
    border-radius: 12px;
    flex: 1;
    box-shadow: 0 8px 30px rgba(0, 0, 0, 0.6)
}

#left {
    max-width: 600px
}

.rules .rule {
    display: flex;
    gap: 8px;
    align-items: center;
    margin-bottom: 8px
}

.rules select,
.rules input {
    padding: 8px;
    border-radius: 8px;
    border: 1px solid rgba(255, 255, 255, 0.03);
    background: transparent;
    color: inherit
}

.controls {
    margin-top: 8px
}

button {
    background: var(--accent);
    color: white;
    border: none;
    padding: 9px 14px;
    border-radius: 8px;
    cursor: pointer;
    font-size: 14px;
    line-height: 1;
    transition: transform 120ms ease, box-shadow 120ms ease;
}

button:focus-visible {
    outline: 2px solid rgba(255,255,255,0.08);
    outline-offset: 2px;
}
button:hover {
    background: linear-gradient(180deg, rgba(142, 255, 90, 0.18), rgba(83, 255, 60, 0.12));
    transform: translateY(-1px);
    box-shadow: 0 6px 18px rgba(80, 255, 80, 0.06);
}

button.secondary {
    background: linear-gradient(180deg, rgba(255,90,90,0.10), rgba(255,60,60,0.06));
    border: 1px solid rgba(255,80,80,0.45);
    color: #ffdede;
    transition: background 120ms ease, transform 120ms ease, box-shadow 120ms ease;
}

button.secondary:hover {
    background: linear-gradient(180deg, rgba(255,90,90,0.18), rgba(255,60,60,0.12));
    transform: translateY(-1px);
    box-shadow: 0 6px 18px rgba(255,80,80,0.06);
}

.pins-grid {
    display: grid;
    grid-template-columns: repeat(auto-fit, minmax(56px, 1fr));
    gap: 8px;
    margin-top: 8px;
    justify-items: center;
}

.pin {
    width: 56px;
    height: 56px;
    border-radius: 10px;
    display: flex;
    align-items: center;
    justify-content: center;
    background: var(--glass);
    border: 1px solid rgba(255, 255, 255, 0.03);
    cursor: pointer
}

.pin.on {
    background: linear-gradient(180deg, var(--good), #17a34a);
    box-shadow: 0 10px 30px rgba(46, 160, 67, 0.14)
}

.pin.out {
    width: 68px;
    height: 48px;
    border-radius: 8px
}

#vhdl-input {
    width: 100%;
    height: 160px;
    background: #07121a;
    border-radius: 8px;
    padding: 12px;
    color: #bfe8ff;
    border: 1px solid rgba(255, 255, 255, 0.04);
    resize: vertical
}

@media (max-width: 600px) {
    header {
        padding: 12px 14px;
    }

    main {
        padding: 12px;
        gap: 12px;
    }

    button {
        padding: 11px 14px;
        font-size: 15px;
    }

    .pin {
        width: 48px;
        height: 48px;
    }

    .pin.out {
        width: 64px;
        height: 44px;
    }

    #vhdl-input {
        height: 140px;
        padding: 10px;
    }
}

.vhdl-actions {
    margin-top: 8px;
    display: flex;
    gap: 8px;
    flex-wrap: wrap
}

#parsed-rules {
    margin-top: 8px
}

.parsed {
    background: rgba(255, 255, 255, 0.02);
    padding: 8px;
    border-radius: 8px;
    margin-bottom: 8px;
    display: flex;
    align-items: center;
    justify-content: space-between
}

.parsed .left {
    max-width: 75%;
    word-break: break-word
}

.small {
    gap: 6px
}

.muted {
    color: var(--muted);
    font-size: 13px
}

footer {
    text-align: center;
    padding: 12px;
    color: var(--muted);
    font-size: 13px
}

@media(max-width:900px) {
    main {
        flex-direction: column
    }

    #left {
        max-width: none
    }
}
)rawliteral";

const char MAIN_JS[] = R"rawliteral(
let inputPins = [26,27,25,33,32,35,34];
let outputPins = [19,18,5,17,16,4,0,2];

let simulatedInputs = {};

function vhdlToExpr(v) {
  let s = v.trim();
  s = s.replace(/\bAND\b/gi, "&");
  s = s.replace(/\bOR\b/gi, "|");
  s = s.replace(/\bXOR\b/gi, "^");
  s = s.replace(/\bNOT\b/gi, "!");
  s = s.replace(/\bNAND\b/gi, "~&");
  s = s.replace(/\bNOR\b/gi, "~|");
  s = s.replace(/\bXNOR\b/gi, "~^");
  s = s.replace(/\s+/g, ' ');
  return s;
}

function parseVHDL(vhdlText) {
  const lines = vhdlText.split(/\r?\n/);
  const assignments = [];
  const assignRx = /^\s*([A-Za-z_][A-Za-z0-9_]*)\s*<=\s*(.+?)\s*;\s*$/;
  for (let raw of lines) {
    let line = raw.replace(/--.*$/,'').trim();
    if (!line) continue;
    const m = line.match(assignRx);
    if (m) {
      let left = m[1].trim();
      let right = m[2].trim();
      let expr = vhdlToExpr(right);
      expr = expr.replace(/;\s*$/,'').trim();
      assignments.push({left:left, expr:expr});
    }
  }
  return assignments;
}

function autoMapOutput(name) {
  let m = name.match(/^P(\d{1,3})$/i);
  if (m) {
    let num = parseInt(m[1]);
    if (outputPins.indexOf(num) !== -1) return num;
  }
  return null;
}

function buildParsedUI(parsedAssignments) {
  const container = document.getElementById('parsed-rules');
  container.innerHTML = '';
  parsedAssignments.forEach((a, idx) => {
    const div = document.createElement('div');
    div.className = 'parsed';
    const left = document.createElement('div');
    left.className='left';
    left.innerHTML = `<strong>${a.left}</strong> &lt;= <code>${a.expr}</code>`;
    const right = document.createElement('div');
    let auto = autoMapOutput(a.left);
    const sel = document.createElement('select');
    sel.dataset.idx = idx;
    sel.title = 'Map VHDL signal to physical output pin';
    const emptyOpt = document.createElement('option');
    emptyOpt.value = '';
    emptyOpt.textContent = auto ? `Auto → P${auto}` : 'Select output pin...';
    sel.appendChild(emptyOpt);
    outputPins.forEach(p => {
      const o = document.createElement('option');
      o.value = p;
      o.textContent = p;
      if (auto === p) o.selected = true;
      sel.appendChild(o);
    });
    right.appendChild(sel);
    const editBtn = document.createElement('button');
    editBtn.textContent = 'Edit';
    editBtn.style.marginLeft = '8px';
    editBtn.onclick = () => {
      const newExpr = prompt('Edit logic expression for ' + a.left, a.expr);
      if (newExpr !== null) {
        a.expr = newExpr.trim();
        buildParsedUI(parsedAssignments);
      }
    };
    right.appendChild(editBtn);
    const removeBtn = document.createElement('button');
    removeBtn.textContent = 'Remove';
    removeBtn.className = 'secondary';
    removeBtn.style.marginLeft = '8px';
    removeBtn.onclick = () => {
      parsedAssignments.splice(idx,1);
      buildParsedUI(parsedAssignments);
    };
    right.appendChild(removeBtn);
    div.appendChild(left);
    div.appendChild(right);
    container.appendChild(div);
  });
}

function collectRulesFromParsed(parsed) {
  const rules = [];
  const selects = document.querySelectorAll('#parsed-rules select');
  selects.forEach(s => {
    const idx = parseInt(s.dataset.idx);
    const mapPin = s.value ? parseInt(s.value) : null;
    const item = parsed[idx];
    if (!mapPin) {
      const auto = autoMapOutput(item.left);
      if (auto) {
        rules.push({output:auto, expression: item.expr});
      }
    } else {
      rules.push({output:mapPin, expression: item.expr});
    }
  });
  return rules;
}

function uploadRules(rules) {
  if (!rules || !rules.length) { alert('No rules to upload.'); return; }
  fetch('/updateLogic', { method: 'POST', headers: {'Content-Type':'application/json'}, body: JSON.stringify({rules: rules}) }).then(resp => {
    if (resp.ok) { alert('Rules uploaded to ESP!'); } else { resp.text().then(t=>alert('Upload failed: '+t)); }
  }).catch(e => alert('Upload error: '+e));
}

function evaluateExprBrowser(expr) {
  function simplify(expr) { return expr.replace(/\bAND\b/gi,'&').replace(/\bOR\b/gi,'|').replace(/\bXOR\b/gi,'^').replace(/\bNOT\b/gi,'!').replace(/\bNAND\b/gi,'~&').replace(/\bNOR\b/gi,'~|').replace(/\bXNOR\b/gi,'~^').replace(/\s+/g,''); }
  function isAlpha(c) { return /^[A-Z]$/.test(c); }
  function precedence(op){ if(op=='!')return 4; if(op=='&'||op=='~&')return 3; if(op=='^'||op=='~^')return 2; if(op=='|'||op=='~|')return 1; return 0; }
  function infixToPostfix(expr) { expr = simplify(expr); const out = []; const ops = []; for (let i=0;i<expr.length;) { const c = expr[i]; if (isAlpha(c) || c=='0' || c=='1') { out.push(c); i++; continue; } if (c=='!') { ops.push('!'); i++; continue; } if (c=='~' && i+1<expr.length) { const op='~'+expr[i+1]; while(ops.length && precedence(ops[ops.length-1])>=precedence(op)) out.push(ops.pop()); ops.push(op); i+=2; continue; } if ('&|^'.includes(c)) { const op=c; while(ops.length && precedence(ops[ops.length-1])>=precedence(op)) out.push(ops.pop()); ops.push(op); i++; continue; } if (c=='(') { ops.push('('); i++; continue; } if (c==')') { while(ops.length && ops[ops.length-1] != '(') out.push(ops.pop()); if (ops.length) ops.pop(); i++; continue; } i++; } while(ops.length) out.push(ops.pop()); return out; }
  function applyOp(op,a,b) { if (op=='&') return a && b; if (op=='|') return a || b; if (op=='^') return (!!a) != (!!b); if (op=='~&') return !(a && b); if (op=='~|') return !(a || b); if (op=='~^') return !(!!a != !!b); return false; }
  function evalPostfix(postfix) { const st=[]; for (let tok of postfix) { if (tok.length==1 && isAlpha(tok)) { st.push(!!simulatedInputs[tok]); } else if (tok=='0' || tok=='1') { st.push(tok=='1'); } else if (tok=='!') { if (!st.length) return false; const a = st.pop(); st.push(!a); } else { if (st.length < 2) return false; const b = st.pop(); const a = st.pop(); st.push(applyOp(tok,a,b)); } } return st.length ? st[st.length-1] : false; }
  try { const postfix = infixToPostfix(expr); return evalPostfix(postfix); } catch(e) { return false; }
}

let lastParsed = [];
function translateAndShow() { const vhdl = document.getElementById('vhdl-input').value; if (!vhdl.trim()) { alert('Paste VHDL first'); return; } const parsed = parseVHDL(vhdl); lastParsed = parsed.slice(); buildParsedUI(parsed); setTimeout(()=>{ previewParsedEvaluation(parsed); }, 50); }

function previewParsedEvaluation(parsed) { outputPins.forEach(p => { const el = document.getElementById('pin-'+p); if (el) el.classList.remove('on'); }); parsed.forEach((a, idx) => { let pin = autoMapOutput(a.left); const sel = document.querySelector('#parsed-rules select[data-idx="'+idx+'"]'); if (sel && sel.value) pin = parseInt(sel.value); if (!pin) return; const val = evaluateExprBrowser(a.expr); const el = document.getElementById('pin-'+pin); if (el) el.classList.toggle('on', !!val); }); }

function initInputs() { const container = document.getElementById('input-pins'); container.innerHTML = ''; const state = document.getElementById('input-state'); state.innerHTML = ''; for (let i=0;i<inputPins.length;i++) { const pin = inputPins[i]; const name = String.fromCharCode(65+i); simulatedInputs[name] = false; const btn = document.createElement('div'); btn.className='pin'; btn.id = 'pin-sim-'+name; btn.textContent = name; btn.onclick = () => { simulatedInputs[name] = !simulatedInputs[name]; btn.classList.toggle('on', simulatedInputs[name]); if (lastParsed.length) previewParsedEvaluation(lastParsed); }; container.appendChild(btn); const disp = document.createElement('div'); disp.className='pin'; disp.id = 'pin-display-'+name; disp.textContent = name; state.appendChild(disp); } }

function initOutputs() { const oDiv = document.getElementById('output-pins'); oDiv.innerHTML = ''; for (let p of outputPins) { const el = document.createElement('div'); el.className = 'pin out'; el.id = 'pin-'+p; el.textContent = p; oDiv.appendChild(el); } }

window.addEventListener('load', () => { document.getElementById('add-rule').addEventListener('click', () => { const container = document.getElementById('logic-rules'); const div = document.createElement('div'); div.className='rule'; div.innerHTML = '<select class="outPin">'+ outputPins.map(p=>'<option value="'+p+'">'+p+'</option>').join('') + '</select>' + '<input class="expr" placeholder="(A&B)|(!C)">' + '<button class="del">✖</button>'; container.appendChild(div); div.querySelector('.del').onclick = () => div.remove(); }); document.getElementById('upload-rules').addEventListener('click', () => { const arr=[]; document.querySelectorAll('.rule').forEach(d => { const out = parseInt(d.querySelector('.outPin').value); const expr = d.querySelector('.expr').value.trim(); if (expr) arr.push({output: out, expression: expr}); }); if (!arr.length) { alert('No rules found in editor'); return; } uploadRules(arr); }); document.getElementById('translate-vhdl').addEventListener('click', () => translateAndShow()); document.getElementById('upload-vhdl').addEventListener('click', () => { translateAndShow(); setTimeout(()=> { const mapped = collectRulesFromParsed(lastParsed); if (!mapped.length) { alert('No mapped rules to upload. Map outputs first.'); return; } uploadRules(mapped); }, 150); }); document.getElementById('clear-vhdl').addEventListener('click', () => { document.getElementById('vhdl-input').value=''; document.getElementById('parsed-rules').innerHTML=''; lastParsed = []; }); initInputs(); initOutputs(); startWS(); });

let socket = null;
function startWS() {
  try {
    socket = new WebSocket(`ws://${location.host}/ws`);
    socket.onmessage = e => {
      const data = JSON.parse(e.data);
      for (let p in data) {
        const el = document.getElementById('pin-'+p);
        if (!el) continue;
        el.classList.toggle('on', !!data[p]);
      }
    };
    socket.onopen = () => console.log('ws open');
    socket.onclose = () => { console.log('ws closed, switching to polling'); startPollingPins(); };
    socket.onerror = () => { console.log('ws error, switching to polling'); startPollingPins(); };
  } catch (e) { console.warn('ws error', e); startPollingPins(); }
}

let pollInterval = null;
function startPollingPins() {
  if (pollInterval) return;
  async function poll() {
    try {
      const resp = await fetch('/pins');
      if (!resp.ok) return;
      const data = await resp.json();
      for (let p in data) {
        const el = document.getElementById('pin-'+p);
        if (!el) continue;
        el.classList.toggle('on', !!data[p]);
      }
    } catch (e) { console.warn('poll error', e); }
  }
  poll();
  pollInterval = setInterval(poll, 200);
}
)rawliteral";

#endif

:root
{
    --bg : #0b0f14;
    --card : #0f1720;
    --accent : #1f6feb;
    --muted : #9aa4b2;
    --good : #2ea043;
    --danger : #ff5a5a;
    --space : 18px;
    --glass : rgba(255, 255, 255, 0.03);
}

*
{
    box - sizing : border - box;
    font - family : Inter, system - ui, Segoe UI, Roboto, Arial;
}

body
{
margin:
    0;
background:
    linear - gradient(180deg, #06070a, var(--bg));
color:
#e6eef8;
}

header
{
padding:
    18px 20px;
    border - bottom : 1px solid rgba(255, 255, 255, 0.03);
display:
    flex;
    align - items : center;
    justify - content : space - between;
gap:
    12px;
}

header h1
{
margin:
    0;
    font - size : 20px
}

.subtitle
{
margin:
    6px 0 0;
color:
    var(--muted)
}

main
{
display:
    flex;
gap:
    var(--space);
padding:
    18px;
    max - width : 1200px;
margin:
    18px auto;
}

section
{
background:
    var(--card);
padding:
    14px;
    border - radius : 12px;
flex:
    1;
    box - shadow : 0 8px 30px rgba(0, 0, 0, 0.6)
}

#left {
max - width : 600px
}

.rules.rule
{
display:
    flex;
gap:
    8px;
    align - items : center;
    margin - bottom : 8px
}

.rules select,
    .rules input
{
padding:
    8px;
    border - radius : 8px;
border:
    1px solid rgba(255, 255, 255, 0.03);
background:
    transparent;
color:
    inherit
}

.controls{
    margin - top : 8px
}

button
{
background:
    var(--accent);
color:
    white;
border:
    none;
padding:
    9px 14px;
    border - radius : 8px;
cursor:
    pointer;
    font - size : 14px;
    line - height : 1;
transition:
    transform 120ms ease, box - shadow 120ms ease;
}

button : focus - visible
{
outline:
    2px solid rgba(255, 255, 255, 0.08);
    outline - offset : 2px;
}
button : hover
{
background:
    linear - gradient(180deg, rgba(142, 255, 90, 0.18), rgba(83, 255, 60, 0.12));
transform:
    translateY(-1px);
    box - shadow : 0 6px 18px rgba(80, 255, 80, 0.06);
}

button.secondary
{
/* give secondary buttons a red hue while keeping contrast */
background:
    linear - gradient(180deg, rgba(255, 90, 90, 0.10), rgba(255, 60, 60, 0.06));
border:
    1px solid rgba(255, 80, 80, 0.45);
color:
#ffdede;
transition:
    background 120ms ease, transform 120ms ease, box - shadow 120ms ease;
}

button.secondary : hover
{
background:
    linear - gradient(180deg, rgba(255, 90, 90, 0.18), rgba(255, 60, 60, 0.12));
transform:
    translateY(-1px);
    box - shadow : 0 6px 18px rgba(255, 80, 80, 0.06);
}

.pins - grid
{
/* responsive grid for pins; centers items and auto-fits columns */
display:
    grid;
    grid - template - columns : repeat(auto - fit, minmax(56px, 1fr));
gap:
    8px;
    margin - top : 8px;
    justify - items : center;
}

.pin
{
width:
    56px;
height:
    56px;
    border - radius : 10px;
display:
    flex;
    align - items : center;
    justify - content : center;
background:
    var(--glass);
border:
    1px solid rgba(255, 255, 255, 0.03);
cursor:
    pointer
}

.pin.on{
    background : linear - gradient(180deg, var(--good), #17a34a);
box - shadow : 0 10px 30px rgba(46, 160, 67, 0.14)
}

.pin.out
{
width:
    68px;
height:
    48px;
    border - radius : 8px
}

#vhdl - input {
width : 100 % ;
height : 160px;
background : #07121a;
border - radius : 8px;
padding : 12px;
color : #bfe8ff;
border : 1px solid rgba(255, 255, 255, 0.04);
resize : vertical
}

/* mobile / small screens tweaks */
@media(max - width : 600px){
    header{
        padding : 12px 14px;
}

main
{
padding:
    12px;
gap:
    12px;
}

button
{
padding:
    11px 14px;
    font - size : 15px;
}

.pin
{
width:
    48px;
height:
    48px;
}

.pin.out
{
width:
    64px;
height:
    44px;
}

#vhdl - input {
height : 140px;
padding : 10px;
}
}

.vhdl - actions
{
    margin - top : 8px;
display:
    flex;
gap:
    8px;
    flex - wrap : wrap
}

#parsed - rules {
margin - top : 8px
}

.parsed
{
background:
    rgba(255, 255, 255, 0.02);
padding:
    8px;
    border - radius : 8px;
    margin - bottom : 8px;
display:
    flex;
    align - items : center;
    justify - content : space - between
}

.parsed.left
{
    max - width : 75 % ;
    word - break : break - word
}

.small{
    gap : 6px
}

    .muted
{
color:
    var(--muted);
    font - size : 13px
}

footer
{
    text - align : center;
padding:
    12px;
color:
    var(--muted);
    font - size : 13px
}

@media(max - width : 900px){
    main{
        flex - direction : column
    }

#left {
    max -
    width : none
}
}
)rawliteral";

const char MAIN_JS[] = R"rawliteral(
// -----------------------
// Configuration (mirror your PinMap.h)
// -----------------------
let inputPins = [26,27,25,33,32,35,34];   // A..G
let outputPins = [19,18,5,17,16,4,0,2];   // available outputs

// state for simulated inputs (A..G)
let simulatedInputs = {};

// ---------- Utility: simplify VHDL / convert VHDL ops to our expr ----------
function vhdlToExpr(v) {
  // convert to lowercase for detection but preserve letters A..Z
  // We'll operate case-insensitively on keywords.
  let s = v.trim();
  // replace VHDL operators with our symbols
  s = s.replace(/\bAND\b/gi, "&");
  s = s.replace(/\bOR\b/gi, "|");
  s = s.replace(/\bXOR\b/gi, "^");
  s = s.replace(/\bNOT\b/gi, "!");
  // handle NAND/NOR/XNOR by replacing token with a form we can later convert:
  s = s.replace(/\bNAND\b/gi, "~&");
  s = s.replace(/\bNOR\b/gi, "~|");
  s = s.replace(/\bXNOR\b/gi, "~^");
  // remove duplicate spaces
  s = s.replace(/\s+/g, ' ');
  return s;
}

// Parse simple concurrent signal assignments from VHDL text.
// Looks for patterns like: <signal> <= <expression> ;
function parseVHDL(vhdlText) {
  const lines = vhdlText.split(/\r?\n/);
  const assignments = [];
  const assignRx = /^\s*([A-Za-z_][A-Za-z0-9_]*)\s*<=\s*(.+?)\s*;\s*$/;
  for (let raw of lines) {
    // ignore comments
    let line = raw.replace(/--.*$/,'').trim();
    if (!line) continue;
    const m = line.match(assignRx);
    if (m) {
      let left = m[1].trim();
      let right = m[2].trim();
      // convert VHDL operators to our infix symbols
      let expr = vhdlToExpr(right);
      // basic cleanup: remove trailing semicolons or enclosing parentheses spacing
      expr = expr.replace(/;\s*$/,'').trim();
      assignments.push({left:left, expr:expr});
    }
  }
  return assignments;
}

// Map signal name -> output pin number
// Auto-detects names like P19 => 19
function autoMapOutput(name) {
  // If name is P<number> or p<number>
  let m = name.match(/^P(\d{1,3})$/i);
  if (m) {
    let num = parseInt(m[1]);
    // check if that num exists in our outputPins list
    if (outputPins.indexOf(num) !== -1) return num;
  }
  return null;
}

// Build mapping UI for any outputs that couldn't be auto-mapped
function buildParsedUI(parsedAssignments) {
  const container = document.getElementById('parsed-rules');
  container.innerHTML = '';
  parsedAssignments.forEach((a, idx) => {
    const div = document.createElement('div');
    div.className = 'parsed';
    const left = document.createElement('div');
    left.className='left';
    left.innerHTML = `<strong>${a.left}</strong> &lt;= <code>${a.expr}</code>`;
    const right = document.createElement('div');
    // try auto-map
    let auto = autoMapOutput(a.left);
    const sel = document.createElement('select');
    sel.dataset.idx = idx;
    sel.title = 'Map VHDL signal to physical output pin';
    const emptyOpt = document.createElement('option');
    emptyOpt.value = '';
    emptyOpt.textContent = auto ? `Auto → P${auto}` : 'Select output pin...';
    sel.appendChild(emptyOpt);
    // add output pin options
    outputPins.forEach(p => {
      const o = document.createElement('option');
      o.value = p;
      o.textContent = p;
      if (auto === p) o.selected = true;
      sel.appendChild(o);
    });
    right.appendChild(sel);
    // allow edit of expression
    const editBtn = document.createElement('button');
    editBtn.textContent = 'Edit';
    editBtn.style.marginLeft = '8px';
    editBtn.onclick = () => {
      const newExpr = prompt('Edit logic expression for ' + a.left, a.expr);
      if (newExpr !== null) {
        a.expr = newExpr.trim();
        buildParsedUI(parsedAssignments);
      }
    };
    right.appendChild(editBtn);

    const removeBtn = document.createElement('button');
    removeBtn.textContent = 'Remove';
    removeBtn.className = 'secondary';
    removeBtn.style.marginLeft = '8px';
    removeBtn.onclick = () => {
      parsedAssignments.splice(idx,1);
      buildParsedUI(parsedAssignments);
    };
    right.appendChild(removeBtn);

    div.appendChild(left);
    div.appendChild(right);
    container.appendChild(div);
  });
}

// Gather final rules (with mapping) from the parsed UI
function collectRulesFromParsed(parsed) {
  const rules = [];
  const selects = document.querySelectorAll('#parsed-rules select');
  selects.forEach(s => {
    const idx = parseInt(s.dataset.idx);
    const mapPin = s.value ? parseInt(s.value) : null;
    const item = parsed[idx];
    if (!mapPin) {
      // if still unmapped try autoMap
      const auto = autoMapOutput(item.left);
      if (auto) {
        rules.push({output:auto, expression: item.expr});
      } else {
        // skip unmapped items
      }
    } else {
      rules.push({output:mapPin, expression: item.expr});
    }
  });
  return rules;
}

// Upload rules to ESP
function uploadRules(rules) {
  if (!rules || !rules.length) {
    alert('No rules to upload.');
    return;
  }
  fetch('/updateLogic', {
    method: 'POST',
    headers: {'Content-Type':'application/json'},
    body: JSON.stringify({rules: rules})
  }).then(resp => {
    if (resp.ok) {
      alert('Rules uploaded to ESP!');
    } else {
      resp.text().then(t=>alert('Upload failed: '+t));
    }
  }).catch(e => alert('Upload error: '+e));
}

// Evaluate rules in-browser using existing simple evaluator (simulate)
// This is useful to preview outputs from the VHDL before upload.
function evaluateExprBrowser(expr) {
  // We'll reuse the simple shunting-yard / postfix evaluator used earlier
  function simplify(expr) {
    return expr.replace(/\bAND\b/gi,'&').replace(/\bOR\b/gi,'|').replace(/\bXOR\b/gi,'^').replace(/\bNOT\b/gi,'!').replace(/\bNAND\b/gi,'~&').replace(/\bNOR\b/gi,'~|').replace(/\bXNOR\b/gi,'~^').replace(/\s+/g,'');
  }
  function isAlpha(c) { return /^[A-Z]$/.test(c); }
  function precedence(op){ if(op=='!')return 4; if(op=='&'||op=='~&')return 3; if(op=='^'||op=='~^')return 2; if(op=='|'||op=='~|')return 1; return 0; }
  function infixToPostfix(expr) {
    expr = simplify(expr);
    const out = [];
    const ops = [];
    for (let i=0;i<expr.length;) {
      const c = expr[i];
      if (isAlpha(c) || c=='0' || c=='1') { out.push(c); i++; continue; }
      if (c=='!') { ops.push('!'); i++; continue; }
      if (c=='~' && i+1<expr.length) { const op='~'+expr[i+1]; while(ops.length && precedence(ops[ops.length-1])>=precedence(op)) out.push(ops.pop()); ops.push(op); i+=2; continue; }
      if ('&|^'.includes(c)) { const op=c; while(ops.length && precedence(ops[ops.length-1])>=precedence(op)) out.push(ops.pop()); ops.push(op); i++; continue; }
      if (c=='(') { ops.push('('); i++; continue; }
      if (c==')') { while(ops.length && ops[ops.length-1] != '(') out.push(ops.pop()); if (ops.length) ops.pop(); i++; continue; }
      i++;
    }
    while(ops.length) out.push(ops.pop());
    return out;
  }
  function applyOp(op,a,b) {
    if (op=='&') return a && b;
    if (op=='|') return a || b;
    if (op=='^') return (!!a) != (!!b);
    if (op=='~&') return !(a && b);
    if (op=='~|') return !(a || b);
    if (op=='~^') return !(!!a != !!b);
    return false;
  }
  function evalPostfix(postfix) {
    const st=[];
    for (let tok of postfix) {
      if (tok.length==1 && isAlpha(tok)) {
        st.push(!!simulatedInputs[tok]);
      } else if (tok=='0' || tok=='1') {
        st.push(tok=='1');
      } else if (tok=='!') {
        if (!st.length) return false;
        const a = st.pop();
        st.push(!a);
      } else {
        if (st.length < 2) return false;
        const b = st.pop();
        const a = st.pop();
        st.push(applyOp(tok,a,b));
      }
    }
    return st.length ? st[st.length-1] : false;
  }
  try {
    const postfix = infixToPostfix(expr);
    return evalPostfix(postfix);
  } catch(e) {
    return false;
  }
}

// Render parsed items and allow mapping/editing
let lastParsed = [];
function translateAndShow() {
  const vhdl = document.getElementById('vhdl-input').value;
  if (!vhdl.trim()) { alert('Paste VHDL first'); return; }
  const parsed = parseVHDL(vhdl);
  lastParsed = parsed.slice(); // keep copy
  buildParsedUI(parsed);
  // auto-evaluate using simulatedInputs to show temporary outputs
  setTimeout(()=>{ previewParsedEvaluation(parsed); }, 50);
}

function previewParsedEvaluation(parsed) {
  // clear all outputs first
  outputPins.forEach(p => {
    const el = document.getElementById('pin-'+p);
    if (el) el.classList.remove('on');
  });
  // evaluate each parsed assignment if mapped or auto-mapped
  parsed.forEach((a, idx) => {
    let pin = autoMapOutput(a.left);
    const sel = document.querySelector('#parsed-rules select[data-idx="'+idx+'"]');
    if (sel && sel.value) pin = parseInt(sel.value);
    if (!pin) return;
    const val = evaluateExprBrowser(a.expr);
    const el = document.getElementById('pin-'+pin);
    if (el) el.classList.toggle('on', !!val);
  });
}

// ---- Inputs UI ----
function initInputs() {
  const container = document.getElementById('input-pins');
  container.innerHTML = '';
  const state = document.getElementById('input-state');
  state.innerHTML = '';
  for (let i=0;i<inputPins.length;i++) {
    const pin = inputPins[i];
    const name = String.fromCharCode(65+i); // A,B,C...
    simulatedInputs[name] = false;
    const btn = document.createElement('div');
    btn.className='pin';
    btn.id = 'pin-sim-'+name;
    btn.textContent = name;
    btn.onclick = () => {
      simulatedInputs[name] = !simulatedInputs[name];
      btn.classList.toggle('on', simulatedInputs[name]);
      // re-eval parsed preview
      if (lastParsed.length) previewParsedEvaluation(lastParsed);
    };
    container.appendChild(btn);

    const disp = document.createElement('div');
    disp.className='pin';
    disp.id = 'pin-display-'+name;
    disp.textContent = name;
    state.appendChild(disp);
  }
}

function initOutputs() {
  const oDiv = document.getElementById('output-pins');
  oDiv.innerHTML = '';
  for (let p of outputPins) {
    const el = document.createElement('div');
    el.className = 'pin out';
    el.id = 'pin-'+p;
    el.textContent = p;
    oDiv.appendChild(el);
  }
}

// ---- Event wiring ----
window.addEventListener('load', () => {
  document.getElementById('add-rule').addEventListener('click', () => {
    // add empty editable rule
    const container = document.getElementById('logic-rules');
    const div = document.createElement('div');
    div.className='rule';
    div.innerHTML = '<select class="outPin">'+ outputPins.map(p=>'<option value="'+p+'">'+p+'</option>').join('') + '</select>' +
                    '<input class="expr" placeholder="(A&B)|(!C)">' +
                    '<button class="del">✖</button>';
    container.appendChild(div);
    div.querySelector('.del').onclick = () => div.remove();
  });

  document.getElementById('upload-rules').addEventListener('click', () => {
    // collect from rule editor
    const arr=[];
    document.querySelectorAll('.rule').forEach(d => {
      const out = parseInt(d.querySelector('.outPin').value);
      const expr = d.querySelector('.expr').value.trim();
      if (expr) arr.push({output: out, expression: expr});
    });
    if (!arr.length) { alert('No rules found in editor'); return; }
    uploadRules(arr);
  });

  document.getElementById('translate-vhdl').addEventListener('click', () => translateAndShow());
  document.getElementById('upload-vhdl').addEventListener('click', () => {
    translateAndShow();
    setTimeout(()=> {
      // collect mappings & upload
      const mapped = collectRulesFromParsed(lastParsed);
      if (!mapped.length) { alert('No mapped rules to upload. Map outputs first.'); return; }
      uploadRules(mapped);
    }, 150);
  });

  document.getElementById('clear-vhdl').addEventListener('click', () => {
    document.getElementById('vhdl-input').value='';
    document.getElementById('parsed-rules').innerHTML='';
    lastParsed = [];
  });

  initInputs();
  initOutputs();

  // start websocket to update real board outputs (if available)
  startWS();
});

// ---- WebSocket receiver (board -> UI) ----
let socket = null;
function startWS() {
  // Try websocket first; if unavailable, fall back to polling /pins every 200ms
  try {
    socket = new WebSocket(`ws://${location.host}/ws`);
    socket.onmessage = e => {
      const data = JSON.parse(e.data);
      for (let p in data) {
        const el = document.getElementById('pin-'+p);
        if (!el) continue;
        el.classList.toggle('on', !!data[p]);
      }
    };
    socket.onopen = () => console.log('ws open');
    socket.onclose = () => {
      console.log('ws closed, switching to polling');
      // start polling if ws closes
      startPollingPins();
    };
    socket.onerror = () => {
      console.log('ws error, switching to polling');
      startPollingPins();
    };
  } catch (e) {
    console.warn('ws error', e);
    startPollingPins();
  }
}

let pollInterval = null;
function startPollingPins() {
  if (pollInterval) return;
  async function poll() {
    try {
      const resp = await fetch('/pins');
      if (!resp.ok) return;
      const data = await resp.json();
      for (let p in data) {
        const el = document.getElementById('pin-'+p);
        if (!el) continue;
        el.classList.toggle('on', !!data[p]);
      }
    } catch (e) {
      console.warn('poll error', e);
    }
  }
  poll();
  pollInterval = setInterval(poll, 200);
}
)rawliteral";

#endif
