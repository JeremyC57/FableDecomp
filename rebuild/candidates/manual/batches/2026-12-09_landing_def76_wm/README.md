# Landing def76_wm (2026-12-09, account A, agent DEF76)

Two rows, selves unchanged, bytes unchanged (0x00B77E20, 0x00B63010): two made-up spellings at 0x01436E8C become
`?GPEngineWorldMap@NEngineInternal@@3PAVCEngineWorldMap@@A` (three PDB name sets; already bound, witness 0x00B484B0).
- Table: 2 deletes, 0 adds. Tracker: 01436e8c split_fixable -> agree_pdb. Queue lines 9903 and 12521 close; line 4569 named a made-up
  spelling as correct and is superseded.
- Row-local views kept, reached by reinterpret_cast at the one use (debt: port onto engine/CEngineWorldMap.h not attempted).
- The six "header-default g_pEngineWorldMap" rows are not binders (compile census): four already emit the PDB spelling, two reference no
  data symbol there; the header's `#else` branch is unreferenced.
