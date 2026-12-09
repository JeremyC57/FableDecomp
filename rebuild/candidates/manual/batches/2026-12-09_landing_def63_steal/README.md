# Landing def63_steal (2026-12-09): the CExpression_StealScript family moves onto its header (beh71 nb1)

Agent DEF63 (brief `pending/2026-12-06_alloc_factories/BRIEF_DEF63.md`, queue `PRIORITY beh71`), coordinator account A. Agent README: AGENT_README.md.

- 7 rows:
  - The out-of-line ctor copy 0x00EEBDC0 and 0x00EEC3C0 become thin rows of the Alloc 0x00EEC390 TU (one retail unit = one TU).
  - Init 0x00EEBDE0, RegisterMain 0x00EEC2D0 and CSpawnedFunc 0x00EEC360 / 0x00EEC370 move onto engine/CExpression_StealScript.h.
  - Alloc uses FABLE_RETAIL_CLEVELSCRIPTNOMASTERBASE_CTOR_INLINE.
- Header: engine/CExpression_StealScript.h gets the add-only opt-in FABLE_RETAIL_CEXPRESSION_STEALSCRIPT_NOMASTERBASE: the class on
  CLevelScriptNoMasterBase, which is the first base in both PDBs. Its size assert is pinned with FABLE_STATIC_ASSERT_AT(32).
  ppid (coordinator): differ_raw 0.
- SELF_SYMBOLS: 6 inserts. No table lines, no tracker moves.
- Gates: pre PASS; lander 7 landed, 0 held; multi-target 21 -> 21; tracker 0 moves (as expected); pk --leaf OK (2 NEQ debt lines, each
  also NEQ at HEAD); re-witness 2 of 2; post PASS.
- Left out: Main 0x00EEBDF0 (F63-1). Its landed test holds an 80-character "000...0" literal, which trips land_check pre's HEX_RUN screen
  through orig/ and head/payload.json. The port is ready (agent held/steal_main/); it lands once the screen or the test changes.
