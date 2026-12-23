# B_OWN_3: nineteen functions that stood on another function's name take their own, with five rows beside them

Account B link-first kit (B7), from sheets OWNNAMES_PLAIN, GUILDSEAL_QUEUE, FILTER_SHOTFIRED, REPEATEDMESH and VORBIS_PACKCOMMENT. Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/B_OWN_3.tsv`, `logs/HAND.tsv`, `logs/edits.patch`).
Built at __BASE__. Gated at __GATED__.

**Problem.** Each row defines or calls a function under a name that belongs to another address or to none, so a link binds the wrong function or finds none.

| Row | At HEAD | Kit | Source |
|---|---|---|---|
| 0x006404B0, 0x006405B0 | `AddLearnedExpression`, `list<CUnprovenElement>::remove` | `CEngineManager::RemoveEngine(CIEngine&)`, `list<CIEngine*>::remove` | Ego_r.pdb and FableWin.pdb; the list instance FableWin.pdb |
| 0x006A81F0 | `CThingFilter_NoiseCameFromThing::operator()(CThing*)` | `operator()(const CThing&)` | Ego_r.pdb and FableWin.pdb |
| 0x00809210 | the same name as 0x006A81F0 | `CThingFilter_ShotFiredByThing::operator()`, in an unnamed namespace | Ego_r.pdb and FableWin.pdb; it tests TCI_SHOT_DEFINITION |
| 0x004853BD, 0x00485125 | `CTavernTableDef::operator=` twice | copy and converting constructor of `pair<const CWideString, bool>` | callers; the second in FableWin.pdb |
| 0x00471C9A, 0x00471C79 | `CNearestBuildingWithProperty`, `Alloc` | copy constructor of COpinionTransientOffset, `_M_create_node` of its list | Ego_r.pdb and FableWin.pdb; STLport 4.6 |
| 0x0041C150, 0x0041C700 | `CGraphicFrame::UnInitialise` (which is 0x00A00B90) twice | `~CGraphicFrame`, `CGraphicFrame::ReleaseData` | FableWin.pdb; which is which rests on the order alone |
| 0x005813A0, 0x00581266, 0x005810DA | `GetLookDirection`, `_Umove`, `__copy` over const | `std::copy`, `__copy_aux`, `__copy` of CHeroMarriageInfo into a list | the call chain from 0x0057E2F1; STLport 4.6 |
| 0x00656D0B | `CGameEvent::AddUBYTE` | `deque<pair<CCharString, long> >` constructor | FableWin.pdb; called by 0x00651904 |
| 0x00B31FE0, 0x00B991D0 | `Run`, a method of a `_Methods` class | `UpdateRepeatedStaticMesh` of the renderer and of its manager | Ego_r.pdb and FableWin.pdb |
| 0x00B32F70, 0x00B9AB30 | `CAddMeshDesc` without its namespace; `CreatePrimitive` | `AddRepeatedStaticMesh` of the renderer and of its manager | the same |
| 0x00BF9BC0 | `RepeatedMeshView::SetupPrimitiveDesc` | `CLocalDetailPrimitiveRepeatedMesh::SetupPrimitiveDesc`, private | the same |

Callers respelt: 0x00651904, 0x00BF9CC0, 0x00BFABA0, 0x00C8EA70.
0x00C8EA70 `vorbis_commentheader_out` calls the static `_vorbis_pack_comment` 0x00C8E790 of the same file, info.c. Another object cannot bind a static, so it becomes a thin row of 0x00C8E790, whose text now holds the real caller.

**Flag.** 0x00C8EA70 gets `/GS` in the catalog, as 0x00C8E790 has it: one file, info.c, and libvorbis-1.0.1 has /GS in vendor_libs.tsv.

**Headers.** All add-only, off by default, no layout change:
- engine/CEngineManager.h `..._REMOVEENGINE`, engine/CTCCreatureOpinionOfHero.h `FABLE_RETAIL_COPINIONTRANSIENTOFFSET_COPY_DECL`, engine/CGraphicFrame.h `..._RELEASE_OWNERS`: declarations. In CGraphicFrame.h the existing `#ifdef` of the forced destructor becomes the `#elif` of the new one.
- engine/CEnginePrimitiveManagerRepeatedStaticMeshes.h `..._REPEATEDMESH_DECLS`, engine/CEnginePrimitiveRenderer.h `..._ADDREPEATEDSTATICMESH`, engine/CLocalDetailPrimitiveRepeatedMesh.h `..._SETUPPRIMITIVEDESC`: declarations.
- engine/CLocalDetailPrimitiveMeshZSpriteBatch.h `FABLE_RETAIL_CLOCALDETAILOBJECTCOLLECTIONTYPE_NORMAL_AND_WIND`: two inline getters of Ego_r.pdb.
Asserts below an insertion keep their line numbers (`FABLE_STATIC_ASSERT_AT`).
New local class: CThingFilter_ShotFiredByThing in 0x00809210, file-local in both PDBs; the text of its landed caller 0x0080A550. 0x00B9AB30 and 0x00BF9BC0 use the shared handle and primitive headers.

**Class tables.** 0x00B9AB30 now emits the right table of CEnginePrimitiveHandle, 0x0122F598; the wrong table of its former local class is gone (VT_GONE.tsv).

**Copies.** `logs/ALLCOPIES.txt`. Lines "selection 1 2 DIFF" are copies of strong homes with the same bytes; `??0CEnginePrimitiveHandle@@QAE@XZ` has two landed addresses, and the copy equals the first. __OUTSIDE__

**Home changes, strong -> pick-any (rule 3).** Template instances only. Homes: 0x00471C79, 0x00485125, 0x004853BD, 0x00581266, 0x005813A0, 0x00656D0B (6). Homes: 0x00471C79, 0x00485125, 0x004853BD, 0x00581266, 0x005813A0, 0x00656D0B (6).

**Names.** DESCRIPTIVE.tsv: 0x0041C150, 0x0041C700 (order), 0x00471C79, 0x004853BD, 0x005813A0, 0x00581266, 0x005810DA (one source: the callers and STLport's text). One PDB: 0x00485125, 0x006405B0, 0x00656D0B.

**Table.** TABLE_CHANGES.tsv: the old spellings go with their last binder.

**Left out.** 0x008E60D0 and its caller 0x008E57D0: on the shared rough-area template one stack load stands two instructions later than in retail. The rows of these sheets that account A holds.

**EXPECTED_MOVES (__NM__).** __MOVES__

**Tests.** 0x006404B0: drives RemoveEngine on the shared class and also checks that the object is unchanged. The others are unchanged. None includes its row.

## Landing

- Queue subject: land: B_OWN_3, RemoveEngine, AddRepeatedStaticMesh, the marriage list copy and other functions take their own names, 24 rows
- Body: 24 rows, seven add-only header opt-ins, /GS for one libvorbis row. After B_PRIMHANDLE_2, whose handle opt-in 0x00B9AB30 uses.
