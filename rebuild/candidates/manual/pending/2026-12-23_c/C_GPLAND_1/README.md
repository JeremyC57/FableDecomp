# C_GPLAND_1: the landscape memory functions and their callers take their PDB names

Account C link-first kit. No function changes: every row's own bytes are Fable.exe's before and after.

## 1. What changes

22 rows. 9 functions take another name; the others keep theirs and only call by better names. Shared headers: 4 edited, 0 new; see below.

**Own names.** The names are shortened (no `class`, no allocator); the exact spellings are in KIT.tsv.

| Row | At HEAD | Kit | Source |
|---|---|---|---|
| 0x00BD9AB0 | `void C00bd9ab0::M(int, int)` | `void CEngineLandscapeMemoryManager::SetVirtualBlockMovableResource(void *, CMovableResource *)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00BD9AE0 | `void C00bd9ae0::M(int, int)` | `void CEngineLandscapeMemoryManager::SetAlignedVirtualBlockMovableResource(void *, CMovableResource *)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00BD9B50 | `void C00bd9b50::M(void)` | `void CEngineLandscapeMemoryManager::Defragment(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00BDD8E0 | `void CVertexBufferChainOwner_00bdd8e0::DestroyProceduralTextureVertexBuffers(void)` | `void CLocalDetailCacheMap::CObjectTypeCollection::OnPostRelocation(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00BDDCB0 | `void CQuadTreeElement::OnPostRelocation(void)` | `void CLocalDetailCacheMap::CQuadTreeElement::OnPostRelocation(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00BDDEE0 | `void CObjectCacheGroupCollection::RelocateData(long, void *, void *, long)` | `void CLocalDetailCacheMap::CObjectCacheGroupCollection::RelocateData(long, void *, void *, long)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00BDE0C0 | `void CQuadTreeElement::RelocateData(long, void *, void *, long)` | `void CLocalDetailCacheMap::CQuadTreeElement::RelocateData(long, void *, void *, long)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00BEAA30 | `void CBankFileAsyncData::ChangeLoadingPriority(void)` | `void CWaterPatchMesh::OnPostRelocation(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00BFD3B0 | `void CEngineWaterBackgroundSubPatch_OnPostRelocation::OnPostRelocation(void)` | `void CEngineWaterBackgroundSubPatch::OnPostRelocation(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |

**Called names.** Calls and data of the kit's rows that take the name of the address they have in Fable.exe (calls to the rows above not repeated):

| Target | Name | Rows |
|---|---|---|
| 0x01436EA8 | `CEngineLandscapeRenderer *NEngineInternal::GPLandscapeRenderer` | 0x00B3B1A0, 0x00B3B4A0, 0x00B428E0, 0x00BE3660, 0x00BE61B0, 0x00BEAA30 |

**Flags.** CompilerFlags of the catalog (CATALOG_EDITS.tsv): 0x00BD9AE0 _global -> CEngineLandscapeMemoryManager, 0x00BD9B50 _global -> CEngineLandscapeMemoryManager, 0x00BEAA30 CBankFileAsyncData -> CWaterPatchMesh.

**Not a plain rename.** These rows leave a local class for the shared header:

| Row | Local class at HEAD | Shared header |
|---|---|---|
| all rows that call the landscape memory manager | their own CEngineLandscapeMemoryManager, under four method names in seven forms | engine/CEngineLandscapeMemoryManager.h |
| 0x00B3B1A0 0x00B3B4A0 0x00B428E0 0x00BE61B0 | a stand-in class for the object at 0x01436EA8 | engine/CEngineLandscapeRenderer.h (`NEngineInternal::GPLandscapeRenderer`) |
| 0x00BDD8E0 0x00BDDCB0 0x00BDDEE0 0x00BDE0C0 | stand-in classes of the detail cache map | engine/CLocalDetailCacheMap.h |
| 0x00BF6B70 | the sub node base with numbered virtual functions | engine/CLandscapeBackgroundSubNodeBase.h |
| 0x00BF9B40 0x00BF9B90 | the two mesh classes, members named by offset | engine/CLocalDetailPrimitiveRepeatedMesh.h, engine/CLocalDetailPrimitiveMeshZSpriteBatch.h |
| 0x00BFD3B0 | a derived shell class | engine/CEngineWaterBackgroundSubPatch.h |

**What the functions are.** After a block of landscape memory has moved, OnPostRelocation of the object in it tells the memory manager who owns the blocks that the object points to. In Fable.exe the two functions that take this call are empty:

| Address | Name | Basis |
|---|---|---|
| 0x00BD9AB0 | `CEngineLandscapeMemoryManager::SetVirtualBlockMovableResource(void*, CMovableResource*)` | both PDBs; first function of its file in Ego_r.pdb (0x009C2220) as in Fable.exe; body `ret 8`; every caller passes a block and its owner |
| 0x00BD9AE0 | `CEngineLandscapeMemoryManager::SetAlignedVirtualBlockMovableResource(void*, CMovableResource*)` | both PDBs; second `ret 8` of the file (Ego_r.pdb 0x009C2250), before AllocVirtual 0x00BD9AF0, which is landed |
| 0x00BD9B50 | `CEngineLandscapeMemoryManager::Defragment()` | all three PDBs; tied to the address by its neighbours and its callers, see below |

**0x00BD9B50 is Defragment.** Fable.exe has the functions of this file in the order of Ego_r.pdb, one after the other, and the bytes remove as many arguments as each declaration has: HandleFailedAllocation(unsigned long) 0x00BD9B30 (`ret 4`, landed), GetMemoryStats(CLandscapeMemoryStats&) 0x00BD9B40 (`ret 4`), Defragment() 0x00BD9B50 (`ret`), ValidateStructure() 0x00BD9B60 (`ret`), RelocateData with four arguments 0x00BD9B70 (`ret 16`, landed), CanRelocateData 0x00BD9B80 (landed). Its only two calls in Fable.exe are 0x00B3B1E0 in CEngineResourceManager::DefragmentBuffers and 0x00B3B4DF in CEngineResourceManager::ChangeScene. Both take MemoryManager (+0x6b0) of the landscape renderer as `this`, right after three calls of CHandleBasedMemoryPool::Defragment. The row had the stand-in `?M@C00bd9b50@@QAEXXZ`; the two callers used `?Defragment@CBufferOwner_00bd9b50@@QAEXXZ`. No other landed row uses either name.

0x00BD9AB0 had four names, in seven forms, in its callers and `C00bd9ab0::M` at its own row. All its landed callers are in this kit. The other direct calls in Fable.exe (0x00BDD9FB, 0x00BF380B, 0x00BFBF18, 0x00BFC018, 0x00BFC118, 0x00BFC218) stand in functions that are not landed.

**Four functions of the detail cache map and one of the water.** 0x00BDD8E0, 0x00BDDCB0, 0x00BDDEE0 and 0x00BDE0C0 are members of classes nested in CLocalDetailCacheMap (CObjectTypeCollection, CQuadTreeElement, CObjectCacheGroupCollection). Both PDBs have them so. 0x00BDD8E0 had the label DestroyProceduralTextureVertexBuffers; it is OnPostRelocation of the collection: RelocateData of the group (0x00BDDEE0) calls it on the collection that it has just moved, and the chain that it walks is the collection's Primitives.

**0x00BEAA30 changes its class.** It was landed as CBankFileAsyncData::ChangeLoadingPriority. It is CWaterPatchMesh::OnPostRelocation: the landed caller 0x00BF3980 calls it by this name on a water mesh, it gives the memory manager the member at +0x10, which is VertexBuffer in engine/CWaterPatchMesh.h, and Ego_r.pdb has OnPostRelocation (0x00AA2740) directly before CanRelocateData (0x00AA2760), as Fable.exe has it before 0x00BEAA50. The real ChangeLoadingPriority is 0x009D5630 and is bound there already. The test of the row was written for the wrong class and is new: it checks that the mesh hands its vertex buffer, with itself as the owner, to the memory manager.

**Catalog and candidate list.** CATALOG_EDITS.tsv gives 0x00BD9AE0, 0x00BD9B50 (both `_global`) and 0x00BEAA30 (CBankFileAsyncData) their class. ORACLE_EDITS.tsv gives these three and 0x00BD9AB0 their names.

**Unused lines removed.** 0x00BDDA50 and 0x00BDE020 only lose a local declaration that they did not use.

**Edited headers** (switches off by default, declarations only, no change of a layout):

| Header | Switch | Declares | Rows that set it |
|---|---|---|---|
| engine/CEngineLandscapeMemoryManager.h | _SETVIRTUALBLOCKMOVABLERESOURCE | 0x00BD9AB0 | the row and its callers |
| engine/CEngineLandscapeMemoryManager.h | _SETALIGNEDVIRTUALBLOCKMOVABLERESOURCE | 0x00BD9AE0 | 0x00BD9AE0 0x00BF9B40 |
| engine/CEngineLandscapeMemoryManager.h | _DEFRAGMENT | 0x00BD9B50 | 0x00BD9B50 0x00B3B1A0 0x00B3B4A0 |
| engine/CLocalDetailCacheMap.h | _ONPOSTRELOCATION | the three OnPostRelocation functions | 0x00BDD8E0 0x00BDDCB0 0x00BDDEE0 0x00BDE0C0 |
| engine/CEngineWaterBackgroundSubPatch.h | _ONPOSTRELOCATION | 0x00BFD3B0 | 0x00BFD3B0 |
| engine/CLocalDetailPrimitiveMeshZSpriteBatch.h | _ONPOSTRELOCATION | 0x00BF9B90 | 0x00BF9B90 |

**Tests.** Ten tests only follow the names; they check the same as before. 0x00BEAA30 has a new one, see above.

**Class tables.** One row stores a table (0x00BE61B0, 0x012A800C, one slot); it is right and unchanged. No row of the kit stands in the list of wrong and short class tables.

## 2. Evidence

- The own function of every row was compiled at HEAD and with the kit and compared with Fable.exe: same bytes, same relocation places. Every changed call was read from Fable.exe (target address of the call), not from the text.
- Class tables (`vtgate2.py`), HEAD against kit: no row gets worse.
- No used copy in the kit's objects differs from its home.

## 3. Open work

- Rows outside the kit that still call one of these functions by another name (target: rows): 0x01436EA8: 0x00BE79D0, 0x00BF84C0.
- 0x00BDDA50 and 0x00BDE020 still write their class as a global CQuadTreeElement; the PDBs have it nested in CLocalDetailCacheMap.
- 0x00BE5D80 keeps its local classes for the patch and for CEngineLandscapeRenderer: the shared headers have no declaration yet for SetMovableResourceHandler (0x00BFC510) and OnRegistedZSortingPatchRelocation (0x00B67780).

## 4. Checks

- Each row was compiled at HEAD and with the kit; the row's own function is byte-equal in all 22.
- Behaviour tests (`logs/kit_tests.log`): 22 of 22 pass.
- Call targets: 107 references, 0 wrong. One callee has a home under another name, as at HEAD: 0x00BFD290 (TesselatePatch) from 0x00BE61B0. Row data: 22 rows, 0 differ.
- Names against the PDB signatures (`pdb_sig_check.py`): 23 names, 0 with another signature.
- Local classes (`local_models.py`): 22 row sources, 0 new models, OK.
- Copies of other functions that a row uses: none differs from its home.
- Step 6b, run ahead of the gate: 22 row objects, 0 clashes, 0 outside copies listed. One pair clashes at HEAD and stays as it is: 0x00BE61B0 (pick-any copy) with 0x00BE59C0, the constructor of CTesselationData.
- COMDAT selection of the own functions: unchanged in all 22.
- Class tables (gate step 6, run ahead on the built objects): 22 rows pass, 0 stop.
- Tracker: 0x00BD9AE0 and 0x00BD9B50 read as `catalog_standin` in FINDINGS.tsv, because that check does not see CATALOG_EDITS.tsv. With the edits both agree with the PDB.
- 0x00BDE0C0 writes the inline OnPostRelocation of the group collection, as at HEAD; Fable.exe has it expanded and no copy of its own.
- Pre-check with LAND_PRE=1 and step 7b (`logs/precheck.log`): passed. Full gate: passed on 1c492c93d3 (`logs/land_check.log`), stage sha 4eb51853e0.

## Landing

- Queue subject: land: the landscape memory functions and their callers take their PDB names
- Body: The two empty functions that take the owner of a moved landscape block had five made-up names in their callers. They and the OnPostRelocation functions that call them take the names of both PDBs, and the callers use the shared headers instead of local classes. One function moves from a file class to the water mesh, where it belongs. No function changes.
