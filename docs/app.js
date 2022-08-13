const ROWS = 19;
const COLS = 29;
const CELL = 25;

const themeToggle = document.getElementById('themeToggle');
if (themeToggle) {
  themeToggle.addEventListener('click', () => {
    const cur = document.documentElement.getAttribute('data-theme') === 'light' ? 'dark' : 'light';
    document.documentElement.setAttribute('data-theme', cur);
    try { localStorage.setItem('theme', cur); } catch (e) {}
    drawGrid();
  });
}

const canvas = document.getElementById('mazeCanvas');
const ctx = canvas.getContext('2d');

let walls = Array.from({ length: ROWS }, () => Array(COLS).fill(false));
let start = { r: 1, c: 1 };
let goal = { r: ROWS - 2, c: COLS - 2 };
let visitedSet = new Set();
let pathSet = new Set();
let animTimer = null;
let pointerDown = false;
let paintWallVal = true;

const key = (r, c) => `${r},${c}`;

function generateDfsMaze() {
  stopAnim();
  visitedSet.clear();
  pathSet.clear();
  walls = Array.from({ length: ROWS }, () => Array(COLS).fill(true));
  start = { r: 1, c: 1 };
  goal = { r: ROWS - 2, c: COLS - 2 };

  const stack = [[1, 1]];
  walls[1][1] = false;
  const dirs = [[-2, 0], [2, 0], [0, -2], [0, 2]];

  while (stack.length > 0) {
    const [r, c] = stack[stack.length - 1];
    const choices = [];
    for (const [dr, dc] of dirs) {
      const nr = r + dr;
      const nc = c + dc;
      if (nr > 0 && nr < ROWS - 1 && nc > 0 && nc < COLS - 1 && walls[nr][nc]) {
        choices.push([nr, nc, r + dr / 2, c + dc / 2]);
      }
    }
    if (choices.length === 0) {
      stack.pop();
    } else {
      const [nr, nc, wr, wc] = choices[Math.floor(Math.random() * choices.length)];
      walls[wr][wc] = false;
      walls[nr][nc] = false;
      stack.push([nr, nc]);
    }
  }
  walls[start.r][start.c] = false;
  walls[goal.r][goal.c] = false;
  drawGrid();
  runComparison();
}

function clearWalls() {
  stopAnim();
  visitedSet.clear();
  pathSet.clear();
  walls = Array.from({ length: ROWS }, () => Array(COLS).fill(false));
  drawGrid();
  runComparison();
}

function stopAnim() {
  if (animTimer !== null) {
    clearTimeout(animTimer);
    animTimer = null;
  }
}

function neighbors(r, c) {
  const res = [];
  for (const [dr, dc] of [[-1, 0], [1, 0], [0, -1], [0, 1]]) {
    const nr = r + dr;
    const nc = c + dc;
    if (nr >= 0 && nr < ROWS && nc >= 0 && nc < COLS && !walls[nr][nc]) {
      res.push([nr, nc]);
    }
  }
  return res;
}

function solve(algo) {
  const parent = new Map();
  const visitedOrder = [];
  const seen = new Set();
  let found = false;

  if (algo === 'bfs') {
    const q = [[start.r, start.c]];
    seen.add(key(start.r, start.c));
    while (q.length > 0) {
      const [r, c] = q.shift();
      visitedOrder.push(key(r, c));
      if (r === goal.r && c === goal.c) { found = true; break; }
      for (const [nr, nc] of neighbors(r, c)) {
        const nk = key(nr, nc);
        if (!seen.has(nk)) {
          seen.add(nk);
          parent.set(nk, key(r, c));
          q.push([nr, nc]);
        }
      }
    }
  } else if (algo === 'dfs') {
    const st = [[start.r, start.c]];
    while (st.length > 0) {
      const [r, c] = st.pop();
      const k = key(r, c);
      if (seen.has(k)) continue;
      seen.add(k);
      visitedOrder.push(k);
      if (r === goal.r && c === goal.c) { found = true; break; }
      for (const [nr, nc] of neighbors(r, c)) {
        const nk = key(nr, nc);
        if (!seen.has(nk)) {
          if (!parent.has(nk)) parent.set(nk, k);
          st.push([nr, nc]);
        }
      }
    }
  } else {
    const gScore = new Map([[key(start.r, start.c), 0]]);
    const fScore = new Map([[key(start.r, start.c), Math.abs(start.r - goal.r) + Math.abs(start.c - goal.c)]]);
    const open = [[start.r, start.c]];
    const closed = new Set();

    while (open.length > 0) {
      open.sort((a, b) => (fScore.get(key(a[0], a[1])) ?? 1e9) - (fScore.get(key(b[0], b[1])) ?? 1e9));
      const [r, c] = open.shift();
      const k = key(r, c);
      if (closed.has(k)) continue;
      closed.add(k);
      visitedOrder.push(k);
      if (r === goal.r && c === goal.c) { found = true; break; }
      for (const [nr, nc] of neighbors(r, c)) {
        const nk = key(nr, nc);
        if (closed.has(nk)) continue;
        const tent = (gScore.get(k) ?? 1e9) + 1;
        if (tent < (gScore.get(nk) ?? 1e9)) {
          parent.set(nk, k);
          gScore.set(nk, tent);
          fScore.set(nk, tent + Math.abs(nr - goal.r) + Math.abs(nc - goal.c));
          open.push([nr, nc]);
        }
      }
    }
  }

  const path = [];
  if (found) {
    let cur = key(goal.r, goal.c);
    while (cur) {
      path.push(cur);
      if (cur === key(start.r, start.c)) break;
      cur = parent.get(cur);
    }
    path.reverse();
  }
  return { found, visitedOrder, path };
}

