# C_HOTNAMES_2: thirty-six rows, animation, lip-sync and mesh data functions called by their real names

Account C link-first kit, built from account B's hand-over (HANDOVER_2026-12-23, kit B_HOTNAMES_2, 35 rows). 0x00A373B0 was added and 0x00A2DEF0 has another text than B's draft; "Changes against B's draft" says why. One header edit, one add-only opt-in. Four parts.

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

# Part 4: CClassFactory (5 rows)

- 0x00A37360 is the destructor, protected in both PDBs (it was public here). Its two callers in Fable.exe, 0x00523440 (the jump at 0x00523535) and 0x00A175A0 (0x00A175B5), bind the protected name at HEAD already.
- 0x00A37AF0 is `std::__destroy_aux` over CClassTypeInfo. 0x00A37360 and 0x00A38080, the deleting destructor, call it. 0x00A38080 is an include row of 0x00A37360 now: the compiler writes it with the destructor. At HEAD it had local models of its own, a second definition of the destructor and of the constructor, and used a copy of 0x00A37AF0 with other bytes.
- 0x00A373B0, the constructor, is an include row of 0x00A37360 too, and its body stands in that file. Both PDBs have the constructor, the destructor and the deleting destructor in lib_class_factory.obj. At HEAD the object of the constructor used a copy of the deleting destructor 0x00A38080 with 30 bytes; the home has 78.
- 0x00A376A0 is called as `std::_List_base<CClass *>::~_List_base()`.
- 0x00523540, the constructor of CThingManager, has a local CClassFactory. That class now declares its four virtual functions as both PDBs have them, and CThingManager its two overrides (name_risk/research/RS3, edit a77aaea4840d). So the file writes no unused copy of the destructor any more (five bytes, under the old public name), and slots 1 to 3 of its class table 0x01245C44 name AddNewClassType 0x00A36F90, OnCreateClass 0x005202F0 and OnDeleteClass 0x005215F0. 0x0052C610, the deleting destructor, includes this file; its own text does not change.

# All parts

**Names.** Members by Ego_r.pdb and FableWin.pdb. No PDB lists the STLport instances; they have the names the shared headers and their callers in the program give. The descriptive line of 0x00A2CFE0 goes, because its name is in both PDBs.

**Home changes.** Strong to pick-any. Homes: 0x00A11210, 0x00A2DAF0, 0x00A32020, 0x00A32170, 0x00A37AF0, 0x00A49C10, 0x00A6F1D0, 0x00A6FB40, 0x00A70280. All are template instances of the shared STLport headers. Landed copies outside the kit: see step 6b below.

**Header.** engine/C3DAnimationInfo.h: FABLE_RETAIL_C3DANIMATIONINFO_BUILD_UNIT, off by default and set by 0x00A26AD0 only, declares IsLoading and BuildSharedAnimation where the class defined them. With it off the preprocessed text is HEAD's.

**Copies.** The kit rows hold no used copy that differs from its home. HEAD had fifteen in ten rows: 0x00429950 (`CBasicString<char>::operator<`), 0x0042AAB3 and 0x00A290E0 in 0x00A2DEF0, 0x00A11210 in 0x00A13650, 0x00A2B970 in 0x00A2E290, 0x00A32170 in 0x00A33510, 0x00A37AF0 in 0x00A38080, 0x00A38080 in 0x00A373B0, 0x00A39460 and 0x009B3100 in 0x00A39610, 0x00A39590, 0x00A39610 and 0x00A39950 in 0x00A39A00, 0x00A3D060 in 0x00A3D380, 0x00A6FB40 in 0x00A71A40.

0x0042AAB3 (`less<CCharString>::operator()`, 41 bytes) is compiled for size and 0x00A2DEF0 for speed. The row takes the switches that stlport/fable_map.h and fable_string.h have for this case, FABLE_RETAIL_STLP_LESS_CCHARSTRING_SIZE_BODY and FABLE_RETAIL_CCHARSTRING_FORCEINLINE_LESS. The copy equals the home then, and the row keeps its bytes. `extern template` was tried first: 665 bytes against 668.

