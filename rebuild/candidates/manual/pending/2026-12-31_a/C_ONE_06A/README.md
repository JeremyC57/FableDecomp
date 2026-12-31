# C_ONE_06A: 59 addresses of the persistence, HUD, key redefiner and symbol map code keep one name each

First part of C_ONE_06. 86 rows, of which 0x0045CC04 0x00557960 0x00558B10 0x00558B20 keep HEAD's text (they include, or are included by, a file of the kit); 96 rows proven by the builder with the owners it adds. 5 shared headers. No own function changes a byte or a call target. No new row, no new flag for the compiler. No asm, no volatile.

**On top: open work and what needs reading**

- **What changed against the first hand-back:** 22 rows had new local copies of classes that shared headers define. They take them from the headers now; the ship check's own rule (`local_models.py`) finds no new local class in the kit. 0x006B94E0 and 0x004977D0 changed with them. Names, tables and expected moves are the same as in the first hand-back.
- **OPEN WORK, 61 rows keep HEAD's test** (MODEL_TESTS.tsv). These tests still pass, but they hold their own copy of the function, so they are not evidence for the row. In 37 rows only symbol names change and the object is otherwise HEAD's byte for byte; in 24 rows local classes are replaced and the own function is equal. Inside their model these tests keep the old spellings, among them `s_pSelected` (0x00557EB0 0x00558B30), `DrawGetEnvironmentInfo` (0x0044A2A0 0x00644424), `Xfer_0046c2a4` (0x0046C294), `ReleaseFirstMember_0045cde2` (0x0045CDE2); they go when the tests are written on the row's own object.
- **New tests on the row's own object, 25:** 0x00408820 0x0045228F 0x0045CC04 0x0046C2D2 0x006B94E0 0x006B9530 as before, and 19 more: 0x0043FDC0 0x0043FE80 0x00465852 0x00468F15 0x0046C31C 0x0047A8E0 0x0047C420 0x0047ED0A 0x00485A46 0x00485BF0 0x00485E5C 0x00495890 0x0049F3F0 0x005957D9 0x0066DBB0 0x0066EDA6 0x009E5420 0x009E54E0 0x009E9420. 65 wrong variants (of the row text, or of the template body in the shared header for the five instances 0x0047C420 0x0066EDA6 0x00485A46 0x00485BF0 0x00485E5C), each compiled and linked to its test: all 65 fail (logs/WRONG_VARIANTS.txt). **0x004959E0 and 0x004977D0 keep HEAD's test** although their text changes: only the class of the comparator comes from the header there. The tests of 0x0047ED0A 0x005957D9 and 0x00495890 define small skeletons of `CWideString`, `_Rb_tree` and the comparator, because `/alternatename` does not take the names of function templates (`??$`); the row under test is its own object.
- **OPEN WORK, the comparator:** `NGameComponentHelpers::CCaseInsensitiveStringCompare` stands in engine/NGameComponentHelpers_CCaseInsensitiveStringCompare.h (on the branch since a7cbcfcc91). 14 landed rows outside the kit keep their local copy of it: 0x00496EE0 0x00496FD0 0x00497060 0x00497130 0x00497160 0x00497200 0x004972E0 0x00497310 0x00497350 0x00497500 0x00497570 0x004975E0 0x00497620 0x00497740.
- **0x0045CC79 is the vector's assignment, not one of the two public names that would fit.** `??4CAppearanceModifierGraphics@@` and `??4?$CArray@UCEntry@..` are in the PDBs too. Both are implicit; VC7.1 expands them, and the call that stays is `std::vector<CAppearanceModifierGraphics::CEntry>::operator=`. Agreed by the coordinator.
- **One home goes from strong to pick-any on the MAY list:** 0x00456531 `~CFactionDef`, compiler-generated (COMPGEN in Ego_r.pdb and FableWin.pdb). Its entry alignment goes from 16 to 1. The same happens in 0x004558BF and 0x004564EB (size pragma). None of the three addresses is a multiple of 16. The other 83 rows keep alignment and section size (logs/align.py, all 86 compared).
- **Homes that go to pick-any because they are template instances or deleting destructors now:** 0x0043F510 0x0043F560 0x00455C1D 0x00456515 0x0045CDE2 0x00463F3C 0x0046C2A4 0x0046CA94 0x00485A46 0x0049369B 0x004977D0 0x0066ECE6.
- **OPEN WORK, a double definition that HEAD has too:** `CPersistContext::Transfer<CDefString>` is a strong definition in 0x0045228F and in 0x00675E20 (`CCreatureDef::Transfer`, not in the kit). Making only 0x0045228F pick-any does not end it; both rows have to change together.
- **A double definition of HEAD that ends here:** 0x0066E985 needs the body of `GetAllRegisteredScreens` 0x0066E941 in its own unit (without it 104 bytes for 100). At HEAD both objects define it. Now 0x0066E941 is a thin row (Option S) over the unit of 0x0066E985; the two functions are neighbours in Fable.exe. This was decided after the row list was sent; the list itself did not change. OPTION_S.tsv has 9 lines, 8 for thin rows of HEAD.
- **Copies without a home: 249** (logs/COPY_NOHOME.tsv; 150 in the first hand-back, the templates of the shared headers bring the rest). Same bytes found in Fable.exe: 100 (no proof of the name); not found: 40; too short to search: 109.
  - **13 of them stand with other bytes in at least one HEAD object.** No address in the tables has these names, so there is no home to compare with; which form retail had is not known. From the first hand-back: `allocator<CCharString>::deallocate` in 0x004564EB 0x00456515 0x00456531 (20 bytes) and 0x005F05E5 (22); `_STLP_alloc_proxy<CCharString*>` in 0x005F05E5; `C2DVector(float, float)` in 0x00557960 0x00557EB0; `max<unsigned>` in 0x0066E941 0x0066E985. 0x005F05E5 has to compile its copies with a frame, because its copy of `CVectorMap::LowerBound` has a home with one. New: `make_pair<CWideString, bool>` in 0x0047ED0A 0x005957D9 and `less<CWideString>::operator()` in 0x00485BF0 0x00485E5C differ only from HEAD's objects of these same rows.
  - **4 differing copies of the first build are gone,** each by the place of one pragma; the own functions stay equal: `CDefString::TransferBinaryOut` in 0x0045228F (the size pragma stands below the includes: 15 bytes as in the landed 0x00675E20, 14 before); `allocator<const CBase*>::deallocate` in 0x0049F3F0 (size pragma after the function: 20 bytes as in the landed 0x0066EAB7, 18 before); `_Construct` and `__uninitialized_copy` of `CEntry` in 0x0045CC79 (`optimize("y", on)` after the function: as in the landed 0x0045CD9B). Nothing calls the copy in 0x0049F3F0, and Fable.exe has both of its forms (18 bytes at 667 places, 20 bytes at 186), so this makes the objects agree; it does not prove which form retail had.