function drawGrid() {
  const light = document.documentElement.getAttribute('data-theme') === 'light';
  ctx.fillStyle = light ? '#f8fafc' : '#0b1020';
  ctx.fillRect(0, 0, canvas.width, canvas.height);

  for (let r = 0; r < ROWS; r++) {
    for (let c = 0; c < COLS; c++) {
      const k = key(r, c);
      let fill = light ? '#ffffff' : '#121933';
      if (walls[r][c]) fill = light ? '#334155' : '#1e293b';
      else if (pathSet.has(k)) fill = '#fbbf24';
      else if (visitedSet.has(k)) fill = 'rgba(56, 189, 248, 0.45)';
      if (r === start.r && c === start.c) fill = '#34d399';
      if (r === goal.r && c === goal.c) fill = '#f472b6';

      ctx.fillStyle = fill;
      ctx.fillRect(c * CELL + 1, r * CELL + 1, CELL - 2, CELL - 2);
    }
  }
}

function updateActiveMetrics(algo, res) {
  document.getElementById('statusLine').textContent = res.found
    ? `${algo.toUpperCase()} reached Goal in ${res.path.length} cells after visiting ${res.visitedOrder.length} cells.`
    : `${algo.toUpperCase()} found no path after visiting ${res.visitedOrder.length} reachable cells.`;

  const cards = [
    { val: res.visitedOrder.length, lbl: 'Nodes Visited' },
    { val: res.found ? res.path.length : '—', lbl: 'Path Length' },
    { val: res.found ? 'Reachable' : 'Blocked', lbl: 'Status' },
  ];
  document.getElementById('kpiGrid').innerHTML = cards
    .map((c) => `<div class="kpi-card"><div class="kpi-val">${c.val}</div><div class="kpi-lbl">${c.lbl}</div></div>`)
    .join('');
}

function runAnimated() {
  stopAnim();
  visitedSet.clear();
  pathSet.clear();
  const algo = document.getElementById('algoSelect').value;
  const delay = Number(document.getElementById('speedSelect').value);
  const res = solve(algo);
  updateActiveMetrics(algo, res);

  if (delay === 0) {
    res.visitedOrder.forEach((k) => visitedSet.add(k));
    res.path.forEach((k) => pathSet.add(k));
    drawGrid();
    return;
  }

  let vi = 0;
  let pi = 0;
  const step = () => {
    if (vi < res.visitedOrder.length) {
      visitedSet.add(res.visitedOrder[vi++]);
      drawGrid();
      animTimer = setTimeout(step, delay);
    } else if (pi < res.path.length) {
      pathSet.add(res.path[pi++]);
      drawGrid();
      animTimer = setTimeout(step, Math.max(12, delay));
    }
  };
  step();
}

function runComparison() {
  const algos = [
    { id: 'bfs', name: 'BFS', opt: 'Yes' },
    { id: 'astar', name: 'A* (Manhattan)', opt: 'Yes' },
    { id: 'dfs', name: 'DFS', opt: 'No' },
  ];
  const rows = algos.map((a) => {
    const r = solve(a.id);
    return `
      <tr>
        <td><strong>${a.name}</strong></td>
        <td class="num">${r.visitedOrder.length}</td>
        <td class="num">${r.found ? r.path.length : 'Blocked'}</td>
        <td>${r.found ? a.opt : '—'}</td>
      </tr>
    `;
  });
  document.getElementById('compareBody').innerHTML = rows.join('');
}

function cellFromEvent(evt) {
  const rect = canvas.getBoundingClientRect();
  const scaleX = canvas.width / rect.width;
  const scaleY = canvas.height / rect.height;
  const c = Math.floor(((evt.clientX - rect.left) * scaleX) / CELL);
  const r = Math.floor(((evt.clientY - rect.top) * scaleY) / CELL);
  if (r < 0 || r >= ROWS || c < 0 || c >= COLS) return null;
  return { r, c };
}

function applyBrush(cell, isFirst) {
  if (!cell) return;
  const brush = document.getElementById('brushSelect').value;
  if (brush === 'start') {
    if (!(cell.r === goal.r && cell.c === goal.c)) {
      start = cell;
      walls[cell.r][cell.c] = false;
    }
  } else if (brush === 'goal') {
    if (!(cell.r === start.r && cell.c === start.c)) {
      goal = cell;
      walls[cell.r][cell.c] = false;
    }
  } else {
    if ((cell.r === start.r && cell.c === start.c) || (cell.r === goal.r && cell.c === goal.c)) return;
    if (isFirst) paintWallVal = !walls[cell.r][cell.c];
    walls[cell.r][cell.c] = paintWallVal;
  }
  visitedSet.clear();
  pathSet.clear();
  drawGrid();
  runComparison();
}

canvas.addEventListener('mousedown', (e) => { pointerDown = true; applyBrush(cellFromEvent(e), true); });
canvas.addEventListener('mousemove', (e) => { if (pointerDown) applyBrush(cellFromEvent(e), false); });
window.addEventListener('mouseup', () => { pointerDown = false; });

document.getElementById('btnRun').addEventListener('click', runAnimated);
document.getElementById('btnCompare').addEventListener('click', () => { runComparison(); runAnimated(); });
document.getElementById('btnMaze').addEventListener('click', generateDfsMaze);
document.getElementById('btnClearWalls').addEventListener('click', clearWalls);

generateDfsMaze();
runAnimated();
