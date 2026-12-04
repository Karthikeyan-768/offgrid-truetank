const ON_DEVICE = false;   // make_page.py turns this to true for the ESP32 copy

const $ = id => document.getElementById(id);
const MIN = 100000, MAX = 160000;   // gauge range in Hz (placeholder)

// PLACEHOLDER frequencies (Hz). Replace with your REAL measured values.
const REFERENCE = { air: 145200, petrol: 138000, e20: 131500, water: 112000 };
const LABELS = {
  air:    ["No sample", "idle"],
  petrol: ["Normal petrol", "ok"],
  e20:    ["Ethanol blend detected", "warn"],
  water:  ["Water detected", "bad"]
};

let base = null, timer = null, history = [], fails = 0;

function classify(freq) {
  const key = Object.keys(REFERENCE).reduce((a, b) =>
    Math.abs(REFERENCE[a] - freq) <= Math.abs(REFERENCE[b] - freq) ? a : b);
  return { sample: key, verdict: LABELS[key][0], level: LABELS[key][1] };
}

function msg(text, cls) {
  $("connMsg").textContent = text;
  $("connMsg").className = "msg " + (cls || "");
}

function setStatus(online, text) {
  $("status").className = "status " + (online ? "online" : "offline");
  $("statusText").textContent = text;
}

/* ---------- talk to the ESP32 ---------- */
async function getReading(url) {
  const ctl = new AbortController();
  const t = setTimeout(() => ctl.abort(), 3000);
  try {
    const res = await fetch(url + "/data", { signal: ctl.signal, cache: "no-store" });
    if (!res.ok) throw new Error("HTTP " + res.status);
    const d = await res.json();
    const freq = Number(d.freq), temp = Number(d.temp);
    if (!isFinite(freq) || !isFinite(temp)) throw new Error("format");
    return { freq, temp };
  } finally { clearTimeout(t); }
}