- **Names:** 26 lines in DESCRIPTIVE.tsv (25 new, 1 replaced: 0x009E7C00). All are instances of the STLport or CVectorMap / CPersistContext templates, no invented name.
- **EXPECTED_MOVES.tsv is not the builder's file as it came out.** The builder's predictor does not read descriptive_names.tsv or the kit's DESCRIPTIVE.tsv, so it writes agree_std for addresses that the tracker counts as agree_descriptive. That value is changed for 29 addresses by script (logs/expmoves.py; every one has such a line), and 0x00485BF0 is added, which is consistent at HEAD and gets its line in this kit; the pre-check then measured the same moves. FINDINGS.tsv is the builder's and still lists its 6 mismatches; they are answered by this file and by the DESCRIPTIVE line of 0x009E7C00.

## Data names

| address | HEAD's lines in reloc_bindings.tsv | in this kit (TABLE_CHANGES.tsv) |
|---|---|---|
| 0x013B8AC8 | `?g_pSelectedKeyRedefiner@NUISystem@@3PAVCKeyRedefiner@1@A` (7255), `?s_pSelected@CKeyRedefiner@NUISystem@@2PAV12@A` (7257) | both deleted; `?PActiveRedefiner@CKeyRedefiner@NUISystem@@0PAV12@A` added |
| 0x013B864F | `?g_KeyRedefinerFlag@@3EA` (23463 and 27909), `?g_KeyRedefinerFlag@NUISystem@@3EA` (34442) | all deleted; `?GDisableCapsLock@@3_NA` is in the table since 0x00402510 (26642) |

