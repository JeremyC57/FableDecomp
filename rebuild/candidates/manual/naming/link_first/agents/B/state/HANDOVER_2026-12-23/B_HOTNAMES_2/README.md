# B_HOTNAMES_2: thirty-five rows, animation, lip-sync and mesh data functions called by their real names

Account B link-first kit (B6; researcher SR30: K3_8). Built at b56242c67a. Gated at __GATED__. One header edit, one opt-in. Four parts.

**Problem.** Nineteen rows stood under stand-in names (`UninitCopy_SElement16_00a11210`, `Cons_val`, `_Destroy_range`, `SortHeap` over an invented pair), and their callers bound others or ran a copy of their own with other bytes. Each has its real name now, and the callers in the kit call it.

# Part 1: heap of named dummy objects (6 rows)

STLport's heap functions over `std::pair<CCharString, C3DDummyObject>` with `CCompareString<C3DDummyObject>`:

| Row | Name now |
|---|---|
| 0x00A6F1D0 | `std::__push_heap` |
| 0x00A6FB40 | `std::__adjust_heap` |
| 0x00A70280 | `std::__pop_heap` |
| 0x00A706B0 | `std::__make_heap` (it had the pair as a class, not a struct) |
| 0x00A71A40 | `std::sort_heap` |
| 0x00A72380 | `std::__partial_sort` |

They call each other by these names, and 0x009E6530 as `CCharString::FastCompare`. 0x00A6F1D0 is compiled with /Gr now, as 0x00A6FB40 and 0x00A71A40 (CATALOG_EDITS.tsv).

# Part 2: mesh bank data (13 rows)

| Row | Name now |
|---|---|
| 0x00A23F30 | `C3DAnimationInfo::IsLoading() const`; it was a member of `C3DAnimationInfo_Methods` |
| 0x00A290E0 | `operator++` of the iterator of map<CCharString, CArray<CMeshDataBank::CLipSyncEntry> > |
| 0x00A2CFE0 | `CMeshBankStateBlock::CLODStateBlock::~CLODStateBlock()` |
| 0x00A2DAF0 | `std::_Construct` of a value of that map |
| 0x00A2E290 | `operator[]` of that map; it had the element as vector<CLipSyncEntry> |
| 0x00A32170 | `std::__copy` over C3DGeneratorObject |

- 0x00A23F30 (IsLoading), 0x00A26830 (BuildSharedAnimation), 0x00A26AA0 (Preload) and 0x00A26AD0 (BuildAnimationInstance) are one file now, the one of 0x00A26AD0, with four strong homes; the other three rows include it. Retail expands the first two in the others. At HEAD each file had its own copy of IsLoading, and 0x00A26AA0 defined BuildSharedAnimation a second time. Ego_r.pdb and FableWin.pdb list all four in one object, lib_mesh_data_bank.obj. 0x00A26AD0 tests SharedAnimation itself: IsLoaded 0x00A23F50 also asks the loading file, which retail does not do here.
- 0x00A2D650, the constructor of CMeshBankStateBlock, declares ~CLODStateBlock; the landed 0x00A2D770 includes its file and does not change.
- 0x00A2DEF0 (`insert_unique` with a hint) stands on the shared headers now (stlport/fable_map.h, fable_string.h, engine/CMeshDataBank.h) instead of local copies of STLport and of the string; it holds a copy of operator++ that equals the home now, and calls `_M_insert` 0x00A2DC90 as the private member it is.
- 0x00A2EC40 and 0x00A33510 (`vector<C3DGeneratorObject>::erase`) call `std::__copy`.

# Part 3: vectors (12 rows)

