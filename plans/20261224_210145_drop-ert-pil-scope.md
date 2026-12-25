# Drop ERT, Embedded Coder and Simulink PIL/SIL from scope

Embedded Coder (ERT) is not supported and is out of scope. Both paths build on
Simulink Coder GRT system target files (`devkit_MPC5744P_tlc.tlc`,
`devkit_MPC5744P_coder.tlc`). Simulink PIL and Simulink SIL simulation modes
need Embedded Coder, so they go too.

## Decisions (user, 2026-12-24)

- Remove PIL entirely: connectivity classes, registration, rtiostream and
  PIL protocol C, PIL STF options, PIL tests, the SSS-002 requirements and the
  PIL verification-plan sections.
- Remove Simulink SIL mode (Embedded Coder SIL). Keep the project's GRT host
  SIL (`tSil`, `tools/sil_pair`, `tools/sil_verify`): it needs no Embedded
  Coder. Reword its requirements so they no longer mention Simulink SIL or PIL.
- Rewrite every document that calls the project an Embedded Coder target,
  including README, docs pages, conference material and past plan files.
  Generated HTML (`docs/reqs`, `docs/plans`) is regenerated, not hand edited.
  Generated build folders (`*_rtw/`) and `third_party/` are not touched.

## TODO

- [x] Save this plan to `plans/`
- [x] Requirements: delete SSS-002, drop PIL from SIL-001/SIL-003/SIL-003-1, DP-003 GRT wording, DP-016 products, SRS-001 title, TP-001 PIL sections
- [x] Remove Path B PIL: `+pil/`, `pilConfig.m`, `sl_customization.m`, `PilConfigTest.m`
- [x] Remove Path A PIL: `dk_tlc_register_pil.m` and its callers
- [x] Remove shared PIL C (`shared/pil/`, PIL tests, Makefile targets) in both copies
- [ ] Remove PIL options from both STFs
- [ ] Remove Simulink SIL mode: `SilCrossModeTest.m`, SIL/PIL modes in `run_block_harness.m`
- [ ] Strip ERT/Embedded Coder wording from MATLAB, TLC, C and JSON sources
- [ ] Drop ERT-only settings from the Path A select callback and `dk_file_process.tlc`
- [ ] Rewrite README, docs pages and conference material
- [ ] Rewrite past plan files
- [ ] Regenerate `docs/reqs` and `docs/plans`
- [ ] Verify: init, example build, MATLAB tests, shared `make check`
