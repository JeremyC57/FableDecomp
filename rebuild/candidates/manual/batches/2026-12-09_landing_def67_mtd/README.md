# Landing def67_mtd (2026-12-09): CreateMicroThread and the MicroThreadDetails deleting destructor take their PDB selves

Agent DEF67 (brief `pending/2026-12-06_alloc_factories/BRIEF_DEF67.md`), coordinator account A. Agent README: AGENT_README.md.

- 0x009D8710: `...@P6AXPAX@Z0@Z` -> `?CreateMicroThread@MicroThread@@YIPAVMicroThreadInfo@1@Q6AXPAX@ZQAX@Z` (Ego_r + FableWin; const parameters),
  with inline MarkAsDead / ~MicroThreadInfo in its local model and const insert arguments.
- 0x009D88B0: the made-up free stand-in -> `??_GMicroThreadDetails@MicroThread@@UAEPAXI@Z` (Ego_r + FableWin; vftable 0x0129B938 slot 2),
  a thin row on the 0x009D8710 unit.
- Table: 1 delete (the PAE `_M_range_insert` instantiation at 0x009B3630) + 2 adds (the landed PBE self of 0x009B3630;
  `??1MicroThreadDetails@MicroThread@@UAE@XZ` at 0x009D88D0). No header, T3 or descriptive change.
- Ruling RN67-2: landed with vtgate2 / vtmi BAD on both objects, because HEAD's 0x009D8710 object has the same BAD lines (stand-in selves at
  the slot targets 0x009D8630 and 0x009D85F0) and the run makes nothing worse. The two respells are staged (`pending/2026-12-09_def67_held/
  staged/mtdb`) for the next agent. The derived slot lines (DERIVED_NOT_APPLIED.tsv, incl. the `??_E` alias) wait for that run.
- Gates: pre PASS; lander 2 landed, 0 held; multi-target 21 -> 21; tracker exactly the 3 expected moves (009b3630 split_unknown -> agree_std;
  009d8710 split_unknown -> split_fixable; 009d88b0 agree_unverified -> agree_pdb); pk --leaf OK (0 NEQ); re-witness 2 of 2, control 6 of 6;
  post PASS.
