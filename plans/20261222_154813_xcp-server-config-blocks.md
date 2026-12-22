# XCP server configuration blocks (DK-0027 CAN, DK-0028 UART)

## Goal

Each block library (Path A S-Function/TLC and Path B MATLAB System) gets XCP
configuration blocks. A block in a model enables the XCP server for that
transport and sets its parameters.

## Decisions (from user Q&A, 2026-12-22)

1. XCP-003 is amended first: the XCP block is the single enable/config point;
   still no per-signal blocks, prefixes, storage classes or hand-edited A2L.
2. Both libraries get the blocks, from one definition in
   `shared/blocks/devkit_blocks.json` (DP-004-1).
3. Transports: CAN (FlexCAN) and UART (LINFlexD / XCP on SxI). No Ethernet.
4. Two blocks: DK-0027 "XCP Server on CAN", DK-0028 "XCP Server on UART".
5. At most one XCP block per transport per model; a second one fails the update/build.
   A CAN and a UART block may coexist: `third_party/xcp-c` is reworked so each server
   is its own `xcp_server_t` instance (decided 2026-12-22 after the single-global-state finding).
6. Mask parameters: transport settings, DAQ/ODT limits and command buffer size
   (XCP-007-1 budget), event channels per model rate, station ID / A2L name
   override (XCP-010-1). No seed&key in this plan.
7. A peripheral clash with another block (e.g. same FlexCAN instance as CAN Transmit)
   or a budget overflow fails the build and names both blocks.
8. Server runs in the base-rate step: commands polled there, DAQ events fired per rate.
   WCET goes into the DP-014 timing evidence.
9. No ports. Pure configuration block; the icon shows transport and key settings.
10. Host simulation/SIL runs the real server: `third_party/xcp-c` POSIX (UART as
    pty/TCP) and SocketCAN back ends, so an XCP tool can connect.

Parameters:
- CAN: FlexCAN instance, bitrate, CRO ID, DTO ID, extended IDs, max DLC.
- UART: LINFlexD instance, baud rate.
- Both: max DAQ lists, max ODT entries, CTO/DTO size, station ID, event names.

## TODO

- [x] Save this plan to `plans/` and commit it
- [x] Amend XCP-003 and add HW/XCP requirements for DK-0027/DK-0028 in `reqs/` (own commit)
- [x] Rework `third_party/xcp-c` to per-server instances (core, CAN glue, SocketCAN, POSIX) with a two-server host test
- [x] Add DK-0027/DK-0028 to `devkit_blocks.json` with coverage rows C-0042/C-0043
- [x] Shared C: `shared/xcp/c/dk_xcp` server per transport, budget checks, base-rate service/event API on vendored xcp-c
- [x] Host back ends: SocketCAN and POSIX TCP links (`DK_XCP_HOST_LINK`), `DK_XCP_HOST_LINK=off` to run without a link
- [x] Path A: S-Functions, TLCs, library entries, help pages (MATLAB ST-01 re-run pending: MCP stopped responding)
- [ ] Path B: System objects, library entries, help pages
- [ ] Model-level checks: one block per transport, peripheral clash, budget overflow
- [ ] Tests: host config/trace tests, ST-01 inlined call, duplicate/clash negative tests
- [ ] Add XCP block to the HelloWorld examples and update docs/README
