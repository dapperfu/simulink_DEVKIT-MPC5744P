# Vendored xcp-c

Copy of `third_party/xcp-c` (core, symbols, POSIX and SocketCAN transports) so `shared/`
ships self-contained (the package and Path B vendor `shared/` only).
Do not edit here. Change `third_party/xcp-c`, then copy the six files again.
`make -C devkit_MPC5744P_tlc/shared check` fails when the copies differ.
