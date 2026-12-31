# C_ONE_11: 183 addresses get one name each

Account C kit. 183 rows, and 29 rows whose file only includes a file of the kit (17 unwind rows, 12 thin rows); 4 new or respelled tests (one is the copy of the test of 0x00C271F0 that its unwind row 0x012133C0 carries: four stand-in callees respelled as there), 33 shared headers with new text behind switches that are off by default. No own function changes a byte. No new row; one new header, engine/CLandscapeBackgroundLoadTask.h; no new `_<address>` name. One row gets a compiler flag in the catalog (0x00C29480).

**On top: open work and what needs reading**

- **OPEN WORK, 128 rows keep their old test, which holds its own copy of the function** (MODEL_TESTS.tsv, reason "own function unchanged, classes replaced"). These are not evidence and not counted as passed: a test on the row's own object is still to be written for each. The conditions were measured by script (logs/COPY_ROWS.tsv): own function equal to Fable.exe, bytes and every target, at HEAD and now; every new or changed copy with a home equal to Fable.exe there; no copy without a home reached from the own function.
- **OPEN WORK, three pick-any homes are ordinary functions in retail:** 0x00AEB2D0 `CParticleEmitterList::FindVisible` (particle_engine.cpp 316-366 in FableWin.pdb), 0x00BF63E0 `~CLandscapeBackgroundLoadTask` (engine_landscape_background_tree_node.cpp 21-28) and 0x00AD9720 `CVertexGroupBlockList::AddBlock` (lib_vertex_group_block.cpp 241-243). Each is an ordinary function in retail and becomes strong again when the rows of its file are one unit.
  - 0x00AEB2D0 goes from ordinary to pick-any (HOME_CHANGE.tsv; MAY list of home_change.py, A, 2026-12-31, for this one address): `CParticleEmitterManager::PreparePrimitives` 0x00AEB990 of the same .cpp file is equal to Fable.exe only with this body in its unit (244 bytes; 259 when it is only declared). Fable.exe has a call there, 0x00AEB9F2. The home and the copy in 0x00AEB990 are written from the one body in engine/CParticleEmitterList.h: 453 bytes, IDENTICAL; 0x00AEB990 stays equal with the header of this kit, 244 bytes.
  - 0x00BF63E0 goes from ordinary to pick-any (HOME_CHANGE.tsv; MAY list of home_change.py, A, 2026-12-31, for this one address): the deleting destructor 0x00BF8C10, written on demand in the same object, is equal to Fable.exe only with this body in its unit (65 bytes; 38 when it is only declared). The one body stands in the new header engine/CLandscapeBackgroundLoadTask.h; 0x00BF63E0 0x00BF6410 0x00BF7F70 0x00BF8030 0x00BF84C0 0x00BF8C10 read it and are equal to Fable.exe. Their copies, and the one in 0x00BF73A0 outside the kit (its own text, unchanged), are IDENTICAL to the home, 36 bytes; the home stands before all of them in link_order.txt. At HEAD the ordinary home clashes with the copies in 0x00BF73A0 0x00BF7F70 0x00BF8C10 (LNK2005); this kit ends that.
  - 0x00AD9720 stays pick-any, as at HEAD: the copies in 0x00AD9980 and 0x00ADA240 are written from the one body in engine/CVertexGroupBlockOptimiser.h, 78 bytes, IDENTICAL.
