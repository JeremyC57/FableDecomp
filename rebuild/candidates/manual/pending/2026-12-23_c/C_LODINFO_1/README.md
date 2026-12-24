# C_LODINFO_1: the mesh loaders on the shared mesh classes, and the PDB names of five data addresses

Account C link-first kit. No function changes: every row's own bytes are Fable.exe's before and after. It closes open work that C_RES_2 named at 0x00A24A80.

## 1. What changes

8 rows. One function takes another name; the others keep theirs. Two shared headers get one switch each, off by default.

**Own names.** The names are shortened (no `class`, no allocator); the exact spellings are in KIT.tsv.

| Row | At HEAD | Kit | Source |
|---|---|---|---|
| 0x00A24A80 | `void C3DMeshInfo::BeginLoadingStats(bool)` | `void C3DMeshInfo::BeginLoadingStats(bool) const` | Ego_r.pdb, FableWin.pdb |

**Called names.** Calls and data of the kit's rows that take the name of the address they have in Fable.exe (calls to the rows above not repeated):

| Target | Name | Rows |
|---|---|---|
| 0x009D58D0 | `CCountedPointer<CBankFileAsyncEntry> CBankFileAsync::GetAsyncEntry(unsigned long)` | 0x00A24A80 |
| 0x0129CDD0 | `const C3DMeshInfo::CMeshData::`vftable'` | 0x00A24A80, 0x00A256F0 |
| 0x0139723C | `long PhysicsMeshLoadingPriority` | 0x00A25BD0 |
| 0x01397240 | `long MeshLoadingPriority` | 0x00A24A80, 0x00A256F0 |
| 0x01397244 | `long AnimationLoadingPriority` | 0x00A26730 |
| 0x01397248 | `unsigned long CMeshDataBank::NextMeshID` | 0x00A24520, 0x00A24A80, 0x00A256F0 |
| 0x013D2D6C | `CMovableResourceMemoryPool *N3DMeshAllocators::DataMemoryPool` | 0x00A24520, 0x00A91640 |

**Not a plain rename.** The rows below move from local classes to the shared headers.

| Row | Change |
|---|---|
| 0x00A24430 C3DMeshLODInfo constructor | the file of three functions, in the order of Fable.exe: this constructor, 0x00A24A80 and 0x00A256F0. The local classes are gone: engine/C3DMeshInfo.h, engine/C3DMeshLODInfo.h, engine/CMeshDataBank.h, engine/CBankFileAsyncEntry.h |
| 0x00A24A80 C3DMeshInfo::BeginLoadingStats | no code of its own any more, it includes that file. The function is const now, as in both PDBs and in the header |
| 0x00A256F0 C3DMeshInfo::BeginLoading | no code of its own any more, it includes that file |
| 0x00A2B690 C3DMeshLODInfo deleting destructor | no change of the text that counts: it includes the file of 0x00A24430, as at HEAD |
| 0x00A24520 C3DMeshLODInfo::BuildMesh | takes the mesh id with `CMeshDataBank::AllocateMeshID()` (inline, private; its body is the old statement) |

**Class tables.** 0x00A24A80 and 0x00A256F0 wrote two wrong tables; both are right now:

| Table | Name at HEAD | Name now | Slots in Fable.exe | Slots at HEAD | Slots now |
|---|---|---|---|---|---|
| 0x0129CDA4 | `??_7C3DMeshLODInfo@@6B@` | the same | 10 | 2 | 10 |
| 0x0129CDD0 | `??_7CMeshData@@6B@` | `??_7CMeshData@C3DMeshInfo@@6B@` | 2 | 2, not found by its name | 2 |

The file now also makes the deleting destructor of C3DMeshInfo::CMeshData, whose home is 0x00A2B6D0: a small unused function in it makes the compiler emit the class's implicit destructor out of line, so that 0x00A2B6D0 is equal to Fable.exe's 30 bytes and calls 0x00A2B6F0, as there.

**One file for the constructor and its two uses.** Both PDBs have `C3DMeshLODInfo(const C3DMeshInfo*, unsigned long)`, private, in lib_mesh_data_bank.obj, among the ordinary functions of that file, together with BeginLoadingStats and BeginLoading. Fable.exe has it expanded in both and keeps its body at 0x00A24430, which nothing calls. So it is an ordinary function that the compiler expands inside its own file, and the kit writes it so: no `inline`, no keyword, no flag. All three functions are equal to Fable.exe's (51, 592 and 640 bytes), with the same calls and the same stack frame as before. The copy under another name that C_RES_2 left in 0x00A24A80 is gone.

