# Kit P2_NEI_1: four NEngineInternal engine-component pointers take their PDB data names in their last 12 readers, 12 rows, 4 tracker moves

Producer P2 (PLAN6, lane C units), queue unit class:NEngineInternal (order 18, route L, plan5 assign c/B7_fixable_vft_data). Built at
70ed69e64a with `respell_batch.py prep` / `build` (12 rows proven, 12 renames, 4 table lines, 0 left).

Each row's `extern T* g_p...;` declaration becomes `namespace NEngineInternal { extern T* GP...; }` with the same type, and its uses
are qualified. A comment line on each row records the respell. Every row is object-equal under the rename map. The definer CEngine::Initialise
0x00B26360 and most readers already carry these spellings. The names are Ego_d.pdb PUB32 data symbols (one PDB name set: used as proven,
owner 2026-11-30, tracker ONE_PDB note). The behaviour tests of 0x00B53F60 and 0x00BAA870 link the row object and define the global, so their definitions take the new names too;
the other tests are standalone mirrors and stay as they are.

- 0x01436E24 `?GPEnvironmentDef@NEngineInternal@@3PBVCEnvironmentDef@@B`: 0x00B53F60 CEngineWeatherRenderer::FrameStart.
- 0x01436E90 `?GPEngineStateBlocks@NEngineInternal@@3PAVCEngineStateBlocks@@A`: 0x00B8DF50 CEngineOcclusionManager::FrameEnd.
- 0x01436E88 `?GPLocalDetailGenerator@NEngineInternal@@3PAVCEngineLocalDetailGenerator@@A`: 0x00BAA870, 0x00BDEB50.
- 0x01436E74 `?GPSubPrimitiveRenderer@NEngineInternal@@3PAVCEngineSubPrimitiveRenderer@@A`: 0x00B9A4A0, 0x00BABF70, 0x00BB6AB0,
  0x00BBA340, 0x00BBBF70, 0x00BBDDD0, 0x00BCC700, 0x00BE0CD0.

**Shared rows.** 0x00BABF70 (B,C), 0x00BBBF70 and 0x00BE0CD0 (A,C) are in SHARED_ROWS.tsv. No pending kit, pending decision or RESERVED
line touches them. The edit is the one declaration line and its uses.

**Left (unit 18).** These targets bind other local types and need class ports, not a respell: 0x01436E18 (CRenderManagerCore views),
0x01436E20 (SRenderSettings views), 0x01436E48 (three host views), 0x01436E84 (CEnginePrimitiveManagerTable in 0x00BAD2E0),
0x01436E98 (CEngineGlobal_01436e98 in 0x00BCB800), 0x01436EA8 (seven views) and 0x01436EAC (0x00BECBA0 reads it as CResourceBank with
an unresolved callee, 0x00B2C460).

**Addresses taken.** 01436e24, 01436e90, 01436e88, 01436e74 (lane C / P2).

**Moves (4).** 01436e24, 01436e74, 01436e88, 01436e90 split_fixable -> agree_pdb.

## Landing
- Queue subject: `land: P2_NEI_1, four NEngineInternal engine-component pointers take their PDB data names in their last 12 readers, 12 rows, 4 tracker moves (PLAN6 kit P2_NEI_1)`
- Body: `GPEnvironmentDef, GPEngineStateBlocks, GPLocalDetailGenerator and GPSubPrimitiveRenderer (Ego_d.pdb data symbols, one PDB name set) replace the descriptive g_p spellings in the last readers that still used them. Same types; each row is object-equal under the rename map. Built at 70ed69e64a: 4 moves to agree_pdb.`
