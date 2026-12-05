import os, time, random, csv, io, sqlite3
from flask import Flask, jsonify, request, render_template, Response

BASE = os.path.dirname(os.path.abspath(__file__))
DB = os.path.join(BASE, "truetank.db")

app = Flask(__name__)
API_KEY = os.environ.get("OFFGRID_KEY", "change-me")   # the ESP32 will send this later

# PLACEHOLDER frequencies (Hz), used only by demo mode.
# Replace them with your REAL measured values once you have a sensor.
REFERENCE = {"air": 145200, "petrol": 138000, "e20": 131500, "water": 112000}
LABELS = {
    "air":    ("No sample", "idle"),
    "petrol": ("Normal petrol", "ok"),
    "e20":    ("Ethanol blend detected", "warn"),
    "water":  ("Water detected", "bad"),
}

def run(sql, args=(), fetch=False):
    con = sqlite3.connect(DB)
    con.row_factory = sqlite3.Row
    try:
        cur = con.execute(sql, args)
        rows = cur.fetchall() if fetch else None
        con.commit()
        return rows
    finally:
        con.close()

run("""CREATE TABLE IF NOT EXISTS readings(
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    t REAL, freq REAL, temp REAL,
    sample TEXT, verdict TEXT, level TEXT, simulated INTEGER)""")

def classify(freq):
    key = min(REFERENCE, key=lambda k: abs(REFERENCE[k] - freq))
    label, level = LABELS[key]
    return key, label, level

def add_reading(freq, temp, simulated):
    key, label, level = classify(freq)
    run("INSERT INTO readings(t,freq,temp,sample,verdict,level,simulated) VALUES(?,?,?,?,?,?,?)",
        (time.time(), freq, temp, key, label, level, int(simulated)))
    # keep the table small: only the newest 5000 rows
    run("DELETE FROM readings WHERE id < (SELECT MAX(id) - 5000 FROM readings)")

def to_dict(r):
    d = dict(r)
    d["simulated"] = bool(d["simulated"])
    return d

@app.route("/")
def index():
    return render_template("index.html")

# The ESP32 will POST here later
@app.route("/api/reading", methods=["POST"])
def post_reading():
    if request.headers.get("X-API-Key") != API_KEY:
        return jsonify(error="bad key"), 401
    data = request.get_json(force=True)
    add_reading(float(data["freq"]), float(data["temp"]), simulated=False)
    return jsonify(ok=True)

# Demo mode: the page fakes readings so you can build the design now
@app.route("/api/demo/<name>", methods=["POST"])
def demo(name):
    if name not in REFERENCE:
        return jsonify(error="unknown"), 404
    freq = REFERENCE[name] + random.randint(-400, 400)
    temp = round(29 + random.uniform(-0.4, 0.4), 1)
    add_reading(freq, temp, simulated=True)
    return jsonify(ok=True)

@app.route("/api/state")
def state():
    rows = run("SELECT * FROM readings ORDER BY id DESC LIMIT 60", fetch=True)
    hist = [to_dict(r) for r in reversed(rows)]
    count = run("SELECT COUNT(*) AS c FROM readings", fetch=True)[0]["c"]
    latest = None
    if hist:
        latest = dict(hist[-1])
        latest["age"] = round(time.time() - latest["t"], 1)
    return jsonify(latest=latest, history=hist, count=count)

@app.route("/api/clear", methods=["POST"])
def clear():
    run("DELETE FROM readings")
    return jsonify(ok=True)

@app.route("/api/export.csv")
def export_csv():
    rows = run("SELECT * FROM readings ORDER BY id", fetch=True)
    buf = io.StringIO()
    w = csv.writer(buf)
    w.writerow(["time_ist", "freq_hz", "temp_c", "sample", "verdict", "simulated"])
    for r in rows:
        ist = time.gmtime(r["t"] + 19800)   # UTC + 5:30, because the server clock is UTC
        w.writerow([time.strftime("%Y-%m-%d %H:%M:%S", ist),
                    r["freq"], r["temp"], r["sample"], r["verdict"], bool(r["simulated"])])
    return Response(buf.getvalue(), mimetype="text/csv",
                    headers={"Content-Disposition": "attachment; filename=truetank_readings.csv"})

if __name__ == "__main__":
    app.run(debug=True)