**COMDAT selection.** No own function changes it. The three functions of the file are strong and 0x00A2B690 is pick-any, before and after.

**Data names.** Five data addresses had descriptive names; the PDBs have them:

| Address | At HEAD | Kit | Source |
|---|---|---|---|
| 0x0139723C | `g_PhysicsMeshReadPriority` | `long PhysicsMeshLoadingPriority` | Ego_r.pdb, FableWin.pdb, Ego_d |
| 0x01397240 | `g_MeshReadPriority` | `long MeshLoadingPriority` | Ego_r.pdb, FableWin.pdb, Ego_d |
| 0x01397244 | `g_AnimationReadPriority` | `long AnimationLoadingPriority` | Ego_r.pdb, FableWin.pdb, Ego_d |
| 0x01397248 | `g_NextMeshID` | `CMeshDataBank::NextMeshID` | Ego_r.pdb, FableWin.pdb, Ego_d |
| 0x013D2D6C | `g_MeshDataMemoryPool` | `N3DMeshAllocators::DataMemoryPool` | Ego_r.pdb, FableWin.pdb, Ego_d |

The first four stand in this order, four bytes apart, in the data of Ego_r.pdb (3:0002F550 to 3:0002F55C) and of FableWin.pdb (4:000289A8 to 4:000289B4), as in Fable.exe, and each is used by the loader that its name says. DataMemoryPool stands directly before ClothMemoryPool in both PDBs, as 0x013D2D6C stands before 0x013D2D70, whose name is landed. The three priorities are `long` in the PDBs; the callee takes an EThreadedFilePriority, so each use has a static_cast. The descriptive names of the three had the type EThreadedFilePriority, so for them the type changes with the name. Their five lines leave descriptive_names.tsv.

All uses of the five addresses in Fable.exe were read. The ones in landed rows are all in this kit. One place has no landed row: 0x00A23BC0 (16 bytes, uses 0x01397248 at 0x00A23BC2 and 0x00A23BCB) is AllocateMeshID itself, kept out of line. Nothing calls it, it stands behind SetDP3BumpEnable (0x00A23B60) as 0x00B5FE40 stands behind 0x00B5FDE0 in Ego_r.pdb, and the copy in the kit's objects has its 16 bytes.

**Headers.** engine/C3DMeshLODInfo.h: the switch FABLE_RETAIL_C3DMESHLODINFO_CTOR_DECL, inside the block of FABLE_RETAIL_CMESHDATABANK_STATS_LOADING_PASS33, only declares the constructor that the block writes inline. Only the file of 0x00A24430 sets it.

engine/CMeshDataBank.h: under the switch FABLE_RETAIL_CMESHDATABANKENTRY_LODINFO_FRIEND, inside the block of FABLE_RETAIL_CMESHDATABANK_STATS_LOADING_PASS33, the declaration `friend class C3DMeshLODInfo;`. Only 0x00A24520 sets both. AllocateMeshID is private in both PDBs, and BuildMesh counts the same mesh id in Fable.exe. The PDBs do not record friends, so the declaration is ours.

**Changed comments.** The callee lists of 0x00A24A80, 0x00A256F0 and 0x00A26730 name 0x009D58D0 and 0x009FC3D0 as their homes do (GetAsyncEntry, AddToLoadingQueue). Comments about the local classes are gone from 0x00A24430, 0x00A24A80 and 0x00A256F0. 0x00A24520, 0x00A25BD0 and 0x00A91640 no longer say that the data has no PDB name.

**Casts.** Four static_casts, named above. The constructor has the const_cast and the static_cast that the header's inline form has.

## 2. Evidence

