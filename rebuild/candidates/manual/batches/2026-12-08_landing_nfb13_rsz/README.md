# Landing nfb13_rsz (2026-12-08): D-NFB12-1, the CEngineSceneGrid vector resize

Agent NFB13 (brief `pending/2026-12-06_alloc_factories/BRIEF_NFB13.md`), coordinator account A. Agent README: AGENT_README.md.

## Rows (2 respelt / ported, 0 held)
- **0x00B97A80:** the self becomes the STLport explicit instance
  `?resize@?$vector@PAVCEngineSceneGridCell@@V?$allocator@PAVCEngineSceneGridCell@@@std@@@std@@QAEXIABQAVCEngineSceneGridCell@@@Z` (as 0x004428F0).
  - It calls 0x00B97250 by that row's `_M_fill_insert` self.
- **0x00B93EB0:** ported onto the STLport vector and engine/CBaseClassNonCopyable.h, with the 0x00B93E40 dtor declared.
  - The TU's `??_GCEngineSceneGrid` copy now calls `??1CEngineSceneGrid` as retail does; HEAD's copy called the base dtor.
- Both rows are RELOCATION_MATCH non-strict and strict. No header or catalog change.

## Landing
- Lander: 2 landed, 0 held. Multi-target lines: 21 -> 21.
- Tracker: exactly the 2 expected moves (0x00B97250 / 0x00B97A80, split_unknown -> agree_std).
- reloc_bindings: 2 deletes (the made-up `CRetailVector_00b97a80::InsertN` and `CGridCellArray::resize` lines) and 1 add (the new self, witness 0x00B93EB0).
- pk: no NEQ. Witness: 0 of 2 rows miss a pair, control 3 of 3. No derived slot lines.