Copies that differ and that nothing uses, all harmless. `emu_valid.py --mut` (account B's emulator: home and copy run on the same memory, then on copies with one deliberate mistake each):

| Rows | Copy | Bytes, copy / home | Result |
|---|---|---|---|
| 0x00A2CFE0 | `_Rb_tree<..CCharString, long..>::clear`, home 0x0043027A | 51 / 41 | same in 60 runs on trees of 0 to 9 nodes, all blocks run, 5 of 6 mistakes found |
| 0x00A2CFE0 | `~_Rb_tree` of that tree, home 0x004302CD | 66 / 23 | same in 60 runs, 8 of 9 mistakes found; `clear` is written out in the copy. The blocks that did not run belong to a tree without a header node, which no constructor leaves |
| 0x00A4AA10, 0x00A4AA70 | `CLipSyncFrameData`'s copy constructor, home 0x00A49C60 | 19 / 103 | same in 62 runs, all blocks run, 2 of 2 mistakes found; the copy calls the vector's copy constructor, which the home has written out |

The mistake that is not found, in both tree functions, reads a neighbour of the node count in the first test. The body then also runs on an empty tree, where it changes nothing. Each of the four copies has a PK_DEBT line (see Debt).

**Copies outside the kit (step 6b).** None that differs: 23 landed objects outside the kit define one of the 28 new names, and all 23 copies are identical to the kit's.

**Test.** All 36 are unchanged and pass (logs/kit_tests.log).

**Proof.** Every row's own function was compiled and compared with Fable.exe: the bytes with the relocation fields masked, and the length. All 36 are equal, and every call and data reference with a known name goes to the address it has in Fable.exe. The builder reads flags from the catalog, so the one CompilerFlags line (0x00A6F1D0) stood in a local commit, never pushed, while the kit was built; it was dropped afterwards. Pre-check and gate ran on the plain branch.

**Forced settings.** 0x00A39A00 and 0x00A39610 have no forced inline, no `noinline` and no `auto_inline` pragma, not even the ones they had at HEAD. The helpers stand there as plain `inline` or template functions with the text of their homes. VC7.1 expands `__copy`, `__copy_ptrs`, `__copy_backward`, `__destroy_aux` and `vector::erase` by itself where retail has them expanded, and keeps the rest as calls. Both rows and all their copies are equal in that form (B's draft had nine forced inlines in the two files).

**Signatures.** pdb_sig_check.py on all new names: one hit, `vector<C3DGeneratorObject>::erase` 0x00A33510. The PDBs have the member of a newer library with iterator classes; Fable.exe has STLport's form with pointers.

**Local models.** 0x00523540 keeps its local classes, as at HEAD (CArray, CBaseClassNonCopyable, CClassFactory, CThing and CWorld among them). One new: 0x00A49C10 declares CLipSyncPhonemeSample, which has no shared header. 0x00A39A00 keeps a local STLport vector, as at HEAD, with the text of its callees' homes now; that adds the tags `__false_type` and `random_access_iterator_tag`. These rows keep local classes that have a shared header, as at HEAD: 0x00A2D650 (CBankStateBlock, CMeshBankStateBlock), 0x00A2EC40 (C3DGeneratorObject, C3DMeshStats, CBankFile, CBankFileAsync, CMeshDataBank), 0x00A39A00 (CArray), 0x00A706B0 (C3DDummyObject, CMatrix3x4) and 0x00A72380 (C3DDummyObject, CMatrix3x4).

**Debt.** Four PK_DEBT.tsv lines, for copies from a shared header that nothing refers to and that a landed row holds with the same bytes and relocations (comdat_cmp IDENTICAL):
- `clear` and `~_Rb_tree` of map<CCharString, long> in 0x00A2CFE0, emitter 0x004304E0.
- `CLipSyncFrameData`'s copy constructor in 0x00A4AA10 and in 0x00A4AA70, emitter 0x00A495F0.

**Used copies that differ.** None. usedcopies.py compared every copy of the 36 objects with its home in Fable.exe, the deleting destructors that only a class table uses included (it follows `??_E`). At FullDecomp-C c82e3b5bb4 the full scan lists used copies that differ in 0x00A13650, 0x00A2DEF0, 0x00A2E290, 0x00A33510, 0x00A37360, 0x00A373B0, 0x00A38080, 0x00A39610, 0x00A39A00, 0x00A3D380 and 0x00A71A40; they are cured here. The link of the kit's objects alone (gate step 7b) gives no double definition; HEAD's objects of the same rows give five lines.

**Left.**
- 0x00A2CFE0: 0x00A2D710 still binds `CLODStateBlock` outside its class. 0x00A33510: 0x00A34DF0 binds it without the allocator. 0x00A376A0: 0x00A37850 binds a stand-in.
- 0x0043020A (`_M_erase` of map<CCharString, long>) and 0x0099EC30 have callers outside the kit under other names.

**Names closed.** 24 moves, as the tracker of the pre-check counts them.
- agree_unverified to agree_std: 0x00A2DAF0, 0x00A6F1D0.
- split_fixable to agree_pdb: 0x00A23F30, 0x00A2B970, 0x00A2CFE0, 0x00A2E290, 0x00A37360.
- split_unknown to agree_pdb: 0x00A71A40.
- split_unknown to agree_std: 0x00A11210, 0x00A290E0, 0x00A2AC30, 0x00A2DC90, 0x00A2DEF0, 0x00A32020, 0x00A32170, 0x00A33D90, 0x00A37AF0, 0x00A39460, 0x00A39610, 0x00A3D060, 0x00A49C10, 0x00A6FB40, 0x00A70280, 0x00A72380.

**LEFT.tsv.** Empty. The old names of 0x00A32020, 0x00A32170 and 0x00A37AF0 stand in no binding table. The text check finds other instances of the same templates in 0x00AD62E0, 0x006FBC50 and 0x006FC620; their compiled objects do not hold the old spellings (RESIDUAL_OK.tsv).

## Changes against B's draft

- 0x00A373B0 is new: the constructor of CClassFactory joins the file of the destructor.
- 0x00A2DEF0: the copy of 0x0042AAB3 is cured (two defines).
- 0x00A39A00 and 0x00A39610: the forced settings are gone. 0x00A2CFE0: an `extern template class _Rb_tree<..>` line that changed nothing is gone. 0x00A11210, 0x00A32170, 0x00A37AF0: "draft, not compiled" is out of the comments.
- 0x00A37360 holds the constructor's body and the define it needs. The other rows and the header have B's text.

**Not checked.** The game was not run.

## Landing

- Queue subject: land: 36 rows call animation, lip-sync and mesh data functions by their real names
- Body: the six heap functions over pair<CCharString, C3DDummyObject>, C3DAnimationInfo::IsLoading, CLODStateBlock's destructor, the lip-sync map's iterator and operator[], and copy, fill and overflow functions of five vectors take their real names, and their callers with them. Constructor, destructor and deleting destructor of CClassFactory stand in one file, as do four functions of C3DAnimationInfo and the mesh bank. No row keeps a used copy that differs from its home. The function of every row equals Fable.exe. One add-only opt-in in engine/C3DAnimationInfo.h, one compiler flag. Built from account B's hand-over.