- The own function of every row was compiled at HEAD and with the kit and compared with Fable.exe: same bytes, same relocation places. Every changed call was read from Fable.exe (target address of the call), not from the text.
- Class tables (`vtgate2.py`), HEAD against kit: no row gets worse; the wrong tables of 0x00A24A80 and 0x00A256F0 are right now, and no wrong one is left.
- Used copies that differ from their home, the same as at HEAD (open work):
  - 0x00A91640: `?erase@?$vector@VC3DVertex2@@V?$allocator@VC3DVertex2@@@std@@@std@@QAEPAVC3DVertex2@@PAV3@0@Z` (home 0x00A96A90, 81 bytes)
  - 0x00A91640: `?_M_insert_overflow@?$vector@VC3DVertex2@@V?$allocator@VC3DVertex2@@@std@@@std@@IAEXPAVC3DVertex2@@ABV3@ABU__false_type@2@I_N@Z` (home 0x00A96B30, 261 bytes)
  - 0x00A91640: `?_M_insert_overflow@?$vector@VC3DVector@@V?$allocator@VC3DVector@@@std@@@std@@IAEXPAVC3DVector@@ABV3@ABU__false_type@2@I_N@Z` (home 0x0066E370, 318 bytes)
  - 0x00A91640: `?_M_fill_insert@?$vector@VC3DVertex2@@V?$allocator@VC3DVertex2@@@std@@@std@@QAEXPAVC3DVertex2@@IABV3@@Z` (home 0x00A97040, 311 bytes)
  - 0x00A91640: `?_M_insert_overflow@?$vector@V?$CCountedPointer@VC3DGroup2@@@@V?$allocator@V?$CCountedPointer@VC3DGroup2@@@@@std@@@std@@IAEXPAV?$CCountedPoi` (home 0x00A97CE0, 318 bytes)
  - 0x00A91640: `?_M_insert_overflow@?$vector@V?$CCountedPointer@VC3DClothPrimitive@@@@V?$allocator@V?$CCountedPointer@VC3DClothPrimitive@@@@@std@@@std@@IAEX` (home 0x00A97AB0, 318 bytes)
  - 0x00A91640: `?resize@?$vector@VC3DVector@@V?$allocator@VC3DVector@@@std@@@std@@QAEXIABVC3DVector@@@Z` (home 0x0075C040, 98 bytes)

## 3. Open work

- 0x00A23BC0 (AllocateMeshID) is not a landed row yet; it can be a thin row on the file of 0x00A24430.
- The PDBs do not say which classes are friends of CMeshDataBank; the friend declaration for C3DMeshLODInfo is read from the call in Fable.exe.

## 4. Checks

- Each row was compiled at HEAD and with the kit; the row's own function is byte-equal in all eight.
- Behaviour tests (`logs/kit_tests.log`): 8 of 8 pass; no test changes.
- Headers: 686 landed rows include one of the two edited headers. Preprocessed text at HEAD and with the kit differs for five of them, the rows of this kit; for the others it is the same.
- Class tables (gate step 6, run ahead on the built objects): all eight rows pass, 0 stop.
- Call targets: 225 references, 0 wrong. Row data: 8 rows, 0 differ.
- Copies of other functions: 0 new ones that differ from their home. 0x00A91640 has seven copies that differ, the same as at HEAD (vector functions of CVertex2, C3DVector, C3DGroup2 and C3DClothPrimitive); this kit changes only a data name there. They stay open work.
- Names against the PDB signatures (`pdb_sig_check.py`): 15 names, 0 with another signature.
- Local classes (`local_models.py`): OK. REVIEW names one new local model, the template `Emit` in the file of 0x00A24430: it is the scaffold described under Class tables, not a model of a retail class.
- Step 6b, run ahead of the gate: 8 row objects, 0 clashes, 0 outside copies that differ. Two pairs clash at HEAD already and stay, because the names are not of this kit: 0x00A24520 with 0x00A281E0 (CCountedPointer<C3DMesh2>::DeleteData) and 0x00A25BD0 with 0x00A25000 (CPhysicsMeshInfo::CMeshData::Sizeof).
- Pre-check with LAND_PRE=1 and step 7b (`logs/precheck.log`): passed. Full gate: passed on 0939c5759c (`logs/land_check.log`), stage sha 2daf206c5c.

## Landing

- Queue subject: land: the mesh loaders stand on the shared mesh classes
- Body: The two functions that start the reading of a mesh use the shared mesh classes instead of local ones, and the constructor of C3DMeshLODInfo stands before them in the same file as an ordinary function. The mesh id counter, the three loading priorities and the mesh data pool have their PDB names in all rows that use them. No function changes.
