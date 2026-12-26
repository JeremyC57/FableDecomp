# C_SURFCACHE_1: the cache entry of a composited surface writes its whole class table, 8 rows

Account C link-first kit, from A's list of wrong and short class tables. No function changes: every row's own bytes are Fable.exe's before and after.

## 1. What changes

8 rows. 2 functions take another name; the others keep theirs and only call by better names. Shared headers: 4 edited, 0 new; see below.

**Own names.** The names are shortened (no `class`, no allocator); the exact spellings are in logs/C_SURFCACHE_1.tsv.

| Row | At HEAD | Kit | Source |
|---|---|---|---|
| 0x009FC380 | `void CResourceBank_Retail::AddResource(CResource *)` | `void CResourceBank::AddResource(CResource &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00B2EE00 | `void * CCompositeSurfaceCache::ScalarDeletingDestructor(unsigned int)` | `void * CCompositeSurfaceCache::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |

**Called names.** Calls and data of the kit's rows that take the name of the address they have in Fable.exe (calls to the rows above not repeated):

| Target | Name | Rows |
|---|---|---|
| 0x0099A2D0 | `CBaseClass::CBaseClass(void)` | 0x009FE380 |
| 0x009FBEC0 | `CResource::CResource(void)` | 0x009FE380 |
| 0x009FBF20 | `void CResource::SetResourceSize(unsigned long)` | 0x009FE380 |
| 0x00B2B910 | `CCompositeSurfaceCache::~CCompositeSurfaceCache(void)` | 0x00B2EE00 |
| 0x0129C880 | `const CManagedTexture::`vftable'` | 0x009FE380 |
| 0x0129C89C | `const CGraphicInfoFrame::CFrameData::`vftable'` | 0x009FE380 |

**Not a plain rename.** The constructor 0x00B2C400 of `CCompositeSurfaceCache` stood on local copies of the resource, vector, frame and texture classes and wrote a class table of one slot where Fable.exe has eleven (0x012A116C). Its deleting destructor 0x00B2EE00, slot 0 of that table, had the made-up name `ScalarDeletingDestructor` and a local class with a function `Dtor`. A call through a missing slot would read the bytes behind the table. The kit has 8 rows.

**Class tables, slots before and after.** The length was read in Fable.exe. "Wrong slots" are the ones whose function has no home under the name in the table, or another home than Fable.exe's.

| Table | Class | Slots in Fable.exe | Slots at HEAD | Wrong slots at HEAD | Slots now | Wrong slots now | Rows |
|---|---|---|---|---|---|---|---|
| 0x0129C848 | `CManagedTextureOwner` | 11 | 11 | 0 | 11 | 0 | 0x009FE380 0x009FFB50 0x00A00600 0x00A00620 0x00B2C400 0x00B2D9F0 0x00B2EE00 |
| 0x0129C880 | `CManagedTexture` | 1 | 1 | 0 | 1 | 0 | 0x009FE380 0x009FFB50 0x00A00600 0x00A00620 0x00B2C400 0x00B2D9F0 0x00B2EE00 |
| 0x0129C89C | `CGraphicInfoFrame::CFrameData` | 11 | - | - | 11 | 0 | 0x009FE380 |
| 0x012A116C | `CCompositeSurfaceCache` | 11 | 1, 11 | 0 | 11 | 0 | 0x009FFB50 0x00A00600 0x00A00620 0x00B2C400 0x00B2D9F0 0x00B2EE00 |

**Renamed homes.** 2 homes change their name. All new names are in the PDBs.

| Row | Name before | Name now |
|---|---|---|
| 0x00B2EE00 | `?ScalarDeletingDestructor@CCompositeSurfaceCache@@QAEPAXI@Z` | `??_GCCompositeSurfaceCache@@UAEPAXI@Z` |
| 0x009FC380 | `?AddResource@CResourceBank_Retail@@QAEXPAVCResource@@@Z` | `?AddResource@CResourceBank@@QAEXAAVCResource@@@Z` |

**Deleting destructors.** 1 home of slot 0 had a made-up name and a hand-written body. The compiler writes this function beside the class table, and the file of another row of the class, mostly the constructor's, emits it now byte for byte as in Fable.exe. So each of these rows is a thin row of that file, without code of its own: 0x00B2EE00. The gate does not ask a HOME_CHANGE line for a deleting destructor.

**Local classes replaced by shared headers.** These rows wrote their own copies of classes that have a shared header, or that more than one row needs.

