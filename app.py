import os, select, threading, time, re, json, subprocess
from flask import Flask, render_template, request, jsonify, session
from pathlib import Path

app = Flask(__name__)
app.secret_key = "fintrack-secret-2025"

BASE_DIR  = os.path.dirname(os.path.abspath(__file__))
C_BINARY  = os.path.join(BASE_DIR, "c_project", "finance_tracker")
DATA_DIR  = os.path.join(BASE_DIR, "c_project", "data")
C_DIR     = os.path.join(BASE_DIR, "c_project")

# Per-session process store
processes = {}
lock = threading.Lock()

def strip_ansi(text):
    return re.sub(r'\x1b\[[0-9;]*[mA-Za-z]|\x1b\[\d*[JH]', '', text)

def read_fd(fd, timeout=1.2):
    """Read all available output from fd until quiet."""
    output = b""
    deadline = time.time() + timeout
    while time.time() < deadline:
        try:
            r, _, _ = select.select([fd], [], [], 0.08)
            if r:
                chunk = os.read(fd, 4096)
                if not chunk:
                    break
                output += chunk
                deadline = time.time() + 0.3
        except OSError:
            break
    return strip_ansi(output.decode("utf-8", errors="replace"))

class FinTrackProcess:
    def __init__(self):
        os.makedirs(DATA_DIR, exist_ok=True)
        self.proc = subprocess.Popen(
            [C_BINARY],
            stdin=subprocess.PIPE,
            stdout=subprocess.PIPE,
            stderr=subprocess.PIPE,
            cwd=C_DIR,
            text=True
        )
        self.master_fd = self.proc.stdout.fileno()
        self.alive = True

    def send(self, text):
        if self.alive:
            try:
                self.proc.stdin.write(text + "\n")
                self.proc.stdin.flush()
            except OSError:
                self.alive = False

    def read(self, timeout=1.2):
        return read_fd(self.master_fd, timeout)

    def close(self):
        self.alive = False
        try:
            self.proc.kill()
            self.proc.wait(timeout=2)
        except Exception:
            pass
        try:
            os.close(self.master_fd)
        except Exception:
            pass

def get_or_create_process(sid):
    with lock:
        if sid not in processes or not processes[sid].alive:
            processes[sid] = FinTrackProcess()
    return processes[sid]

@app.route("/")
def index():
    import uuid
    if "sid" not in session:
        session["sid"] = str(uuid.uuid4())
    return render_template("index.html")

@app.route("/api/start", methods=["POST"])
def start():
    sid = session.get("sid", "default")
    # Kill old process if any
    with lock:
        if sid in processes:
            processes[sid].close()
    proc = get_or_create_process(sid)
    output = proc.read(timeout=1.5)
    return jsonify({"output": output, "status": "ok"})

@app.route("/api/send", methods=["POST"])
def send():
    sid = session.get("sid", "default")
    data = request.json or {}
    inp = str(data.get("input", "")).strip()
    proc = get_or_create_process(sid)
    proc.send(inp)
    output = proc.read(timeout=1.0)
    alive = proc.alive
    # detect exit
    if "Goodbye" in output or "goodbye" in output.lower():
        proc.close()
        with lock:
            processes.pop(sid, None)
        alive = False
    return jsonify({"output": output, "alive": alive})

@app.route("/api/reset", methods=["POST"])
def reset():
    sid = session.get("sid", "default")
    import shutil
    with lock:
        if sid in processes:
            processes[sid].close()
            processes.pop(sid, None)
    # wipe data so PIN setup runs fresh
    if os.path.exists(DATA_DIR):
        shutil.rmtree(DATA_DIR)
    return jsonify({"status": "reset"})

if __name__ == "__main__":
    app.run(debug=False, port=5050, threaded=True)
