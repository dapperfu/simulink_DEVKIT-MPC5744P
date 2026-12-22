---
description: "Simulink signal lines SHALL be routed with minimal crossings and SHALL NOT pass through blocks."
paths:
  - "**/*.slx"
  - "**/*.mdl"
---

# Simulink Line Routing

## Requirement

In every Simulink block diagram (`.slx`, `.mdl`, including subsystems, libraries, and models built or edited by script) that is created or modified:

- Signal lines SHALL be routed to give the minimum number of line crossings.
- Lines SHALL NOT pass through blocks.

## How

When adding lines through the MATLAB MCP server (`matlab/matlab-mcp.md`), use `add_line(..., 'autorouting', 'smart')`, and reorder blocks or ports when routing alone cannot remove a crossing.

## Rationale

Crossed lines hide which signal goes where and invite misreading in review.
