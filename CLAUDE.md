# Claude Rules

Follow all rules in .claude/rules/

## MATLAB Parallel Execution

Five independent MATLAB MCP servers are available.

Delegate independent tasks to parallel subagents.

Each subagent shall exclusively use its assigned
MATLAB MCP server.

Do not share MATLAB workspace state between workers.
