# Run rsz (NFB13): D-NFB12-1, vector<CEngineSceneGridCell*>::resize

Scope item 5 (D-NFB12-1: 0x00B97A80 bound 0x00B97250 by a stand-in). No header changes, no catalog changes.

## Rows (2, both ACCEPT; RELOCATION_MATCH non-strict and strict at new and after; tests PASS)
| row | change |
|---|---|
| 0x00B97A80 | Self `?Resize_CRetailVector_00b97a80@CRetailVector_00b97a80@@QAEXKABJ@Z` (made-up) -> `?resize@?$vector@PAVCEngineSceneGridCell@@V?$allocator@PAVCEngineSceneGridCell@@@std@@@std@@QAEXIABQAVCEngineSceneGridCell@@@Z`. That is the STLport by-reference form of Ego_r's vector<CEngineSceneGridCell*>::resize (EXTRA_RULES 2026-11-20), as landed 0x004428F0 resize<long>. The row is now the explicit instantiation of stlport/fable_containers.h's resize. It calls 0x00B97250 by its self (_M_fill_insert), and memmove as before. HEAD strict was LEAF_MISMATCH. The test is unchanged (its own model) |
| 0x00B93EB0 CEngineSceneGrid ctor | Binder port. GridCells is now STLport vector<CEngineSceneGridCell*>; PDB CArray<>, 12 STLport bytes here. Resize is declaration-only (FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY). CBaseClassNonCopyable now comes from engine/CBaseClassNonCopyable.h. The out-of-line `~CEngineSceneGrid()` 0x00B93E40 is declared. The Leaf line is completed, so self_symbols leaf_given changes. HEAD strict was HEADER_POLICY |

## Tables
- TABLE_CHANGES.tsv:
  - delete the made-up InsertN line (0x00B97250);
  - delete the made-up CGridCellArray resize line (0x00B97A80);
  - add the new self -> 0x00B97A80, witness 0x00B93EB0.
- Census: CRetailVector_00b97a80 is named only by this row. CGridCellArray is also a local model in 0x00B91CA0, which binds nothing through it.
- relabel.tsv: 0x00B97A80 std::vector<CEngineSceneGridCell*> resize. SELF_SYMBOLS.tsv: both rows.

## Gates (evidence/)
- relsym: 0 problems.
- pk: no NEQ. A first draft without the declared dtor had a NEQ: the implicit ~CEngineSceneGrid copy against retail 0x00B93E40.
- ??_GCEngineSceneGrid: the TU's pick-any copy now calls ??1CEngineSceneGrid (bound 0x00B93E40), as retail slot 0 0x00B97A60 does.
  HEAD's copy called ??1CBaseClassNonCopyable. symeq new v HEAD differs for that reason (SYMEQ.txt), and vtgate2 is OK on slot 0 against retail.
- ppcheck: same x2. vtgate2 / vtmi: OK. purity: genuine x2.
- Tracker: 0x00B97250 / 0x00B97A80 split_unknown -> agree_std.
- Witness stage: 3/3 reproduced, no other-spelling pairs.
- land_check pre stops only at the claim. lcrest PASS. After-table grade 2/2.
- Main's T3_PORT_QUEUE names none of the three addresses.
