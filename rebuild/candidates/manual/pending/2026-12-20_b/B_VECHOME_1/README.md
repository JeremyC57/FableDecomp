# B_VECHOME_1: thirteen vector growth functions are bound under one name by every caller

Account B link-first kit (B4). Built with `respell_batch.py prep / build` of FullDecomp (hand row edits; `logs/B_VECHOME_1.tsv`, `logs/HAND.tsv`, `logs/edits.patch`).
Built at 45567bd8e19. Gated at 948e25d848. It needs no other open kit.

Homes: 0x006B7290, 0x008EFD50, 0x009E1870, 0x00A737B0 (strong at HEAD, pick-any here). No landed row outside the kit holds a copy of these four names that differs from the home. 0x0081B220 goes the other way: CSkeletalMorphs::Add is an ordinary member and is strong.

## 1. What changes

**Problem.** These thirteen members of std::vector<T> (ten `_M_insert_overflow`, two `_M_fill_insert`, one `_M_allocate_and_copy`) are in the original link-breaking lists (sr/ORIG_OPEN/OPEN.tsv). Each had more than one name: its own row, its callers or both used a vector or element class of their own. A link then has a name that nothing defines, or a second body under a name of its own. The callers include the shared headers now and all of them bind the one name.

**Names closed: 13.** All callers bind the one spelling, in the sense of OPEN.tsv, and no landed object holds a copy of these names that differs from its home: 0x00673F90, 0x0075BB00, 0x0081CA90, 0x0086CB30, 0x0086CC50, 0x0086E5C0, 0x006B7130, 0x006F2680, 0x008F0450, 0x009E1750, 0x00A72CC0, 0x00A82380, 0x00A82480.

| Home | Member | Element | Changed here |
|---|---|---|---|
| 0x00673F90 | _M_allocate_and_copy | pair<unsigned long, CTextureMorph> | the home; caller 0x006755E0 and its include row 0x00674D80 |
| 0x0075BB00 | _M_fill_insert | C3DVector | the home |
| 0x0081CA90 | _M_insert_overflow | pair<unsigned long, CSkeletalMorphs::CEntry> | caller 0x0081B220; 0x0081D8A0, which held a copy of 219 bytes (home 274) |
| 0x0086CB30 | _M_insert_overflow | pair<unsigned long, CTextureMorph> | caller 0x0086BC10, called by 0x0086BCC0 and 0x0086BD20; 0x0086D6C0, which held a copy of 219 bytes (home 274) |
| 0x0086CC50 | _M_insert_overflow | pair<long, CSkeletalMorph> | the home; callers 0x0086BB60, 0x0086D740 |
| 0x0086E5C0 | _M_fill_insert | CRandomAppearanceMorph::CBodyPartMesh | the home; caller 0x0086BFB0 |
| 0x006B7130 | _M_insert_overflow | CEnvironmentThemePriorityStack | caller 0x006B7290 |
| 0x006F2680 | _M_insert_overflow | CThingCreatureBase* | caller 0x007FDB10 |
| 0x008F0450 | _M_insert_overflow | Coin | caller 0x008EFA00, with ~Coin 0x008EFD50 |
| 0x009E1750 | _M_insert_overflow | CQuickDrawTriInfo | the home; caller 0x009E1870; six callers that held a copy of 248 bytes (home 243): 0x009DB700 0x009DB810 0x009DBAE0 0x009DBD10 0x009DC030 0x009DC2C0 |
| 0x00A72CC0 | _M_insert_overflow | pair<long, C3DMeshVolume> | callers 0x00A734D0, 0x00A737B0 |
| 0x00A82380 | _M_insert_overflow | pair<unsigned __int64, bool> | the home; callers 0x00A79930, 0x00A79A30, 0x00A83770 |
| 0x00A82480 | _M_insert_overflow | pair<unsigned __int64, CANavQuadTreeNode*> | the home; caller 0x00A837E0 |

35 rows. 0x006B7290, 0x007FDB10, 0x008EFA00, 0x008EFD50, 0x0086BCC0 and 0x0086BD20 keep their flags; the other 29 get /Gr (part 2).

**New names of the rows themselves.**

