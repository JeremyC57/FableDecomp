# NE3_POOL_1: the memory pool, the map height setters, GFToScreen and the minimap drawing take their PDB names and shared classes

25 rows, 14 tracker moves: 6 split_unknown -> agree_pdb, 6 split_fixable -> agree_pdb, 1 agree_unverified -> agree_pdb, 1 split_unknown -> split_fixable (0 descriptive lines, 0 placement lines).

**Problem.** The rows modelled their class locally (`CHandleBasedMemoryPool_Methods`, `GFScreen`, `T`) or carried a propagated label (`operator_And`), and callers bound other spellings of the same addresses.

**Names.** From the reviewed research list NR3 (link_first/agents/NR/NR3).
- CHandleBasedMemoryPool (12 rows, 0x00A01DA0..0x00A030D0): both PDBs name every method; the private ones take their real access (AAE) and the nested CHeader.
- CMap::SetGroundSizeZAt 0x008201D0 (protected) and CHeightMap::SetSizeZAt 0x00825440 (private), with the callers 0x0063A910 and 0x008F60C0.
- C2DBoxF copy constructor 0x0041A7C0 and its only caller NPlayerGui::GFToScreen(const C2DBoxF&) 0x00643BEF.
- CMiniMapDisplay::DrawMap 0x0082BE60 (protected, const info) and DrawPreparePrimitivesForEngine 0x0082C060, a tail call of it.
- 0x00A02570 Initialise takes the unsigned first parameter of both PDBs. It stays split: 0x00B3B240 still binds its own local CMemoryPool class.
- Pick-any homes: 0x0041A7C0, 0x00643BEF, 0x00825440 and 0x00C46E90 (C2DVector::GetLength, name unchanged) are inline functions that landed rows emit as pick-any copies, so
  each home now emits its inline body through a small helper (GOTCHAS nf86 / nf88) instead of a strong definition. comdat_cmp against every landed
  definer: IDENTICAL, except five copies that nothing calls in 0x00644677, 0x00646F67 (2), 0x0064E978 and 0x0064FDB4 (the copies of HEAD, in units this kit does not touch). The first
  version of this kit defined them strongly and was taken back before landing.
- 0x0064822A, 0x0064CCB3 and 0x00650C1D (names unchanged) call their own copy of the box copy constructor, which had a frame pointer (34 bytes, home 31): a pragma
  pair around the include of C2DBoxF.h makes it identical to the home. The pragma pair is scaffolding, not retail; each row's own function is unchanged.
- 0x008203A0 CMap::ApplyScriptedMapBrushUpdate holds an inline copy of CHeightMap::SetSizeZAt: only that copy's access changes (private, with CMap as friend).
- The catalog name of 0x008201D0 (Forward_SetSizeZAt_via0x1a7c) becomes CMap::SetGroundSizeZAt: CATALOG_EDITS, MANIFEST_RELABEL, ORACLE_EDITS and LABELS, one line each.
- RESIDUAL_OK.tsv has one hand line, for the C symbol _Forward at 0x0082C060. logs/residual_Forward.log: no reloc_bindings.tsv line binds _Forward anywhere; the text hits are STLport's _ForwardIter names, comments, and other rows that each define their own C function of that name.

**Edit.** Six shared headers get guarded declarations only, no layout change: CHandleBasedMemoryPool.h, CMap.h, CHeightMap.h, CWorldMap.h, C2DBoxF.h, CMiniMapDisplay.h. Moved
asserts are pinned to their old line numbers.

**Tests.** Unchanged: they link nothing of the row.