Both names are from Ego_d.pdb; PActiveRedefiner is a static member in the type records of all three PDBs. data_vas.tsv (lines 5123 and 5266, still with the old names) is written from the bindings by build_data_vas.py at the landing and is not in the kit. After the kit the old names stand in no binding, no row text and no header; they stand in that file until it is written, in one comment of 0x00402510 (GFMain, not in the kit), and `s_pSelected` in the two tests named above.

## Hand-written text

- Explicit instantiations from the shared headers: 0x00485A46 0x00485BF0 0x00485E5C (tree members, fable_map.h), 0x0047C420 0x0066EDA6 (`push_back`, fable_containers.h). HEAD writes the bodies out in local classes.
- 0x0043FDC0 0x0043FE80 derive the local `T` of HEAD from `std::_Deque_base` of fable_deque.h, because `_M_destroy_nodes` is protected.
- 0x0046C2D2 0x0047A8E0 0x00495890 are written anew on engine/CObjectFamilyDef.h, engine/CHeroLogBook.h and engine/CFrontendGameComponent.h.
- 0x0066ECE6 is an explicit instantiation of `std::vector<const CBase*>::erase` from stlport/fable_containers.h; HEAD has a local stand-in class there.
- 0x004977D0 calls the global `::__insertion_sort` and `::__introsort_loop`, as at HEAD.
- Members declared without a body, so that the call stays a call: `push_back` in 0x005EEFB7 and 0x009E7C00, `~vector` in 0x005F05E5, `_M_clear` in 0x0045CC79.
- Casts: 0x009E93C0 0x00AA48D0 0x00F3AFC0 call `resize` through a cast to `vector<unsigned char>`; 0x00446B40 0x00446B90 0x00644424 have casts too.
- 0x00440EE0 0x00442310 0x0043FDC0 0x0043FE80 keep own names that are stand-ins at HEAD.

## Controls

- **New in a row, all switches that shared headers already have:**
  Each was taken out once and the row compiled again:
  - 0x0045CC79 STLP_COPY_SIZE_FORCEINLINE: the function 290 bytes, 219 without. STLP_VECTOR_ALLOCATE_COPY_DECL: no function changes, `_M_allocate_and_copy` and `allocate` are not emitted.
  - 0x0045CC79 and 0x0045CD9B STLP_UNINIT_COPY_FORCEINLINE: without it the row does not compile, because the switch also brings in the macro FABLE_FORCEINLINE; its effect on the code was not measured apart.
  - 0x0047C030 FABLE_STLP_OUTOFLINE_UNINIT_COPY and _FILL_N: 270 bytes, 276 and 271 without. STLP_DESTROY_AUX_FASTCALL: `__destroy_aux` 0x0047C800 gets its calling convention.
  - 0x0066E985 STLP_COPY_TRIVIAL_OUTOFLINE and STLP_FILL_N_FASTCALL: the own function does not change; the copies of `erase` (30 bytes, 34 without) and `_M_insert_overflow` (137 bytes, 143 and 139 without) do. 0x0066ECE6 STLP_COPY_TRIVIAL_OUTOFLINE: 30 bytes, 34 without.
  - 0x00BEC8D0 CCHARSTRING_FORCEINLINE_LESS: the copy of `less<CCharString>::operator()` 0x0042AAB3 41 bytes, 16 without. STLP_VECTOR_RESIZE_VALUE_DECL_ONLY: fewer copies, no function changes.
  - 0x004564EB STLP_VECTOR_DTOR_OUTOFLINE, 0x00440EE0 and 0x00442310 STLP_LIST_CLEAR_OUTOFLINE: no function changes; the destructor and `clear` are not emitted, so they add no copy.
  - Declarations that the row needs to compile: CSTATBAR_CHANGETEXT_CTOR_DECL in 0x00440EE0 0x00442310, CPLAYERGUI_DRAW2DTEXT_DECL and CPLAYERMANAGER_GETSPIRITSCORETEXT_DECL in 0x00644424.
  - **Two change nothing in the object** and can go later: STLP_VECTOR_ALLOCATE_COPY_DECL in 0x0045CDE2, STLP_VECTOR_COPY_DECL_ONLY in 0x0047C030.
  - 0x009E5420 and 0x009E54E0 **CVECTORMAP_ADD_FORCEINLINE, a new inline control** (engine/CVectorMap.h, the pattern of the other per-row switches there): the function 182 bytes, 104 without, because `CVectorMap::Add` is then called instead of expanded.
  - 0x00465852 and 0x0046C31C PALETTE_BUILD_PASS30 (`resize(n)` expanded): 141 and 157 bytes, 132 and 145 without. 0x00495890 STLP_SORT_FASTCALL: 323 bytes, 328 without.
  - 0x00485BF0 and 0x00485E5C CWIDESTRING_RELATIONAL_PASS32 (`operator<` called at 0x0099AF70): both 146 bytes, 149 and 153 without; the copy of `less<CWideString>::operator()` 16 bytes, 31 without. 0x00485BF0 STLP_MAP_ORIGINAL_INSERT_BODY: without it there is no body to instantiate.
  - Declaration-only switches, no function changes, fewer copies: STLP_VECTOR_RESIZE_VALUE_DECL_ONLY in 0x00465852 0x00468F15 0x0046C31C 0x0066DBB0 0x009E9420; STLP_VECTOR_OVERFLOW_DECL_ONLY in 0x0047A8E0 0x0047C420 0x00495890 0x0066EDA6 0x009E5420 0x009E54E0; STLP_TREE_INSERT_UNIQUE_DECL_ONLY in 0x0047ED0A 0x005957D9 0x006B94E0 0x006B9530 0x009E5420 0x009E54E0; STLP_TREE_MFIND_DECL in 0x0047ED0A 0x005957D9; STLP_VECTOR_ERASE_RANGE_OUTOFLINE in 0x00495890. STLP_TREE_ERASE_KEY_DECL_ONLY: 0x006B94E0 and 0x006B9530 do not compile without it.
  - The switch for `pair` / `make_pair` in fable_containers.h that I had announced is not needed and not in the kit.