| Row | Name now |
|---|---|
| 0x00A11210 | `std::__uninitialized_copy` over CPlane; 0x00A13650 (`vector<CPlane>::reserve`) holds an equal copy now |
| 0x00A32020 | `std::__uninitialized_fill_n` over pair<unsigned long, C3DHelperPoint> |
| 0x00A33D90 | `_M_insert_overflow` of the vector of that pair, with its allocator; 0x00A34950 (`CVectorMap::Insert`) calls it |
| 0x00A39460 | `std::copy` over pair<unsigned long, long>*, not const; 0x00A39610 (`_M_range_insert`) calls it |
| 0x00A39610 | name unchanged; 0x00A39A00 (`CArray<pair<unsigned long, long> >::DeallocateUnusedMemory`) calls it over pair*, not const pair*, so it has one name now |
| 0x00A49C10 | `std::__uninitialized_fill_n` over CLipSyncPhonemeSample |

- 0x00A3D380 (`vector<C3DAnimationStateAlpha>::push_back`) calls `_M_insert_overflow` 0x00A3D060 with its allocator and uses the shared headers.
- 0x00A4AA10 and 0x00A4AA70 (copy and fill of CLipSyncFrameData) use engine/CLipSyncFrameData.h and call 0x00A49C60, the copy constructor of vector<CLipSyncPhoneme>, by its name.

# Part 4: CClassFactory (4 rows)

- 0x00A37360 is the destructor, protected in both PDBs (it was public here).
- 0x00A37AF0 is `std::__destroy_aux` over CClassTypeInfo. 0x00A37360 and 0x00A38080, the deleting destructor, call it. 0x00A38080 is an include row of 0x00A37360 now: the compiler writes it with the destructor. At HEAD it had local models of its own, a second definition of the destructor and of the constructor, and used a copy of 0x00A37AF0 with other bytes.
- 0x00A376A0 is called as `std::_List_base<CClass *>::~_List_base()`.
- 0x00523540, the constructor of CThingManager, has a local CClassFactory. That class now declares its four virtual functions as both PDBs have them, and CThingManager its two overrides (name_risk/research/RS3, edit a77aaea4840d). So the file writes no unused copy of the destructor any more (five bytes, under the old public name), and slots 1 to 3 of its class table 0x01245C44 name AddNewClassType 0x00A36F90, OnCreateClass 0x005202F0 and OnDeleteClass 0x005215F0. 0x0052C610, the deleting destructor, includes this file; its own text does not change.

# All parts

**Names.** Members by Ego_r.pdb and FableWin.pdb. No PDB lists the STLport instances; they have the names the shared headers and their callers in the program give. The descriptive line of 0x00A2CFE0 goes, because its name is in both PDBs.

**Home changes.** Strong to pick-any. Homes: 0x00A11210, 0x00A2DAF0, 0x00A32020, 0x00A32170, 0x00A37AF0, 0x00A49C10, 0x00A6F1D0, 0x00A6FB40, 0x00A70280. All are template instances of the shared STLport headers. Every landed copy of their names outside the kit equals its home (OUTDIFF.txt).

**Header.** engine/C3DAnimationInfo.h: FABLE_RETAIL_C3DANIMATIONINFO_BUILD_UNIT, off by default and set by 0x00A26AD0 only, declares IsLoading and BuildSharedAnimation where the class defined them. With it off the preprocessed text is HEAD's.

**Copies.** Used differing copies in the kit rows: fourteen at HEAD in nine rows, one now. Gone are 0x00429950 (`CBasicString<char>::operator<`) in 0x00A2DEF0, 0x00A11210 in 0x00A13650, 0x00A290E0 in 0x00A2DEF0, 0x00A2B970 in 0x00A2E290, 0x00A32170 in 0x00A33510, 0x00A37AF0 in 0x00A38080, 0x00A39460 and 0x009B3100 in 0x00A39610, 0x00A39590, 0x00A39610 and 0x00A39950 in 0x00A39A00, 0x00A3D060 in 0x00A3D380 and 0x00A6FB40 in 0x00A71A40. The one left, 0x0042AAB3 (`less<CCharString>::operator()`, 43 bytes) in 0x00A2DEF0, stands as at HEAD and its home is not turned by the kit: open work, not cured. Cure tried: `extern template` gives DIFFER(665v668).
Outside: 0x00A373B0, the constructor of CClassFactory, uses its own 30-byte copy of the deleting destructor 0x00A38080 (78), as at HEAD. The kit changes neither name nor kind of that home; it was pick-any already. That copy counts as open work: its cure is in the constructor's row, which the kit does not hold. Both behave the same (name_risk/research/RS4/COVERAGE.tsv.gz, every block run in both; DIFFCOPY_OK.txt).

