# Landing def75_occm (2026-12-09, account A, agent DEF75)

Five rows, selves unchanged, bytes unchanged (0x00BABF70, 0x00B9A4A0, 0x00B91140, 0x00B92450, 0x00B936E0): two made-up spellings of
`g_pPrimitiveOcclusionManager` (0x01436E58) become `?GPPrimitiveOcclusionManager@NEngineInternal@@3PAVCEnginePrimitiveOcclusionManager@@A`
(both PDBs and the Ego_d set; already bound by 0x00B92300). In 0x00B92450 / 0x00B936E0 the row-local view struct is now reached by a
static_cast at the use, the global declared with the PDB type.
- Table: 2 deletes, 0 adds. Compile census of 31 sources: exactly these five objects referenced the old spellings.
- Tracker: 01436e58 split_fixable -> agree_pdb. Queue line 7126 closes; line 2375 named the made-up spelling as correct and is superseded.
- Inherited from HEAD: relsym 1 problem, three NEQ copies. 0x00BABF70 / 0x00B9A4A0 still bind the old GPSubPrimitiveRenderer spelling (T3 nf300).
