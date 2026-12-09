# Landing nfb24_initq (2026-12-09): 0x00C59BC0 is CSalBaseVoice::InitQueue (SalSw wave)

Agent NFB24 (brief `pending/2026-12-06_alloc_factories/BRIEF_NFB24.md`, SalSw wave `pending/2026-12-08_nfb2_salsw_wave/`), coordinator account A. Agent README: AGENT_README.md. createp and initq landed in one template run (claim NFB24b).

- 0x00C59BC0 -> `?InitQueue@CSalBaseVoice@@IAEXPAVCCodaSource@@@Z` (replaces the style name BeginSound@CAudioSource). Basis one-source:gamecoda-sdk:
  same 89 bytes / 36 instructions as the SDK COMDAT.
- Binder ports, selves unchanged: 0x00C5B250 (PlayQueue calls InitQueue from the header; clears D-NFB23-1) and 0x00C72FE0 (its `// Leaf:` line
  now carries the full self, clearing HEAD's strict LEAF_MISMATCH).
- Table: 1 delete, 1 add. No header or test change. Tracker: 0 moves, as expected.
- Gates: pre PASS; lander 3 landed, 0 held; multi-target 21 -> 21; pk --leaf OK (0 NEQ); re-witness 3 of 3, control 3 of 3; post PASS.