| Row | Name | Source |
|---|---|---|
| 0x0081B220 | CSkeletalMorphs::Add(unsigned long, const CEntry&) | Ego_r.pdb and FableWin.pdb. HEAD: CVectorMap::Insert. The function sorts at once and is called with the class, not with its map |
| 0x009E1870 | vector<CQuickDrawTriInfo>::push_back | Ego_r.pdb and FableWin.pdb |
| 0x006B7290 | CArray<CEnvironmentThemePriorityStack>::push_back | FableWin.pdb only (one PDB) |
| 0x00A737B0 | CVectorMap<long, C3DMeshVolume>::Insert | FableWin.pdb only (one PDB). HEAD: C3DAnimFile::AddKeyedChunk, a label without a source; its descriptive_names line goes. No landed row calls the function |
| 0x00A734D0 | vector<pair<long, C3DMeshVolume> >::push_back | the vector of CPhysicsMesh (Ego_r.pdb); CArray::push_back compiles to a 5-byte jump here, retail has the full body |
| 0x008EFA00 | CTCTavernGameCoinBase::AddNewCoin(const C3DVector&) | Ego_r.pdb; its three callers use it already |

The homes with a changed name keep the function and take the element and the access of the STLport class (protected members, `struct pair`).

**0x008EFD50, ~Coin, is compiler-generated.** The four conditions (EXTRA_RULES, 2026-12-19): the types of Ego_r.pdb and FableWin.pdb flag ~Coin as compiler-generated and ~Mass as declared; the 19 retail bytes destroy the thing pointer at +0x25 and store the table of the base Mass, 0x01288230, and none of Coin's own; the implicit destructor of engine/Coin.h gives these bytes; the name is in FableWin.pdb. The row holds one function that is not retail, DestroyCoin: the class declares no destructor, and the qualified call is what makes the compiler emit it.

**Headers.** Three shared headers get one opt-in each; `logs/HEADERS.patch`. No row outside this kit defines them.

| Header | Opt-in | Users |
|---|---|---|
| engine/CRandomAppearanceMorph.h | FABLE_RETAIL_CRANDOMAPPEARANCEMORPH_ADD: the constructors of CTextureMorph and CSkeletalMorph and the Add members of the PDBs | 0x0086BB60 0x0086BC10 0x0086BCC0 0x0086BD20 |
| engine/CSkeletalMorphs.h | FABLE_RETAIL_CSKELETALMORPHS_ADD: Add | 0x0081B220 |
| engine/CEnvironmentThemePriorityStack.h | FABLE_RETAIL_CENVIRONMENTTHEMEPRIORITYSTACK_COPY_DECL: the copy constructor, declared | 0x006B7290 |

CSkeletalMorphs.h and CEnvironmentThemePriorityStack.h are add-only. CRandomAppearanceMorph.h is not by the letter: CTextureMorph's one line is broken over several to take the guarded constructors. Check: the text of the new header with the blocks of the macro taken out, cut into tokens without comments, is the same token list as HEAD's (728 tokens; the other two headers 133 and 76).

## 2. Compiler flags

29 rows get /Gr (CATALOG_EDITS.tsv, `-` to `/O2 /Oy /W3 /Gr`). Retail passes the first two arguments of STLport's free functions in ecx and edx, which is __fastcall; the shared headers leave it to the flag, HEAD's rows wrote __fastcall into copies of their own. Rows whose own body shows it:

| Row | Call of a __fastcall function | first in ecx | last in edx | The row itself |
|---|---|---|---|---|
| 0x00674D80 | none; it is itself such a function | 0x00674D81 `mov esi,ecx` | 0x00674D83 `sub edx,esi` | matches without /Gr too |
| 0x006755E0 | 0x00675650 of 0x00674FA0 and 4 more | 0x0067564E `mov ecx,ebx` | 0x00675649 `mov edx,[esp+0x18]` | without /Gr 330 bytes, retail 311 |
| 0x0075BB00 | 0x0075BB80 of 0x0066DDF0 and 5 more | 0x0075BB77 `sub ecx,edi` | 0x0075BB7A `mov edx,ebx` | without /Gr 310 bytes, retail 311 |
| 0x0081B220 | 0x0081B282 of 0x0081E0F0 | 0x0081B276 `mov ecx,[esi]` | 0x0081B273 `mov edx,[esi+0x4]` | matches without /Gr too |
| 0x0086BB60 | 0x0086BBF3 of 0x0086DD80 | 0x0086BBE8 `mov ecx,[esi]` | 0x0086BBF0 `mov edx,[esi+0x4]` | matches without /Gr too |
| 0x0086BC10 | 0x0086BC74 of 0x0086DD20 | 0x0086BC68 `mov ecx,[esi]` | 0x0086BC65 `mov edx,[esi+0x4]` | matches without /Gr too |
| 0x0086BFB0 | 0x0086C1D5 of 0x0086DEB0 and 2 more | 0x0086C1D3 `mov ecx,esi` | 0x0086C1D0 `lea edx,[edi+0x8]` | matches without /Gr too |
| 0x0086CC50 | 0x0086CC9B of 0x0086ABF0 and 2 more | 0x0086CC98 `mov ecx,[edi]` | 0x0086CC8F `mov edx,[esp+0x18]` | without /Gr 226 bytes, retail 213 |
| 0x0086E5C0 | 0x0086E656 of 0x0086D870 and 4 more | 0x0086E64D `sub ecx,edi` | 0x0086E650 `mov edx,ebx` | without /Gr 344 bytes, retail 333 |
| 0x009E1750 | 0x009E181D of 0x009E11A0 | 0x009E1813 `mov ecx,[esp+0x14]` | 0x009E1810 `mov edx,[ebx+0x4]` | without /Gr 248 bytes, retail 243 |
| 0x00A79930 | 0x00A79A1A of 0x00A84160 | 0x00A79A0F `mov ecx,[edi]` | 0x00A79A17 `mov edx,[edi+0x4]` | matches without /Gr too |
| 0x00A79A30 | 0x00A79B11 of 0x00A84160 | 0x00A79B06 `mov ecx,[esi]` | 0x00A79B0E `mov edx,[esi+0x4]` | matches without /Gr too |
| 0x00A82380 | 0x00A82451 of 0x00A7E5C0 | 0x00A823C1 `mov ecx,[esp+0x18]` (the position; not written since) | 0x00A82448 `mov edx,[edi+0x4]` | without /Gr 257 bytes, retail 252 |
| 0x00A82480 | 0x00A82551 of 0x00A7E630 | 0x00A824C1 `mov ecx,[esp+0x18]` (the position; not written since) | 0x00A82548 `mov edx,[edi+0x4]` | without /Gr 257 bytes, retail 252 |

These rows have no such call of their own. For them the evidence is only that the rest of the unit is compiled with /Gr and that the emitted copies of the free functions are those of retail with the flag alone:

| Row | Neighbour | The row itself |
|---|---|---|
| 0x00673F90 | its caller 0x006755E0 | without /Gr 60 bytes, retail 86; the call is inlined, and only with the flag |
| 0x0081D8A0 | its callee 0x0081CA90 and 0x0081B220 | matches without /Gr too |
| 0x0086D6C0 | its callee 0x0086CB30 | matches without /Gr too |
| 0x0086D740 | its callee 0x0086CC50 | matches without /Gr too |
| 0x009DB700 | its callee 0x009E1750 | matches without /Gr too |
| 0x009DB810 | its callee 0x009E1750 | matches without /Gr too |
| 0x009DBAE0 | its callee 0x009E1750 | matches without /Gr too |
| 0x009DBD10 | its callee 0x009E1750 | matches without /Gr too |
| 0x009DC030 | its callee 0x009E1750 | matches without /Gr too |
| 0x009DC2C0 | its callee 0x009E1750 | matches without /Gr too |
| 0x009E1870 | its callee 0x009E1750 | matches without /Gr too |
| 0x00A734D0 | its callee 0x00A72CC0 and 0x00A7AF60, landed with /Gr | matches without /Gr too |
| 0x00A737B0 | its callee 0x00A734D0 | matches without /Gr too |
| 0x00A83770 | its callee 0x00A82380 | matches without /Gr too |
| 0x00A837E0 | its callee 0x00A82480 | matches without /Gr too |

What else the flag changes in each object, against the same text compiled without it. Only free functions change their calling convention; the members that call them change with them, everything else is byte-equal.