async function connect() {
  let ip = $("ip").value.trim().replace(/^https?:\/\//, "").replace(/\/.*$/, "");
  if (!/^[\w.-]+(:\d+)?$/.test(ip)) { msg("Enter a valid address, like 192.168.4.1", "err"); return; }
  if (location.protocol === "https:") {
    msg("This page is on https, so the browser blocks the device. Use demo mode, or open the page from the ESP32.", "err"); return;
  }
  msg("Connecting to " + ip + " …");
  $("connectBtn").disabled = true;
  try {
    await getReading("http://" + ip);
    base = "http://" + ip;
    try { localStorage.setItem("tt_ip", ip); } catch (e) {}
    $("connect").classList.add("hidden");
    $("dash").classList.remove("hidden");
    $("disconnectBtn").classList.remove("hidden");
    fails = 0;
    poll(); timer = setInterval(poll, 1000);
  } catch (e) {
    msg(e.message === "format"
      ? "The device answered, but not as {\"freq\":…, \"temp\":…}."
      : "Couldn't reach " + ip + ". Check the IP, the Wi-Fi, and that the ESP32 allows browser access (CORS).", "err");
  }
  $("connectBtn").disabled = false;
}

/* ---------- demo mode (no device) ---------- */
function demoReading() {
  const keys = Object.keys(REFERENCE);
  const key = keys[Math.floor(Date.now() / 8000) % 4];   // changes sample every 8 s
  return {
    freq: REFERENCE[key] + Math.round((Math.random() - .5) * 800),
    temp: +(29 + (Math.random() - .5) * .8).toFixed(1)
  };
}

function startDemo() {
  base = "demo"; fails = 0;
  $("connect").classList.add("hidden");
  $("dash").classList.remove("hidden");
  $("disconnectBtn").classList.remove("hidden");
  poll(); timer = setInterval(poll, 1000);
}

function disconnect() {
  clearInterval(timer); base = null;
  $("dash").classList.add("hidden");
  $("disconnectBtn").classList.add("hidden");
  $("connect").classList.remove("hidden");
  setStatus(false, "Not connected");
  msg("");
}

async function poll() {
  if (!base) return;
  try {
    const r = base === "demo" ? demoReading() : await getReading(base);
    fails = 0;
    const c = classify(r.freq);
    const rec = { t: Date.now(), freq: r.freq, temp: r.temp, ...c };
    history.push(rec);
    if (history.length > 500) history.shift();
    render(rec);
  } catch (e) {
    fails++;
    if (fails >= 3) setStatus(false, "Lost connection");
  }
}

/* ---------- show it ---------- */
function render(r) {
  setStatus(true, base === "demo" ? "Demo mode · simulated data" : "Connected · " + base.replace("http://", ""));
  $("freq").textContent = (r.freq / 1000).toFixed(2);
  $("temp").textContent = r.temp.toFixed(1);
  $("verdictText").textContent = r.verdict;
  $("verdict").className = "panel c4 verdict " + r.level;
  $("tankWrap").className = "tankWrap " + r.level;
  $("liquid").style.transform = "translateY(" + (r.level === "idle" ? 215 : 78) + "px)";
  const p = Math.min(1, Math.max(0, (r.freq - MIN) / (MAX - MIN)));
  $("needle").style.transform = "rotate(" + (-90 + p * 180) + "deg)";
  $("arc").style.strokeDashoffset = 251 - 251 * p;
  $("count").textContent = history.length;
  drawChart(history.slice(-60));
  drawRows(history);
}

function drawChart(data) {
  const c = $("chart"), g = c.getContext("2d"), w = c.width, h = c.height;
  g.clearRect(0, 0, w, h);
  g.strokeStyle = "rgba(120,165,210,.12)"; g.lineWidth = 1;
  for (let i = 1; i < 4; i++) { const y = h * i / 4; g.beginPath(); g.moveTo(0, y); g.lineTo(w, y); g.stroke(); }
  if (data.length < 2) return;
  const v = data.map(d => d.freq / 1000);
  const lo = Math.min(...v) - 1, hi = Math.max(...v) + 1;
  const pt = (val, i) => [i / (v.length - 1) * (w - 20) + 10, h - 20 - (val - lo) / (hi - lo) * (h - 40)];
  const grad = g.createLinearGradient(0, 0, 0, h);
  grad.addColorStop(0, "rgba(56,198,255,.35)"); grad.addColorStop(1, "rgba(56,198,255,0)");
  g.beginPath();
  v.forEach((val, i) => { const [x, y] = pt(val, i); i ? g.lineTo(x, y) : g.moveTo(x, y); });
  g.lineTo(w - 10, h); g.lineTo(10, h); g.closePath(); g.fillStyle = grad; g.fill();
  g.beginPath();
  v.forEach((val, i) => { const [x, y] = pt(val, i); i ? g.lineTo(x, y) : g.moveTo(x, y); });
  g.strokeStyle = "#38c6ff"; g.lineWidth = 3; g.shadowColor = "#38c6ff"; g.shadowBlur = 12; g.stroke();
  g.shadowBlur = 0;
}

function drawRows(data) {
  if (!data.length) return;
  $("rows").innerHTML = data.slice(-8).reverse().map(r =>
    "<tr><td>" + new Date(r.t).toLocaleTimeString() + "</td>" +
    "<td>" + (r.freq / 1000).toFixed(2) + "</td>" +
    "<td>" + r.temp.toFixed(1) + "</td>" +
    "<td><span class='tag " + r.level + "'>" + r.verdict + "</span></td></tr>"
  ).join("");
}

function exportCsv() {
  const lines = ["time,freq_hz,temp_c,sample,verdict"];
  history.forEach(r => lines.push([new Date(r.t).toLocaleString().replace(/,/g, ""),
    r.freq, r.temp, r.sample, '"' + r.verdict + '"'].join(",")));
  const a = document.createElement("a");
  a.href = URL.createObjectURL(new Blob([lines.join("\n")], { type: "text/csv" }));
  a.download = "truetank_readings.csv";
  a.click();
}

/* ---------- buttons ---------- */
$("connectBtn").onclick = connect;
$("ip").addEventListener("keydown", e => { if (e.key === "Enter") connect(); });
$("disconnectBtn").onclick = disconnect;
$("demoBtn").onclick = startDemo;
$("csvBtn").onclick = exportCsv;
$("clearBtn").onclick = () => { history = []; $("count").textContent = 0;
  $("rows").innerHTML = "<tr><td colspan='4' class='empty'>Cleared.</td></tr>"; drawChart([]); };
try { const saved = localStorage.getItem("tt_ip"); if (saved) $("ip").value = saved; } catch (e) {}

/* ---------- animated background ---------- */
(function () {
  const c = $("bg"), g = c.getContext("2d"); let w, h; const pts = [];
  function size() { w = c.width = innerWidth; h = c.height = innerHeight; }
  size(); addEventListener("resize", size);
  for (let i = 0; i < 55; i++) pts.push({ x: Math.random() * innerWidth, y: Math.random() * innerHeight,
    vx: (Math.random() - .5) * .3, vy: (Math.random() - .5) * .3 });
  (function tick() {
    g.clearRect(0, 0, w, h);
    pts.forEach(p => {
      p.x += p.vx; p.y += p.vy;
      if (p.x < 0 || p.x > w) p.vx *= -1;
      if (p.y < 0 || p.y > h) p.vy *= -1;
      g.fillStyle = "rgba(56,198,255,.5)"; g.beginPath(); g.arc(p.x, p.y, 1.6, 0, 7); g.fill();
    });
    for (let i = 0; i < pts.length; i++) for (let j = i + 1; j < pts.length; j++) {
      const d = Math.hypot(pts[i].x - pts[j].x, pts[i].y - pts[j].y);
      if (d < 120) { g.strokeStyle = "rgba(56,198,255," + (0.12 * (1 - d / 120)) + ")";
        g.beginPath(); g.moveTo(pts[i].x, pts[i].y); g.lineTo(pts[j].x, pts[j].y); g.stroke(); }
    }
    requestAnimationFrame(tick);
  })();
})();

/* ---------- when the ESP32 serves this page itself ---------- */
if (ON_DEVICE) {
  $("disconnectBtn").style.display = "none";
  $("ip").value = location.host;
  connect();
}