- **51 rows change in names only** and keep the old test too (reason "names only"). Three rows have a test that links their object: 0x00C20370 0x00C271F0 0x00C32060.
- **OPEN WORK, one address keeps a second name in a landed row outside the kit,** only in an unused copy there, so its old table line stays: 0x00B836E0 as `CRetailList<..>::clear` in 0x00B83D20.
- **Copies without a home: 858 in 112 rows** (logs/COPY_NOHOME.tsv, with the addresses). Same bytes found in Fable.exe: 452 (no proof of the name); not found: 82; too short to search: 324.
- **21 of these copies in 15 rows stand with other bytes in at least one HEAD object as well** (last two columns of logs/COPY_NOHOME.tsv; measured against more HEAD objects than before). 17 of them also stand with the bytes of this kit in at least one HEAD object; four do not: `~C3DSkeletalMorphTarget` (19 bytes) in 0x00A454F0 and 0x00A455A0, `allocator<long>::deallocate` (18 bytes, found in Fable.exe) in 0x00ABEEB0, `IUserCallback()` (3 bytes) in 0x00C1DF70. None is reached from an own function (condition of logs/COPY_ROWS.tsv).
- **Copies that differ from their home** (`usedcopies.py` on the trial objects, on HEAD's tables with the kit's names; logs/usedcopies.log):
  - Used, one row, as at HEAD: 0x00AED2F0 holds `CParticleEmitter::GetFadeAlpha` 0x00AECD70 (207 bytes; bytes, relocations and use as in HEAD's object; USED_OK.txt). Its cure is work of C_NCURE_21.
  - Unused, as at HEAD (bytes and relocations of HEAD's object): 0x00A54B50 (`less<CCharString>::operator()` 0x0042AAB3), 0x00AD94F0 (`_Rb_global<bool>::_M_increment` 0x004292C0), 0x00ADA240 (`vector<bool>::erase` 0x004676BB), 0x00C271F0 (`ceil` 0x0057A2D0).
  - Outside the kit, unused, as at HEAD: 0x00B087C0 holds `CParticleUpdateParameters::GetUpdateParam` with 91 bytes, home 0x00AF3080 97 bytes (DIFFCOPY_OK.txt, one line). The other 86 outside copies of the 66 homes that go pick-any, change their name or get their first self_symbols.tsv line are equal to Fable.exe, bytes and targets, and call by the names that the home uses.
  - 0x00A557E0 loses the one it had at HEAD (`_M_increment` 0x004292C0), with a switch that HEAD has.
- **0x00A46790 and 0x00A5E2E0 have one name now, `vector::operator=`,** which their own rows have at HEAD already. HEAD's table also binds `CArray::operator=` (and `CBoneMorphArray::operator=`) to them; that is another function, 19 bytes that VC7.1 writes for the class and that only call the vector's. Fable.exe has it at 0x00A469C0 (calls 0x00A46790) and at 0x00A5E5A0 (calls 0x00A5E2E0), addresses without a row and without a name. The objects of 0x00A454F0 0x00A455A0 and 0x00A5D8B0 hold unused copies of it, equal to those bytes, call target too.
- **One name replaces one that a PDB has:** 0x00AD9720 is `CVertexGroupBlockList::AddBlock` now, HEAD has `CArray<CVertexGroupBlock>::push_back`. FableWin.pdb has both names. AddBlock is an ordinary function of lib_vertex_group_block.cpp (lines 241-243), so it must stand in Fable.exe once; the one place that fits is 0x00AD9720, among the ordinary functions of the file and right in front of RemoveAllSubsets 0x00AD9770 (256-276), while the element's template functions stand together behind them: list::push_back 0x00ADCE10, _M_insert_overflow 0x00ADCE60, vector::push_back 0x00ADCFD0. Fable.exe has no call and no jump to 0x00AD9720; 0x00ADA240 has it expanded. Its selection does not change (see above).
- **Three homes change from ordinary to pick-any by a line of HOME_CHANGE.tsv:** 0x00AEB2D0 and 0x00BF63E0 (see above) and 0x00A16960, the copy constructor of `CNavQuadTreeMap`: FableWin's lib_navigator_manager.obj has it as function 352, compiler-generated, without lines.
- Homes that go from ordinary to pick-any because they are now what they are in Fable.exe (step 7d): 30 instances of the shared templates: 0x00A0A840 0x00A0A880 0x00A17480 0x00A17510 0x00A31320 0x00A314E0 0x00A33800 0x00A54B50 0x00A61D20 0x00A72690 0x00A72B90 0x00ADC0D0 0x00ADC830 0x00ADC950 0x00AEA680 0x00AEA880 0x00AF3700 0x00AF3B70 0x00AF3BF0 0x00AF3C10 0x00B44170 0x00B836E0 0x00B83820 0x00B83950 0x00B85510 0x00B97D90 0x00B98040 0x00BF3290 0x00C1B460 0x00C29480; 9 deleting destructors: 0x00A37850 0x00A98450 0x00AA7440 0x00ABEEB0 0x00AC3960 0x00AC69D0 0x00B1FFA0 0x00B37410 0x00BF34B0.
- **Flag:** 0x00C29480 is a thin row of 0x00C295B0 and takes its `/Gr` (CATALOG_EDITS.tsv); the row had no flags. Its bytes are equal with it.
- **0x00C256F0, `C3DVector::operator==`, gives bool, as in the PDBs;** HEAD's declaration says int. The declaration with bool stands in engine/C3DVector.h behind `FABLE_RETAIL_C3DVECTOR_OPERATOR_EQ_BOOL_ONE`, used by the row and its callers 0x00C10E50 0x00C10F40 0x00C20370. The int declaration stays for the landed files that set `FABLE_RETAIL_LIBPK_TRACKED_POSITION_PASS33`; none of them calls the operator.
- **New inline controls, both constructors that Fable.exe expands in their two users:** `CEngineDynamic3DResourceManager()` and `CEngineVertexBufferPool()` are FABLE_FORCEINLINE in engine/CEngineVertexBufferPool.h, behind `FABLE_RETAIL_CENGINEVERTEXBUFFERPOOL_CTOR_ONE` (0x00BCA770, 0x00BCC5F0). 0x00BFACC0 sets the old switch `FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_ASSIGN_FORCEINLINE`: the assignment of the primitive handle is FABLE_FORCEINLINE there, as Fable.exe expands it.
- **14 thin rows are new:** each includes the file of the function that makes the compiler write it, and has no code of its own: 0x00A16960 0x00A557E0 0x00A98450 0x00AA7370 0x00AA7440 0x00ABEEB0 0x00AC3960 0x00AC69D0 0x00AD9B20 0x00ADA240 0x00B1FFA0 0x00B37410 0x00BF34B0 0x00C29480.
- **29 rows join because they include a file of the kit.** The 17 unwind rows: 8 stand in self_symbols.tsv under the new symbol of their parent, 0x01211320 0x012114AC 0x012114BE 0x012118A0 0x012118A9 0x01211EC0 0x01212400 0x01212900; the other nine change in the comment only, 0x01211476 0x012114D0 0x012114E2 0x012125B0 0x012133C0 0x01213C1A 0x012140F0 0x012140FB 0x012141C0. The comments name the parent as it is called now, and five say what the block destroys: 0x01211320 0x01212400 0x012133C0 0x01213C1A 0x012141C0. The 12 thin rows keep their text: 0x00AA7030 0x00AA7070 0x00AA70B0 0x00AA7120 0x00AA7160 0x00AA7460 (all of 0x00AA5C80), 0x00A2DB10 0x00A353F0 0x00B31A30 0x00B83FA0 0x00BCBE80 0x00BCD7A0.
- **0x00AA5C80, the constructor of `C3DMeshFileXLoader`, takes one switch, no name of its own changes:** its class has no written destructor in Fable.exe (0x00AA7443 calls `~C3DMeshFileLoader` 0x00A9A900 directly). HEAD's header declares one, so the deleting destructor that the class table makes the compiler write in this unit, and in its 6 thin rows, called `??1C3DMeshFileXLoader`, a function that Fable.exe does not have. With the switch the copies are equal to the home 0x00AA7440, call target too.
- **0x00BF7F70** calls the deleting destructor 0x00BF8C10, and its object holds a copy of it that called 0x00BE0400 as `ReleaseRequest(void*)`; the copy says `ReleaseRequest(long)` now, as the home does. The row reads engine/CLandscapeBackgroundTreeNode.h, engine/CEngineStaticMapFileBlockManager.h and engine/CEngineLandscapeRenderer.h now, with switches that HEAD has; its local views of these classes are gone. Its own name is private and virtual, `EAE`, as in all three PDBs; HEAD's object had `QAE`. `CLandscapeBackgroundLoadTask` comes from the new header.
- **0x00A175A0** is a thin row of 0x00A15670 as at HEAD; it is a row of the kit because its callee 0x00A17570 has the new name, and only its comment changes.
- **Helper functions that only make the compiler write a deleting destructor** stand in an unnamed namespace and are never called: 0x00A37850 0x00B98230 0x00BF3290. Two more only return the address of the member that their row is, so that the compiler writes it, and are never called: `ReferenceFindVisible` in 0x00AEB2D0, `ReferenceAddBlock` in 0x00AD9720. `DestroyLoadTask` in 0x00BF63E0 calls the destructor of the header, so that the compiler writes it, and is never called.
- **Full specialisations:** 0x00AD94F0 keeps those that stood at HEAD (documented there as scaffolding). No row file adds one. Two shared headers gain some, behind switches that are off by default: engine/CNavQuadTreeMap.h declares `template<> std::list<CNavQuadTreeMap>::~list();` (the unit of 0x00A15670, see 0x00A17570 below), and stlport/fable_map.h has the two constructors of the tree `<unsigned long, long>` with their bodies, beside the members that HEAD specialises there (0x00AD9030 0x00AD9B20 0x00ADA240).
- **0x00B42B10 is on engine/CEngineWorldMap.h, stlport/fable_containers.h and their list and vector now;** HEAD had a local `CEngineWorldMap`, a local `CArray` and a list node of its own. 0x00B42D10 and 0x00B42ED0 use the shared `CArray`; their local `CEngineWorldMap` stood at HEAD.
- **0x00C1EE60, 0x00C1F320 0x00C1F380 0x00C1F3C0 0x00C1F400 0x00C1F440** are members of `CEventTriggerRef` (libpk/CBankProcessor.h) now; HEAD had a second class, `CItemAction`, for the same 8 bytes, and local item classes. Two of them cast between the two spellings of the trigger set that the headers have (`CNamedSet`, `CItemDispatcher`), as the landed 0x00C1EEE0 does. Descriptive names: no PDB covers libpk.
- **0x012B3FA0 is the class table of `PKCTimerManager`, and 0x00C25A20 writes it for the first time.** At HEAD the constructor stored the address as an int (`g_vtbl_c25a20`); it uses the shared class now. The table has one slot, and the slot is right: 0x00C259E0 `PKCTimerManager::ThreadMain`; the program's text follows directly behind it. libpk has no type descriptors, so the gate cannot find the table by itself: one line in VT_ACCEPT.tsv with the recorded verdict in logs/vt_00c25a20.expected, accepted by A on 2026-12-31 00:33 UTC for this address alone.
- **Declarations without layout and casts:** no row declares a class without layout; 7 rows have 13 casts that HEAD's text does not have. 35 rows still define classes of their own that have a shared header (77 classes); they stood there before. No new local class of a type that has a header (local_models.py: 1 new model, `CFillTimingEventNames` in 0x00A4EF90, which no header has).
- **87 names stand in DESCRIPTIVE.tsv; 17 of them rest on one source**, the binding of a landed caller.

## What it does

- 183 addresses with more than one name, or with a stand-in, keep one: 13 of kind A, 61 of kind B, 103 of kind D, 6 of kind E (names1/PLAN.md).
- Destructors of STLport containers stand in pairs in Fable.exe, `~_List_base` (`~_Rb_tree`) at the lower address and `~list` (`~map`) at the higher one, as in 90 of 90 pairs whose names are proven (32 of them lists): 0x00A17510/0x00A17570, 0x00ADC830/0x00ADC950, 0x00B83820/0x00B83950, 0x00B97D90/0x00B98040.
- **0x00A17570 is `~list<CNavQuadTreeMap>` now; HEAD names it `~_List_base`.** Evidence: the address order of the 32 landed pairs of lists, none the other way round, and the callers: 0x00A17570 has one, the deleting destructor of `CNavigatorManager` (0x00A175A0), which destroys the member `QuadTrees`; 0x00A17510 has none. Both functions have the same 25 bytes, so the bytes do not decide. The unit of 0x00A15670, in which 0x00A175A0 is a thin row, calls `~list` now: that one destructor is declared without a body behind `FABLE_RETAIL_CNAVQUADTREEMAP_LIST_DTOR_ONE` (engine/CNavQuadTreeMap.h). Without it VC7.1 expands `~list` there and calls `~_List_base`.

## Headers (all new text stands behind switches that are off by default)

| Header | Rows that read it, on any way |
|---|---|
| engine/C3DVector.h | 25,233 |
| stlport/fable_map.h | 17,276 |
| engine/CChecksumCacheFile.h | 1,269 |
| libpk/CSoundEventSet.h | 577 |
| libpk/CAudioResources.h | 549 |
| libpk/CSoundEventManager.h | 541 |
| engine/N3DPrimitive_CStaticBlock.h | 194 |
| engine/C3DPrimitive2.h | 193 |
| engine/CCodaSource.h | 175 |
| libpk/CAmbientTrigger.h | 123 |
| engine/CParticleEmitter.h | 115 |
| engine/CEngineWorldMap.h | 113 |
| engine/CEngineScene.h | 89 |
| engine/CEnginePrimitiveRenderer.h | 81 |
| libpk/CBankProcessor.h | 77 |
| engine/CNavQuadTreeMap.h | 51 |
| engine/CShaderResource.h | 44 |
| engine/CodaPositionApi.h | 43 |
| engine/CPSCSplineBase.h | 41 |
| engine/CEngineSubPrimitiveRenderer.h | 37 |
| engine/CLocalDetailCacheMap.h | 36 |
| engine/C3DSkeletalMorph.h | 23 |
| engine/CEngineWeatherRenderer.h | 19 |
| engine/CCoda2DSource.h | 18 |
| engine/CEngineVertexBufferPool.h | 17 |
| engine/CCodaListener.h | 16 |
| engine/CLocalDetailPrimitiveMeshZSpriteBatch.h | 16 |
| engine/CSoundEmitterLH.h | 12 |
| engine/CVertexGroupBlockOptimiser.h | 9 |
| engine/CParticleEmitterList.h | 29 |
| engine/CLandscapeBackgroundLoadTask.h | new, 6 rows of this kit |
| engine/C3DMeshFileXLoader.h | 2 |
| engine/CLandscapeLayerMesh.h | 2 |
| engine/CVertexShaderInput.h | 2 |

## Evidence, on trial objects (not the built ones)

- Own functions: 183 of 183 equal to Fable.exe, bytes and every target.
- Tests: 183 of 183 pass with the kit's headers, 179 alone and 4 with the object of the row.
- Header proof (hdreq11.sh, the comparison of gate step 4b): 25,986 landed rows read a changed header on any way, source and test each; 0 of them get another text after the preprocessor (measured at head 79245de0ef; of the header texts only one comment, in engine/C3DMeshFileXLoader.h, has changed since).
- Pre-check on a trial tree (all steps up to the tracker), run on an earlier state of the kit at head 79245de0ef: passed, 191 moves. At the head of the build: 187 moves, the 187 lines of EXPECTED_MOVES.tsv; 186 are addresses of the kit (0x00C20390 among them: it reaches one name since the outdated line of 0x00C10A30 left the table in 1bbd67c2ed), the last one is 0x00CBE030, whose name `?OnInitialActivate@@YIXPAVCTCVillage@@@Z` stood at several addresses and is its own alone now that C_ONE_10 and this kit (0x00AF3C10) have renamed the others. Seven handler addresses that an earlier plan expected (0x01211339 0x012114B4 0x012114C6 0x012118B2 0x01211EC8 0x01212408 0x0121290B) get no line in the tables: their new `__ehhandler$` name stands with the unwind row of the parent, map-only, as in the landed kits.
- Names without an address (names1/unbound.py, every relocation in every code section of the 183 objects, 2,506): one, the class table of `IUserCallback` in an unused copy of its constructor (0x00C32060, as at HEAD; Fable.exe has no such table). 0x00C1DF70 sets the landed switch `FABLE_RETAIL_IUSERCALLBACK_NOVTABLE` of libpk/IUserCallback.h, so its object and that of its unwind row 0x012125B0 do not hold the table; the function is equal with and without it; no name of the objects stands for an address whose row has another name.
- The three unused copies of `CArray::operator=` are compared with Fable.exe at 0x00A469C0 and 0x00A5E5A0, bytes and target (homes.py, HOME_AT.tsv): equal.
- Copies outside the kit (names1/outcopies.py: 66 homes that go pick-any, change their name or get their first self_symbols.tsv line; every landed row that defines one of the names, 87 copies in 63 rows): 86 equal to Fable.exe at the home, bytes and every target, by the names of the home; the one left is the unused copy in 0x00B087C0 named on top.

## Not checked

- Errors put into the built objects.

**Gate.** The builder's check (LAND_BUILDER=1: steps 0 to 6b and the tracker) passed on FullDecomp-C 355139f4fb; stage sha 7aadacccb73c91a5ccfec23d3a0e69ba3b8d7168.

## Landing

- **SELF_ADD.tsv** marks the unwind row 0x01213C1A with the name of its parent. It has no line in self_symbols.tsv at HEAD, and the kit adds none. The file only tells the readers of Fable.exe (exe.py, retail.sh) that this row is a block inside the parent 0x00C2E610, not a function of its own.
- Old tests that stay (rule of 29 Dec 19:00 for the C_ONE kits): the old test of a row may stay when its own function equals Fable.exe, bytes and every target, at HEAD and now, no flag changes, and every new or changed copy with a home equals Fable.exe there. Each copy without a home must not be called by the row's own function, also not through another copy; its bytes are searched in Fable.exe (found, not found, too short). What still differs is named on top with address and symbol. These rows are open work, not evidence and not passed tests.
- Header proof and pre-check: see above; both are to be repeated on the head of the build.
- **Cured after the first build of this kit stopped in step 6b (31 Dec), measured on the objects of that build with the changed rows compiled anew:**
  - 0x0075A530 uses the shared `RHSet` and no `GetRHSet` of its own, whose copy clashed with the home 0x0075BF70. It reaches the mesh bank by `CWorld::PeekMeshBank()`, which FableWin's code calls at this place (FableWin.pdb, `?PeekMeshBank@CWorld@@QBEPBVCMeshDataBank@@XZ`; inline in retail). 611 bytes.
  - 0x00AEB2D0 only declares `CParticleEmitterList::Insert` (`FABLE_RETAIL_EMITTER_LIST_INSERT_DECL_ONLY`), so its object holds no copy of 0x00AEB190; its home is pick-any, see on top.
  - 0x00AD9720 keeps the pick-any home of HEAD; TO_STRONG.tsv and the switch that only declared AddBlock are gone.
  - 0x00B429E0 `CEngineMap::CEngineMap` joins as a row: it only declares `~CEngineStaticMapFileBlockManager` now, so its object holds no copy of it. 172 bytes.
  - 0x00BF63E0, found ahead of the build in step 7b (two LNK2005 definers more than HEAD, 0x00BF8030 and 0x00BF84C0): its home is pick-any, see on top.
- Queue subject: `land: 183 addresses that had several names, or a stand-in, keep one name each (C_ONE_11)`
- Body: `Homes take the names of the PDBs or of the templates that they are, and their callers use the same names. Rows take their types from the shared headers instead of local stand-ins. The headers only gain switches that are off by default. No own function changes a byte.`