| Row | Functions in the object | Free functions that become __fastcall | Members whose bytes change with them |
|---|---|---|---|
| 0x00673F90 | 7 | _Construct, __uninitialized_copy | _M_allocate_and_copy |
| 0x00674D80 | 55 | _Construct, _Destroy, __copy_ptrs, __destroy, __destroy_aux, __uninitialized_copy | operator=, _M_allocate_and_copy, copy constructor |
| 0x006755E0 | 55 | _Construct, _Destroy, __copy_ptrs, __destroy, __destroy_aux, __uninitialized_copy | operator=, _M_allocate_and_copy, copy constructor |
| 0x0075BB00 | 25 | _Construct, _Destroy, __copy_backward, __copy_backward_ptrs, __destroy, __destroy_aux, __uninitialized_copy, __uninitialized_fill_n, fill, max, uninitialized_fill_n | _M_fill_insert, _M_insert_overflow |
| 0x0081B220 | 24 | _Construct, _Destroy, __destroy, __destroy_aux, __uninitialized_copy, __uninitialized_fill_n, max | _M_insert_overflow |
| 0x0081D8A0 | 20 | _Construct, _Destroy, __destroy, __destroy_aux, __uninitialized_copy, __uninitialized_fill_n, max | _M_insert_overflow |
| 0x0086BB60 | 25 | _Construct, _Destroy, __destroy, __destroy_aux, __uninitialized_copy, __uninitialized_fill_n, max | _M_insert_overflow |
| 0x0086BC10 | 24 | _Construct, _Destroy, __destroy, __destroy_aux, __uninitialized_copy, __uninitialized_fill_n, max | _M_insert_overflow |
| 0x0086BFB0 | 102 | _Construct, _Destroy, __copy_backward, __copy_backward_ptrs, __destroy, __destroy_aux, __uninitialized_copy, __uninitialized_fill_n, fill, max, uninitialized_fill_n | _M_fill_insert, _M_insert_overflow, copy constructor |
| 0x0086CC50 | 17 | _Construct, _Destroy, __destroy, __destroy_aux, __uninitialized_copy, __uninitialized_fill_n, max | _M_insert_overflow |
| 0x0086D6C0 | 20 | _Construct, _Destroy, __destroy, __destroy_aux, __uninitialized_copy, __uninitialized_fill_n, max | _M_insert_overflow |
| 0x0086D740 | 20 | _Construct, _Destroy, __destroy, __destroy_aux, __uninitialized_copy, __uninitialized_fill_n, max | _M_insert_overflow |
| 0x0086E5C0 | 53 | _Construct, _Destroy, __copy_backward, __copy_backward_ptrs, __destroy, __destroy_aux, __uninitialized_copy, __uninitialized_fill_n, fill, max, uninitialized_fill_n | _M_fill_insert, _M_insert_overflow, copy constructor |
| 0x009DB700 | 27 | _Construct, _Destroy, __destroy, __destroy_aux, __uninitialized_copy, __uninitialized_fill_n, max | _M_insert_overflow |
| 0x009DB810 | 42 | _Construct, _Destroy, __destroy, __destroy_aux, __uninitialized_copy, __uninitialized_fill_n, max | _M_insert_overflow |
| 0x009DBAE0 | 42 | _Construct, _Destroy, __destroy, __destroy_aux, __uninitialized_copy, __uninitialized_fill_n, max | _M_insert_overflow |
| 0x009DBD10 | 43 | _Construct, _Destroy, __destroy, __destroy_aux, __uninitialized_copy, __uninitialized_fill_n, max | _M_insert_overflow |
| 0x009DC030 | 42 | _Construct, _Destroy, __destroy, __destroy_aux, __uninitialized_copy, __uninitialized_fill_n, max | _M_insert_overflow |
| 0x009DC2C0 | 42 | _Construct, _Destroy, __destroy, __destroy_aux, __uninitialized_copy, __uninitialized_fill_n, max | _M_insert_overflow |
| 0x009E1750 | 19 | _Construct, _Destroy, __destroy, __destroy_aux, __uninitialized_copy, __uninitialized_fill_n, max | _M_insert_overflow |
| 0x009E1870 | 20 | _Construct, _Destroy, __destroy, __destroy_aux, __uninitialized_copy, __uninitialized_fill_n, max | _M_insert_overflow |
| 0x00A734D0 | 24 | _Construct, _Destroy, __destroy, __destroy_aux, __uninitialized_copy, __uninitialized_fill_n, max | _M_clear, _M_insert_overflow |
| 0x00A737B0 | 26 | _Construct, _Destroy, __destroy, __destroy_aux, __uninitialized_copy, __uninitialized_fill_n, max | _M_clear, _M_insert_overflow |
| 0x00A79930 | 52 | _Construct, _Destroy, __destroy, __destroy_aux, __uninitialized_copy, __uninitialized_fill_n, max | _M_insert_overflow |
| 0x00A79A30 | 41 | _Construct, _Destroy, __destroy, __destroy_aux, __uninitialized_copy, __uninitialized_fill_n, max | _M_insert_overflow |
| 0x00A82380 | 17 | _Construct, _Destroy, __destroy, __destroy_aux, __uninitialized_copy, __uninitialized_fill_n, max | _M_insert_overflow |
| 0x00A82480 | 17 | _Construct, _Destroy, __destroy, __destroy_aux, __uninitialized_copy, __uninitialized_fill_n, max | _M_insert_overflow |
| 0x00A83770 | 20 | _Construct, _Destroy, __destroy, __destroy_aux, __uninitialized_copy, __uninitialized_fill_n, max | _M_insert_overflow |
| 0x00A837E0 | 20 | _Construct, _Destroy, __destroy, __destroy_aux, __uninitialized_copy, __uninitialized_fill_n, max | _M_insert_overflow |