| Row | Local classes at HEAD that are gone | Local classes that stay |
|---|---|---|
| 0x009FC380 | CResourceBank_Retail CResourceList_Methods | none |
| 0x009FE380 | CBaseNative CFrameMember CGraphicDataBank CGraphicFrameData CGraphicHeader CGraphicInfo CGraphicInfoFrame CManagedTexture CResourceBank CResourceNative | none |
| 0x009FFB50 | CManagedTextureOwner | none |
| 0x00A00600 | CManagedTexture SZeroed | none |
| 0x00B2C400 | CCompositeSurfaceCache CEngineTextureMorph CGraphicFrame CIVCountedPointer CManagedTexture CResource _STLP_alloc_proxy _Vector_base allocator vector | none |
| 0x00B2D9F0 | CCompositeBlendDesc CCompositeSurfaceCache CEngineTextureMorph CManagedTexture | CBankFile CBankFileAsync CEngineSurfaceCompositionManager CGraphicDataBank CGraphicInfo |
| 0x00B2EE00 | CCompositeSurfaceCache | none |

**Edited headers and new switches** (off by default, no change for a row that does not set them):

| Header | Switch | What it does | Rows that set it |
|---|---|---|---|
| engine/CCompositeSurfaceCache.h | FABLE_RETAIL_CCOMPOSITESURFACECACHE_ISMULTIPLETEXTURES | the inline function `IsMultipleTextures` (FableWin.pdb) | 0x00B2D9F0 |
| engine/CGraphicFrame.h | FABLE_RETAIL_CGRAPHICFRAME_UNINITIALISE_DECLARED | `UnInitialise` only declared, so that the object of 0x009FE380 holds no copy of the body beside its homes | 0x009FE380 |
| engine/CManagedTexture.h | FABLE_RETAIL_CMANAGEDTEXTURE_CTOR_INLINE | the constructor 0x00A00600 with its empty body in the class | 0x009FE380 0x00B2D9F0 |
| engine/CManagedTextureOwner.h | FABLE_RETAIL_CMANAGEDTEXTUREOWNER_CTOR_INLINE | the constructor 0x009FFB50 with its empty body in the class | 0x00B2D9F0 |

**One source file.** FableWin.pdb has `UpdateDiskCache` (0x00B2D9F0), the constructor 0x00B2C400, `CManagedTextureOwner::CManagedTextureOwner` (0x009FFB50) and `CManagedTexture::CManagedTexture` (0x00A00600) in engine_surface_composition_manager.obj. The file of 0x00B2D9F0 now holds the constructor 0x00B2C400 before `UpdateDiskCache`, which expands it at 0x00B2DAC4 to 0x00B2DB2C. Its object gives 0x00B2C400, 0x00B2EE00, 0x009FFB50, 0x00A00600 and 0x00A00620 byte for byte and with the relocations of Fable.exe, so these five rows are thin rows of it. They lose their local classes (not a plain rename).

**The two class-body constructors.** `CManagedTexture()` is written in the class: both PDBs mark it as written, FableWin.pdb has it among the functions made on demand (number 333 of its object), and Fable.exe has it expanded in two source files: 0x00B2C446 and 0x00B2DB1E in one, 0x009FE3A2 (`CGraphicDataBank`) in the other. `CManagedTextureOwner()` is marked as compiler-generated in both PDBs; the class has no `Alloc` factory, so its empty body is written in the class.

**Slot 0.** `CManagedTexture::~CManagedTexture` is declared only; 0x00A69E20 stays its row.

**Order with C_SHADERTAB_1.** That kit has landed (b63de6329e) and this kit was built on it. Its rows include engine/CManagedTexture.h and engine/CManagedTextureOwner.h, which change here only behind switches that are off by default.

**0x009FE380 `CGraphicInfoFrame::CFrameData::CFrameData` joins for a copy that differed.** This landed row had its own class `CManagedTexture`, whose constructor stood in the object under the PDB name without being used and was not the function 0x00A00600. The row now takes `CFrameData`, `CManagedTexture`, `CGraphicFrame`, `CResource` and `CGraphicDataBank` from the shared headers (not a plain rename); gone are its classes `CBaseNative`, `CManagedTexture`, `CResourceNative`, `CResourceBank`, `CGraphicDataBank`, `CGraphicHeader`, `CGraphicInfo`, `CGraphicInfoFrame` and `CFrameMember` and the two class tables as arrays. Its object writes the tables 0x0129C89C, 0x0129C880 and 0x0129C848 whole, and the function stays byte-equal.

