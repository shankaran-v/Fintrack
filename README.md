# 💰 FinTrack — Interactive Web Terminal
### A web interface that runs your C program live and passes real inputs/outputs

---

## 🚀 How to Run

### Step 1 — Make sure you have Python 3 and GCC installed
```bash
python3 --version   # needs 3.7+
gcc --version       # needs any recent GCC
```

### Step 2 — Install Flask (once)
```bash
pip3 install flask
```

### Step 3 — Launch the server
```bash
bash run.sh
```
Or directly:
```bash
python3 app.py
```

### Step 4 — Open in browser
```
http://localhost:5050
```

---

## 🎮 How to Use

1. Click **▶ Start Program** — this launches the C binary as a real subprocess
2. The program output appears in the terminal panel, **exactly as it would in a real terminal**
3. Use the **Quick Action buttons** on the left to send menu choices instantly
4. Or type directly in the input bar and press Enter
5. The **Context Hint** panel tells you what to type next
6. Use the **category pills** and **common input pills** for fast input
7. **↑↓ arrow keys** navigate your input history

---

## 🏗️ Architecture

```
Browser  ←→  Flask (app.py)  ←→  C Program (finance_tracker)
               │
               └── PTY (pseudo-terminal) bridges web ↔ C process
```

- Flask spawns the C binary via a **PTY (pseudo-terminal)** — exactly like a real terminal
- Your inputs are written to the PTY stdin
- The C program's output is read from PTY stdout and sent to the browser
- Data persists in `c_project/data/` between sessions
- Click **↺ Reset** to wipe data and start fresh

---

## 📁 File Structure
```
fintrack_web/
├── app.py              ← Flask backend (PTY bridge)
├── run.sh              ← Launcher script
├── templates/
│   └── index.html      ← Web UI (HTML/CSS/JS)
└── c_project/          ← The full C project
    ├── finance_tracker ← Compiled binary
    ├── src/
    ├── include/
    ├── Makefile
    └── data/           ← Persistent data files
```

---

## ⚙️ Requirements
- Python 3.7+
- Flask (`pip3 install flask`)
- GCC
- Linux or macOS (PTY is Unix-only)

---
