#!/usr/bin/env bash
set -euo pipefail

N="${1:-10}"
MATLAB_ROOT="${MATLAB_ROOT:-/opt/MATLAB/R2026b}"
MCP_SERVER="${MCP_SERVER:-$(command -v matlab-mcp-server)}"

export N MATLAB_ROOT MCP_SERVER

python3 <<'PY'
import json
import os
from pathlib import Path

n = int(os.environ["N"])
root = Path.cwd()
config_path = root / ".mcp.json"

config = (
    json.loads(config_path.read_text())
    if config_path.exists()
    else {}
)

servers = config.setdefault("mcpServers", {})

for i in range(1, n + 1):
    worker = root / ".matlab-workers" / str(i)
    worker.mkdir(parents=True, exist_ok=True)

    logs = worker / "logs"
    logs.mkdir(exist_ok=True)

    servers[f"matlab{i}"] = {
        "command": os.environ["MCP_SERVER"],
        "args": [
            f"--matlab-root={os.environ['MATLAB_ROOT']}",
            "--matlab-session-mode=new",
            "--initialize-matlab-on-startup=true",
            "--matlab-display-mode=nodesktop",
            f"--initial-working-folder={worker}",
            f"--log-folder={logs}",
            "--disable-telemetry=true"
        ]
    }

config_path.write_text(json.dumps(config, indent=2) + "\n")
PY

claude mcp list