**0x009FC380 `CResourceBank::AddResource` takes its PDB name.** 0x009FE380 now calls it as `?AddResource@CResourceBank@@QAEXAAVCResource@@@Z`, the name that 0x009C80F0 already uses; the home had the class `CResourceBank_Retail` and a pointer parameter. It is written on engine/CResourceBank.h (not a plain rename), and `CResourceBank_Retail` and `CResourceList_Methods` are gone.

**The call sites that a tool asks to look at.** `callkit.py` has no census entry for 0x009C8340, 0x00A24520 (calls of 0x009FC380), 0x00BAFA00 and 0x00BB0970 (calls of 0x009FE380). Their objects were compiled at HEAD and read: all bind the names of this kit. The four calls of 0x009FE380 at 0x00B7CD68, 0x00B7D3E8, 0x00B7DC57 and 0x00B7DDE3 stand behind the end of the row 0x00B7CAB0 (314 bytes), in a function that has no row yet.

**The deleting destructor of the owner in 0x009FE380.** The row sets the landed switch `FABLE_RETAIL_VT_CMANAGEDTEXTUREOWNER`, which leaves the destructor of `CManagedTextureOwner` to the compiler, as both PDBs mark it. The copy of 0x009FFB80 in its object then calls 0x009FC550 `CResource::~CResource`, as Fable.exe does.

**Tests.** No test changes. Every row's test was run with the new text and passes.

**Comments.** The five thin rows, 0x009FE380 and 0x009FC380 have new head comments.

## 2. Evidence

- The own function of every row was compiled at HEAD and with the kit and compared with Fable.exe: same bytes, same relocation places. Every changed call was read from Fable.exe (target address of the call), not from the text.
- Class tables (`vtgate2.py`), HEAD against kit: no row gets worse; better in 0x00B2C400.
- Slot names against the homes: all 161 slots of the 4 class tables in the objects of the kit were read; the function at each address of Fable.exe has the same name in the table and in its own row (0 others, 0 slots without a row).
- No used copy in the objects of the 9 compiled rows differs from its home, the landed rows that run with the kit included.

## 3. Open work

- Rows outside the kit that still call one of these functions by another name (target: rows): 0x0099A2D0: 0x00404720, 0x00891610, 0x00891D50.
0x00B2D9F0 `UpdateDiskCache` keeps its local models of `CBankFile`, `CBankFileAsync`, `CGraphicDataBank`, `CGraphicInfo` and `CEngineSurfaceCompositionManager`: the shared headers of these classes have no virtual functions yet.

## 4. Checks

- Each row was compiled at HEAD and with the kit; the row's own function is byte-equal to Fable.exe in all 9.
- Behaviour tests (`logs/kit_tests.log`): 9 rows, 0 not passed.
- Class tables (gate step 6, run ahead on the built objects): 9 rows pass, 0 stop.
- Call targets (step 4c): C_SURFCACHE_1: 49 references, 0 BAD, 0 BAD VALUE, 0 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out
- Row data (step 4d): C_SURFCACHE_1: 9 rows read, 0 things compared, 0 rows differ, 0 not read, 0 without an object, 0 library rows left out
- Copies (step 6b, run ahead): 9 row objects, 0 clashes; 7 new self names, 8 identical pick-any copies elsewhere, 0 outside copies that differ.
- Stage files compiled again on the present head and every copy read against Fable.exe: COPIES DIFFERENT, NEW 0; NONAME lines 0.
- Call sites of the renamed homes in Fable.exe (`callkit.py`): C_SURFCACHE_1 renamed homes 4 call sites 66 groups to look at 3
- Local classes (`local_models.py`): 8 sources, 0 new models, OK.
- Access letters against the PDBs (`access.py`): 112 names, 0 wrong.
- Pre-check with all steps (1 to 4, 3d, 5, 4c, 4d, 6b, 6, 7b): passed on this build (`logs/precheck.log`, last line).
- **Selection change (step 7d).** 3 homes, 0x009FFB50, 0x00A00600, 0x00B2EE00, go from strong to pick-any: 1 deleting destructor, 2 with the reason in HOME_CHANGE.tsv (0x009FFB50, 0x00A00600).
- Full gate, all steps, on this stage: GATES_PASS on 2ef6b22279 (`logs/land_check.log`).

## Landing

- Queue subject: land: the cache entry of a composited surface writes its whole class table, 8 rows
- Body: CCompositeSurfaceCache writes all eleven slots of its class table. Its constructor, its deleting destructor and the constructors of the managed texture and its owner come from the source file that Fable.exe builds them in, UpdateDiskCache.