- **`#pragma optimize("y", on)`** after the function in 0x0045CC79 0x0047ED0A 0x005957D9 0x00485BF0 0x00485E5C, as in the landed 0x0066EAB7: VC7.1 compiles the template instances with the state at the end of the unit. Without it 7 to 9 copies per object get a frame (for example `pair<const CWideString, bool>(const pair<CWideString, bool>&)` 30 bytes; its home 0x00485125 has 27). Bare, as in HEAD's rows.
- **`#pragma optimize("s", on)`** is new in 0x004558BF and 0x004564EB; it comes from their thin rows 0x00455C1D 0x00456515 0x00456531, which lose it. It stands bare, without `#ifdef _MSC_VER`, as in 8,215 rows of HEAD.
- **Gone:** `auto_inline`, `noinline` and `optimize("y", off)` in 0x0066E985; `auto_inline` and `noinline` in 0x00BEC8D0; `noinline` in 0x0047C030; the local FORCEINLINE helpers of 0x0045CC79 and 0x0045CD9B; `optimize("s", on)` in 0x0066E941 (thin row now).

## Shared headers

| header | change | includers |
|---|---|---|
| engine/CVectorMap.h | `Add` behind the new switch FABLE_RETAIL_CVECTORMAP_ADD, off by default; nested in it FABLE_RETAIL_CVECTORMAP_ADD_FORCEINLINE, off by default | the first set by 0x009E7C00 0x009E5420 0x009E54E0, the second by the last two |
| engine/CSymbolMap.h | the constructor `CSymbolInfo(const CCharString&, const CCharString&, long)` (FableWin.pdb 0x03093640) behind the new switch FABLE_RETAIL_CSYMBOLMAP_SYMBOLINFO_CTOR, off by default | set by 0x009E5420 0x009E54E0 |
| engine/CHeroLogBook.h | the declaration of `AddObjectiveToQuest` (Ego_r.pdb and FableWin.pdb) behind the new switch FABLE_RETAIL_CHEROLOGBOOK_ADDOBJECTIVETOQUEST, off by default | set by 0x0047A8E0 |
| engine/NUISystem_CKeyRedefiner.h | the global `g_pSelectedKeyRedefiner` becomes the private static member `CKeyRedefiner::PActiveRedefiner` (Ego_d.pdb; in the type records of all three PDBs); one declaration, no switch | the rows of CKeyRedefiner |
| engine/CAppearanceModifierGraphics.h | the declaration of `operator=` behind FABLE_RETAIL_APPEARANCE_MODIFIER_ASSIGN goes out (0x0045CC79 is the vector's); the switch stays, engine/CAppearanceModifierDef.h uses it | 0x0045CC04 is the only row that sets it |

Header proof: the builder read 20,913 includers (headers reached over up to three including headers); the text after preprocessing differs in 20, and all 20 are among the 96 proven rows. Ten rows are proven only because of that: 0x0041D21B 0x00556930 0x00556A40 0x00557000 0x005577A0 0x00557840 0x00557850 0x00557940 0x00558770 0x00558AA0.
**The builder's list stops at three levels; the includes go deeper.** At any depth 21,841 rows reach a changed header by my count (logs/hdrdeep.py), 945 more than within three levels by the same count. I ran the builder's own equiv_check.py over these 945: 0 differ (logs/HDR_DEEP_ROWS.txt).

## Checks

Head `024dc87d237be7cf634d15ff1f6f6861e5a5ba0e` (FullDecomp). Build, tests and pre-check ran on it. Stage hash (sha1 over path and sha1 of FILES.tsv): `3e1abef8ffdd3bfaf194272961a211b75205207a`, 113 files, each equal to its hash. FullDecomp is at `5612e015b1` since; changed between them: docs/journal/2026-11/COORDINATION_LOG.md, rebuild/candidates/manual/COORDINATION_CLAIMS.tsv.

Result lines as printed (logs/finish.log, logs/precheck.log):

- builder: `build: 96 rows proven, 120 renames, 74 leafeq, 33 self respells, 106 table lines, 57 predicted moves (tracker check: 6 mismatches, 0 agree->open (FINDINGS.tsv)), 0 lines left`
- `strict leaf + headers: 98 / 98 MATCH or RELOCATION_MATCH with PASS`
- `KIT_TESTS C_ONE_06A 96 rows, 0 not PASS`
- step 6b: `strong-definition pre-check: 96 row objects, 126 self hits compiled, 0 clashes, 0 HEAD debt, 0 with a declared definer (judged by the link), 0 identical copies of a NODUPLICATES home fixed next (STRONGDEF.txt)`
- step 6b: `new-self check (S2_CST-2): 33 new selves (0 homes define no copy, 0 anonymous-namespace), 3155 candidate objects read (26 landed compiled, 0 not compilable), 13 define the self: 13 identical pick-any copies, 0 T3 pick-any debt, 0 pre-existing outside copies list`
- step 4c: `CALLTARGETS C_ONE_06A: 911 references, 0 BAD, 0 BAD VALUE, 3 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out`
- `class tables with the kit's name tables: 11 objects, 0 bad`; `vthead C_ONE_06A: 11 objects, 0 refused`
- step 7b: `OWNLINK C_ONE_06A: 96 owner objects: new rc=145 LNK2005/LNK1169 lines=16; HEAD rc=145 LNK2005/LNK1169 lines=12; gained 4`
  - **The 4 are the script's, not the kit's:** it links each of the 9 thin rows as its own object beside its unit (it prints that as a note). They are the constructors in 0x004558BF and 0x004564EB and the two functions of 0x0066E985. The gate takes one object per unit on the new side (`onetu` in land_check.sh). `onetu` picks 87 objects here; linked with the same tools (logs/ownlink_unit.sh) they give: `OWNLINK C_ONE_06A: 96 owner objects: new rc=0 LNK2005/LNK1169 lines=0; HEAD rc=145 LNK2005/LNK1169 lines=12; gained 0`. Step 7b of the gate itself was not run.
- ship.sh, dry run, as the last check: exit 0, no STOP, no new local class
- pre-check (LAND_PRE=1): `KIT_C_ONE_06A_PRECHECK_PASS`, 58 moves of 58 expected
- copies of the 43 rows of grade 2 read against their homes (own reader): all hold

**Tracker: 58 addresses move** (EXPECTED_MOVES.tsv): 28 to a PDB name, 30 to a descriptive name (template instances).

**Table files:** CATALOG_EDITS 18 (Module only, no compiler flags), ORACLE_EDITS 25 (names), MANIFEST_RELABEL 23, LABELS 33, DESCRIPTIVE 26, HOME_CHANGE 1 (0x00456531).

## Not checked

- The full gate was not run (no DATUM_WITNESSES.tsv in the kit).
- The census was not run on the kit's texts.
- No test on the own object of the 61 rows above. The game was not run.

## Landing

- Queue subject: `land: persistence, HUD, key redefiner and symbol map functions keep one name each`
- Body: `Functions and two globals that had several names, or a stand-in, take the name of the PDBs or of the template that they are, and every caller uses it. Rows take more of their classes from the shared headers. No own function changes a byte.`
