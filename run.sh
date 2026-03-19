#!/bin/bash
# FinTrack Web Interface Launcher
echo ""
echo "  ╔══════════════════════════════════════╗"
echo "  ║   FinTrack Web Interface Launcher    ║"
echo "  ╚══════════════════════════════════════╝"
echo ""

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
cd "$SCRIPT_DIR"

# Build C project if not built
if [ ! -f "c_project/finance_tracker" ]; then
    echo "  Building C project..."
    cd c_project && make && cd ..
fi

# Check python3
if ! command -v python3 &>/dev/null; then
    echo "  ERROR: python3 not found. Install Python 3."
    exit 1
fi

# Install flask if missing
python3 -c "import flask" 2>/dev/null || pip3 install flask --break-system-packages -q

echo "  ✔  Starting server at http://localhost:5050"
echo "  ✔  Open your browser and go to: http://localhost:5050"
echo ""
echo "  Press Ctrl+C to stop."
echo ""
python3 app.py