**Test.** All 35 are unchanged and pass.

**Proof.** Every row grades MATCH or RELOCATION_MATCH.

**Local models.** 0x00523540 keeps its local classes, as at HEAD (CArray, CBaseClassNonCopyable, CClassFactory, CThing and CWorld among them). One new: 0x00A49C10 declares CLipSyncPhonemeSample, which has no shared header. 0x00A39A00 keeps a local STLport vector, as at HEAD, with the text of its callees' homes now; that adds the tags `__false_type` and `random_access_iterator_tag`. These rows keep local classes that have a shared header, as at HEAD: 0x00A2D650 (CBankStateBlock, CMeshBankStateBlock), 0x00A2EC40 (C3DGeneratorObject, C3DMeshStats, CBankFile, CBankFileAsync, CMeshDataBank), 0x00A39A00 (CArray), 0x00A706B0 (C3DDummyObject, CMatrix3x4) and 0x00A72380 (C3DDummyObject, CMatrix3x4).

**Debt.** 4 PK_DEBT.tsv lines, for copies from shared headers that nothing refers to and that a landed row holds with the same bytes: 0x00A2CFE0 `?clear@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@J@...` (as 0x004304E0); 0x00A2CFE0 `??1?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@J@std@...` (as 0x004304E0); 0x00A4AA10 `??0CLipSyncFrameData@@QAE@ABV0@@Z` (as 0x00A495F0); 0x00A4AA70 `??0CLipSyncFrameData@@QAE@ABV0@@Z` (as 0x00A495F0).

**Census.** The residual-text census was run for rows without a cache entry at HEAD: 0x0040E350 0x0040E9D0 0x00440BA0 0x00471865 0x00471A4F 0x004936BA 0x004E1C5C 0x0059AEAF 0x005C18C6 0x005C1ECC 0x005C2831 0x0061AD60 0x0069A1A0 0x0069D2B0 0x006C2B10 0x006C8730 0x006DC2E0 0x006EDA80 0x006F40F0 0x006F44E0 0x006FB8A0 0x006FBB30 0x006FBC50 0x006FC620 0x007223D0 0x00738C20 0x00889650 0x009B02E0 0x009E62E0 0x00A175A0 0x00A26C60 0x00A2D810 0x00A33670 0x00A37360 0x00A5ACC0 0x00A6F1D0 0x00A6FB40 0x00A70EE0 0x00A72380 0x00AD9B20 0x00ADC190 0x00AF0D00 0x00AF10E0 0x00B81E60 0x00B84030 0x00B8DA80.

**Left.**
- 0x00A2CFE0: 0x00A2D710 still binds `CLODStateBlock` outside its class. 0x00A33510: 0x00A34DF0 binds it without the allocator. 0x00A376A0: 0x00A37850 binds a stand-in.
- 0x0043020A (`_M_erase` of map<CCharString, long>) and 0x0099EC30 have callers outside the kit under other names.

**Moves.** EXPECTED_MOVES.tsv (24).

## Landing
- Queue subject: `land: 35 rows call animation, lip-sync and mesh data functions by their real names, 24 tracker moves`
- Body: `Link-first (account B, B6, kit B_HOTNAMES_2): nineteen functions take their real names and their callers with them: the six heap functions over pair<CCharString, C3DDummyObject>, C3DAnimationInfo::IsLoading, CLODStateBlock's destructor, the lip-sync map's iterator and operator[], copy, fill and overflow functions of five vectors, and CClassFactory's protected destructor. Nine used differing copies go. One opt-in in engine/C3DAnimationInfo.h.`
