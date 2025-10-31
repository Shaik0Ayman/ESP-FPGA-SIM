
let inputPins = [26,27,25,33,32,35,34];  // pins on the esp for inputs A..G
let outputPins = [19,18,5,17,16,4,0,2];  // pins on the esp for outputs 


let simulatedInputs = {};

// Convert VHDL expression to my dumb format
function vhdlToExpr(v) {
  let s = v.trim();
  //not me making up symbols for operators
  s = s.replace(/\bAND\b/gi, "&"); 
  s = s.replace(/\bOR\b/gi, "|");
  s = s.replace(/\bXOR\b/gi, "^");
  s = s.replace(/\bNOT\b/gi, "!");
  // handle NAND/NOR/XNOR with symbols i made up
  s = s.replace(/\bNAND\b/gi, "~&");
  s = s.replace(/\bNOR\b/gi, "~|");
  s = s.replace(/\bXNOR\b/gi, "~^");
  // for those dumb people who put multiple spaces
  s = s.replace(/\s+/g, ' ');
  return s;
}


//looking for vhdl that make sense;
function parseVHDL(vhdlText) {
  const lines = vhdlText.split(/\r?\n/);
  const assignments = [];
  const assignRx = /^\s*([A-Za-z_][A-Za-z0-9_]*)\s*<=\s*(.+?)\s*;\s*$/; 
  for (let raw of lines) {
    //for those who copy past code from somewhere else with comments
    let line = raw.replace(/--.*$/,'').trim();
    if (!line) continue;
    const m = line.match(assignRx);
    if (m) {
      let left = m[1].trim();
      let right = m[2].trim();
      //that funcion i made to convert the vhdl expression to my dumb format
      let expr = vhdlToExpr(right);
      // for dirty code
      expr = expr.replace(/;\s*$/,'').trim();
      assignments.push({left:left, expr:expr});
    }
  }
  return assignments;
}

// Map signal name -> output pin number
function autoMapOutput(name) {
  let m = name.match(/^P(\d{1,3})$/i); //i used ai for this cus im lazy
  if (m) {
    let num = parseInt(m[1]);
    // to check if the pin even exists
    if (outputPins.indexOf(num) !== -1) return num;
  }
  return null;
}

// Build mapping UI for any outputs that couldn't be auto-mapped becuase the auto map functions don't know about them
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
    socket.onclose = () => setTimeout(startWS, 2000);
  } catch(e) {
    console.warn('ws error', e);
  }
}