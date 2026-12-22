---
description: "Simulink diagrams SHALL be laid out left to right, without overlapping blocks, with few line crossings, and with Constant and Gain values readable."
paths:
  - "**/*.slx"
  - "**/*.mdl"
---

# Simulink Modeling Layout

## Requirement

Every Simulink block diagram (`.slx`, `.mdl`, including subsystems, libraries, and models built or edited by script) that is created or modified SHALL meet the rules below before it is saved.

### Block placement

- Blocks SHALL NOT overlap one another, including their names and port labels.
- Blocks SHALL be laid out logically, with signal flow left to right: Inport and source blocks on the left, Outport, Terminator, and sink blocks (Scope, To Workspace, Display) on the right.

### Lines

- Signal lines SHALL be routed to give the minimum number of line crossings.
- Lines SHALL NOT pass through blocks.

### Constant and Gain blocks

- Constant and Gain blocks SHALL be resized so that their full value is visible in the block icon (for example `KP_SPEED` or `0.25`), not `Constant` or `-K-`.

## How

When building or editing a model through the MATLAB MCP server (`matlab/matlab-mcp.md`), set block `Position` explicitly and route lines with `'autorouting','smart'`. `Simulink.BlockDiagram.arrangeSystem` may be used as a starting layout, then checked against the rules above. Size Constant and Gain blocks from the length of their value string.

## Rationale

A readable diagram is reviewable: signal flow, values, and connections are visible without opening dialogs or untangling lines.