**Include rows.** The only row that includes one of the 29 files is 0x00674D80 (it includes 0x006755E0), and it is one of the 29, so both are compiled with the same flags. No thin row and no unwind funclet includes any of the others (searched in rebuild/src and rebuild/tests).

## 3. Copies, tests, checks

**Copies that differ from their home (NEQ).** Three of the 35 objects hold such copies, all at HEAD too:

| Row | Copy | Home | State |
|---|---|---|---|
| 0x008EFA00 | CDefPointer<CDefClassBase>::Release | 0x00485033 | same 27 bytes as in HEAD's object |
| 0x008EFA00 | CDefPointer<CDefClassBase>::~CDefPointer | 0x0048550C | same 27 bytes as in HEAD's object |
| 0x00A79930 | CANavQuadTreeNode, scalar deleting destructor | 0x00A19C00 | same 30 bytes as in HEAD's object |
| 0x00A79930, 0x00A79A30 | CNavNavigableLeafNode::~CNavNavigableLeafNode | 0x00A76A80 | same 5 bytes as in HEAD's object |

The two copies in 0x008EFA00 are used by nothing: the only relocation in the object that names either of them is the compiler's frame record in .debug$F. All of them stand under the same name with the same bytes and relocations in HEAD's object, and neither /Gr nor the new text changes them. No row gains a differing copy. The strong bodies that 0x008EFA00 and 0x007FDB10 had of their own for 0x008F0450 and 0x006F2680 go.

**Copies outside the kit.** Fifteen of the names are pick-any here. Landed objects outside the kit hold five copies of them (four objects), and each is equal to its home (`outdiff.py`, step 6b).

**Tests.** The rows with changed text have new tests that link with the row's object, except 0x0086BFB0, 0x007FDB10, 0x008EFA00, 0x008EFD50, 0x00A79930, 0x00A79A30, the six rows 0x009DB700 to 0x009DC2C0 and the include row 0x00674D80, which keep theirs; the pass lines are unchanged. Most of the old ones tested a model of the function written into the test. `logs/kit_tests.log`.

**Left.** 0x0086E3B0, _M_insert_overflow of vector<CBodyPartMesh>, keeps the made-up name of its own row. 0x0086E5C0 binds the STLport name now, as 0x0086E880 does at HEAD; 0x006755A0 and 0x0086E880 hold copies of it that differ (255 and 42 bytes, retail 242), the copies in 0x0086E5C0 and 0x0086BFB0 are equal to each other at 242. That name is not in the original lists. 0x007FDB10 still calls 0x0049C370 under its own vector class; that name belongs to B_CALLTARGETS_2.

**Proof that the leaves are unchanged.** `logs/leafeq.txt`.

**Moves.** EXPECTED_MOVES.tsv.

## Landing

- Queue subject: land: B_VECHOME_1, thirteen vector growth functions are bound under one name by every caller
- Body: 35 rows. The callers of thirteen std::vector growth members include the shared vector and element headers, so the names that nothing defined go; CSkeletalMorphs::Add, CVectorMap<long, C3DMeshVolume>::Insert and three push_back rows take their PDB or STLport names. 29 rows are compiled with /Gr as their unit is; three shared headers get one opt-in each.
