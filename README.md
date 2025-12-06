# Atlas ML

**Offline, Terminal-Based ML Experiment Tracker**

[![PyPI version](https://badge.fury.io/py/atlas-ml.svg)](https://badge.fury.io/py/atlas-ml)
[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](https://opensource.org/licenses/MIT)
[![Python 3.8+](https://img.shields.io/badge/python-3.8+-blue.svg)](https://www.python.org/downloads/)

---

**Atlas ML** is a lightweight, local-first ML experiment tracker with a Weights & Biases style dashboard in your terminal. Zero network dependencies.

Python logger + C-powered TUI for maximum performance and minimal overhead.

## Why Atlas?

- **100% Offline:** No cloud, no sign-ups, no API keys
- **Blazing Fast:** C-based TUI with `ncurses`
- **SSH-Friendly:** Monitor training remotely or in `tmux` (upcoming)
- **Simple Storage:** Local JSONL files in `atlas_runs/`

---

## Installation

**System Dependencies (Required):**
```bash
# Ubuntu/Debian
sudo apt update && sudo apt install gcc libncursesw5-dev libcjson-dev python3-dev

# Fedora/RHEL
sudo dnf install gcc ncurses-devel cjson-devel python3-devel
```

**Install Atlas:**
```bash
pip install atlas-ml
```

## Quick Start

**1. Track Your Experiments:**
```python
import atlas_ml as atlas
import time, random

atlas.init(name="gpt-training", config={"lr": 0.001, "batch_size": 64})

for epoch in range(100):
    loss = 1.0 / (epoch + 1) + random.random() * 0.1
    atlas.log({"loss": loss, "val_acc": epoch/100, "epoch": epoch})
    time.sleep(0.1)

atlas.finish()
```

**2. Launch Dashboard:**
```bash
atlas
```

## TUI Controls

| Key | Action |
|-----|--------|
| `TAB`/Arrows | Switch panels |
| `Left`/`Right` | Navigate charts |
| `Ctrl+L` | Refresh |
| `q` | Quit |

## Data Structure
```
atlas_runs/
├── latest-run -> run-a1b2c3/
└── run-a1b2c3/
    ├── config.json
    ├── metadata.json
    ├── metrics.jsonl
    └── summary.json
```

## Contributing
Contributions are welcome! 

**Build locally:**
```bash
python3 setup.py sdist bdist_wheel
pip install dist/*.whl --force-reinstall
```

## License

MIT License