| address | verdict | name | evidence |
|---|---|---|---|
| 0x0041A7C0 | proven | `??0C2DBoxF@@QAE@ABV0@@Z` | its only caller 0x00643bef passes the result as the C2DBoxF argument of landed CEnginePrimitive2DSprite constructor 0x0041beb0 |
| 0x0063A910 | caller | `?SetGroundSizeZAtBlock@CWorldMap@@QAEXABVC2DCoordI@@M@Z` | caller, see Names |
| 0x00643BEF | proven | `?GFToScreen@NPlayerGui@@YI?AVC2DBoxF@@ABV2@@Z` | returns a copy of a C2DBoxF, passed on to the C2DBoxF argument of 0x0041beb0; sits between landed GFToScreen(C2DVector) 0x00643be2 and GFToScreenScaled 0x00643bfc; symbol map; name in the PDB sets |
| 0x0064822A | caller | `?Draw@CDrawCombatMultiplier@NPlayerGui@@QAEXABVCEnginePrimitivePrepareInfo@@@Z` | caller, see Names |
| 0x0064CCB3 | caller | `?Draw@CDrawStamina@NPlayerGui@@QAEXABVCEnginePrimitivePrepareInfo@@@Z` | caller, see Names |
| 0x00650C1D | caller | `?DrawAt@CQuestInfoElementCounterList@CDrawQuestInfo@NPlayerGui@@UAEMABVC2DVector@@ABVCEnginePrimitivePrepareInfo@@@Z` | caller, see Names |
| 0x008201D0 | proven | `?SetGroundSizeZAt@CMap@@IAEXABVC2DCoordI@@M@Z` | landed SetGroundSizeZAtBlock calls it with a C2DCoordI and a float |
| 0x008203A0 | caller | `?ApplyScriptedMapBrushUpdate@CMap@@QAEXMPAVCScriptedMapBrush@@@Z` | caller, see Names |
| 0x00825440 | proven | `?SetSizeZAt@CHeightMap@@AAEXABVC2DCoordI@@M@Z` | caller, see Names |
| 0x0082BE60 | proven | `?DrawMap@CMiniMapDisplay@@IAEXABVCEnginePrimitivePrepareInfo@@ABVC2DBoxF@@E_N@Z` | caller, see Names |
| 0x0082C060 | proven | `?DrawPreparePrimitivesForEngine@CMiniMapDisplay@@QAEXABVCEnginePrimitivePrepareInfo@@ABVC2DBoxF@@E_N@Z` | caller, see Names |
| 0x008F60C0 | proven | `?AlterHeightBy@CHeightMap@@AAEXJJM@Z` | caller, see Names |
| 0x00A01DA0 | proven | `?InsertFreeArea@CHandleBasedMemoryPool@@AAEXPAVCHeader@1@@Z` | caller, see Names |
| 0x00A01E40 | proven | `?CombineAreas@CHandleBasedMemoryPool@@AAEXPAVCHeader@1@0@Z` | caller, see Names |
| 0x00A01ED0 | proven | `?FindFreeArea@CHandleBasedMemoryPool@@AAEPAVCHeader@1@J@Z` | caller, see Names |
| 0x00A02370 | caller | `?EndShutdown@CHandleBasedMemoryPool@@QAEXXZ` | caller, see Names |
| 0x00A02410 | proven | `?ResizeArea@CHandleBasedMemoryPool@@AAEXPAVCHeader@1@J@Z` | called by landed CHandleBasedMemoryPool::MoveArea and InternalAllocate with a header and a size |
| 0x00A02470 | proven | `?CombineAdjacentAreas@CHandleBasedMemoryPool@@AAEXAAPAVCHeader@1@@Z` | caller, see Names |
| 0x00A02570 | proven | `?Initialise@CHandleBasedMemoryPool@@QAEXK_NK@Z` | caller, see Names |
| 0x00A02610 | caller | `?InitialiseFromPreallocatedBuffer@CHandleBasedMemoryPool@@QAEXPAXK_N@Z` | caller, see Names |
| 0x00A02730 | caller | `?Defragment@CHandleBasedMemoryPool@@QAEXXZ` | caller, see Names |
| 0x00A028F0 | proven | `?MoveArea@CHandleBasedMemoryPool@@AAEXPAVCHeader@1@0@Z` | caller, see Names |
| 0x00A02B30 | caller | `?Free@CHandleBasedMemoryPool@@QAEXJ@Z` | caller, see Names |
| 0x00A030D0 | caller | `?InternalAllocate@CHandleBasedMemoryPool@@AAE_NPAJK@Z` | caller, see Names |
| 0x00C46E90 | caller | `?GetLength@C2DVector@@QBEMXZ` | caller, see Names |

**Copies.** Every draft object was checked for pick-any copies that differ from their retail home, with the corrected check (pk.sh from 2026-12-22 02:40 UTC on, which names the row's own function): 25 rows, none new.

## Landing
- Queue subject: `land: The memory pool, the map height setters, GFToScreen and the minimap drawing take their PDB names, 14 tracker moves (kit NE3_POOL_1)`
- Body: `Twelve CHandleBasedMemoryPool rows move to the shared class with its private methods and nested header record; the map size setters, the box copy constructor, GFToScreen and the two minimap drawing rows take their PDB names.`
