# CX1_PDBSELF_5: eight PDB-named members (CLocalDetailCacheMap / CQuadTreeElement ClearCache, Clear and CloseStaticMap, CEngineLandscapeMap::CloseStaticMap, CPSCManager::RegisterPSC, CDraggable / CScrollBar::Initialise) define their PDB names instead of stand-ins other rows also define

CX1 link-first hand kit (group 1, collisions: PDB-proven selves with their binders). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/CX1_PDBSELF_5.tsv`, `logs/edits.patch`). Built at d8f3355b8f. Gated at d8f3355b8f: `KIT_CX1_PDBSELF_5_GATES_PASS` (`logs/land_check.log`).

**Rows (8).** 0x00BDDB90 `?ClearCache@CQuadTreeElement@CLocalDetailCacheMap@@QAEXPAVCEngineStaticMapFileBlockManager@@@Z` (was `?ClearCache@CQuadTreeElement@@QAEXPAVCEngineStaticMapFileBlockManager@@@Z`), 0x00BDDC00 `?Clear@CQuadTreeElement@CLocalDetailCacheMap@@QAEXPAVCEngineStaticMapFileBlockManager@@@Z` (was `?ClearCache@CQuadTreeElement@@QAEXPAVCEngineStaticMapFileBlockManager@@@Z`), 0x00BDC4F0 `?CloseStaticMap@CEngineLandscapeMap@@QAEXXZ` (was `?M@S@@QAEXXZ`), 0x00AF2910 `?RegisterPSC@CPSCManager@NParticleEngine@@IAEXABVCCharString@@ABVCRegisteredPSCInfo@2@@Z` (was `?Add@CVectorMap_NamedEntry@@QAEXABVCCharString@@ABUSNamedEntry@@@Z`), 0x0055A3D0 `?Initialise@CDraggable@NUISystem@@UAEXXZ` (was `_ForwardTarget_0055ac90`), 0x00BDDD50 `?CloseStaticMap@CLocalDetailCacheMap@@QAEXXZ` (was `?CloseStaticMap@@YIXPAVCLocalDetailCacheMap@@@Z`), 0x00BDF0D0 `?ClearCache@CLocalDetailCacheMap@@QAEXXZ` (was `?erase@CRetailVector_SBlockEntry16@@QAEPAUSBlockEntry16@@PAU2@0@Z`), 0x005595F0 `?Initialise@CScrollBar@NUISystem@@UAEXXZ` (was `_CScrollBar_Initialise`).

**Headers.** Two guarded add-only opt-ins: engine/CEngineLandscapeMap.h FABLE_RETAIL_CENGINELANDSCAPEMAP_CLOSESTATICMAP (declares Clear / CloseStaticMap) and engine/CLocalDetailCacheMap.h FABLE_RETAIL_CLOCALDETAILCACHEMAP_CLEARCACHE (declares the map's CloseStaticMap / ClearCache, the element's RemoveObjectCollections / ClearCache / Clear, and types AreaUpdateList as the retail vector<C2DBoxI>; needs FABLE_RETAIL_CLOCALDETAILCACHEMAP_SUBOBJECTS). Default layout and every other includer unchanged.

**Binders.** Each self's binders are in the kit: 0x00BDF0D0 (element ClearCache, plus HAND callee vector<C2DBoxI>::erase 0x00515BC0), 0x00BDDD50 (element Clear), 0x00B3EF40 (landscape CloseStaticMap), 0x00AF8170 (RegisterPSC), 0x005595F0 (CDraggable::Initialise, itself respelt to CScrollBar::Initialise). 0x0055A3D0 calls NUISystem::CClickable::Initialise 0x0055AC90 by its landed name (HAND line, was `_ForwardTarget_0055ac90`).
**00aa7580.** CChunkedFileSaver's destructor, once in this kit, moved to CX1_CHUNKSAVE_1 (it needs the vftable handling of its own kit).
**Names.** All PDB names (Ego_r.pdb and FableWin.pdb; no descriptive_names line).

**Oracle names (4).** ORACLE_EDITS.tsv sets the auto-re-candidates name of 0x00BDDC00 (`CLocalDetailCacheMap::CQuadTreeElement::ClearCache` -> `CLocalDetailCacheMap::CQuadTreeElement::Clear`), 0x00BDC4F0 (`CMemoryDataOutputStream::Clear` -> `CEngineLandscapeMap::CloseStaticMap`), 0x00AF2910 (`CVectorMap_NamedEntry::Add` -> `NParticleEngine::CPSCManager::RegisterPSC`), 0x00BDF0D0 (`CBlockCacheOwner_00bdf0d0::Reset` -> `CLocalDetailCacheMap::ClearCache`).

**Link items cleared (5).** list items 0x00BDDB90, 0x00BDDC00 (both were ?ClearCache@CQuadTreeElement@@...), 0x00BDC4F0 (?M@S@@QAEXXZ), 0x00AF2910 (?Add@CVectorMap_NamedEntry@@...) and 0x0055A3D0 (_Forward): each target row now defines its PDB spelling and every binder calls that spelling, so the shared stand-in collision is gone.

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (9).** 005595f0 agree_unverified -> agree_pdb; 0055a3d0 standin -> agree_pdb; 0055ac90 split_fixable -> agree_pdb; 00af2910 split_unknown -> agree_pdb; 00bdc4f0 split_unknown -> agree_pdb; 00bddb90 split_unknown -> agree_pdb; 00bddc00 split_unknown -> agree_pdb; 00bddd50 split_fixable -> agree_pdb; 00bdf0d0 standin -> agree_pdb.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: eight PDB-named members (CLocalDetailCacheMap / CQuadTreeElement ClearCache, Clear and CloseStaticMap, CEngineLandscapeMap::CloseStaticMap, CPSCManager::RegisterPSC, CDraggable / CScrollBar::Initialise) define their PDB names instead of stand-ins other rows also define, 10 rows, 9 tracker moves (CX1 kit CX1_PDBSELF_5)`
- Body: `Eight members with PDB names in Ego_r.pdb and FableWin.pdb (the local detail cache's quad-tree ClearCache / Clear, the map's CloseStaticMap / ClearCache, CEngineLandscapeMap::CloseStaticMap, CPSCManager::RegisterPSC, CDraggable::Initialise, CScrollBar::Initialise) now define their PDB names instead of stand-ins other rows also define, and their callers bind them by those names. Built at d8f3355b8f: 9 moves expected (agree_unverified -> agree_pdb, split_fixable -> agree_pdb, split_unknown -> agree_pdb, standin -> agree_pdb).`
