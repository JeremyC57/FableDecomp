# C_ONE_06C: 34 addresses of the thing search, message filters, containers and quest scripts keep one name each

Third part of C_ONE_06. 42 rows with a new text; 42 rows proven by the builder with the owners it adds. 4 shared headers, only added lines, every addition behind a switch that is off by default. No own function changes a byte or a call target. No new row, no new flag for the compiler. No asm, no volatile.

**On top: exceptions, open work and what needs reading**

- **The unused copies in 0x00D408B0** differ from their homes. The coordinator allowed exactly these two (coordination log, 31 December, "One address decided: two unused copies of 0x00D408B0" with its correction). DIFFCOPY_OK.txt and DIFFCOPY_REF.tsv list them; the builder's `--harmless` check accepted both.

  | copy | bytes | home | bytes | difference |
  |---|---|---|---|---|
  | `NScript::CIsThingConscious::~CIsThingConscious` | 73 | 0x00EF7AB0 | 84 | the last store is missing: the table 0x012C2FF4 of `CPredicateBase`, written into the object that is already destroyed |
  | its deleting destructor | 39 | 0x00CDDB10 | 45 | the same store |

  - No code in the object refers to either; the object's own pick-any class table names the deleting destructor. Both homes stand earlier in link_order.txt.
  - logs/emu_conscious.py runs home and copy side by side (logs/emu_conscious.log): 50 runs with 18 of 18 mistakes found, and 350 runs with 8 of 8. All blocks ran.
  - **Left out of the comparison:** the word +0 of the destroyed object, at the end and at the call of operator delete. The home has 0x012C2FF4 there and the copy 0x012C2FE8, in every run; no other byte of the memory differs. The registers that a caller may not rely on and the stack below esp are left out too. The log lists it.
  - No landed object has the 73-byte form. Landed 0x00D9C4A0 has the 39-byte form, with a 14-byte destructor.
- **Not in this part: 0x00675E20 `CCreatureDef::Transfer`, 0x0045228F and engine/CPersistTraits.h.** The harmless-copy check needs the homes 0x00431020 0x00431102 0x0043314A as pick-any. All of them go into the next kit, C_ONE_06D.
- **0x009F9A50 `std::map<long, CCharString>::clear` goes from strong to pick-any, and landed 0x00472896 (not in the kit) has an unused copy with other bytes:** 5 bytes, one jump to the tree's `clear` 0x00453607, where the home has 51. Nothing in 0x00472896 refers to it. The landing head has the line `009f9a50 before 00472896` in link_order_first.tsv, so the home's bytes stay. Landed 0x009F9020 has the identical 51 bytes. Fable.exe has no call, jump or stored address for 0x009F9A50. Step 6b counts this copy: 12 other definers of the new names, 11 identical; the ship dry run prints its line for it and ends with rc 0.
- **0x0046230E is the assignment of the tree, and the wrong second name goes.** reloc_bindings.tsv said that `CHeroAbilityStatWeight::operator=` is 0x0046230E (115 bytes). That operator is a small function that calls 0x0046230E. 0x00675C00 now calls the tree's assignment by its name, and the wrong line is deleted.
  - 0x00461F7C is in the kit for that: it defines the name in an unused copy, and the line cannot go while a landed row outside the kit does. Only a comment of the row changes.
- **OPEN, the unused copies of that small function have two forms.** `map<EHeroTrainableStatType, float>::operator=` and `CHeroAbilityStatWeight::operator=` have 19 bytes each in 0x00675C00 and 18 in 0x00461F7C. Nothing refers to any of them.
  - Fable.exe has the 19-byte form, at 0x00674A00 and 0x00674BC0, two bodies that call 0x0046230E. It has no 18-byte one. The names for these two addresses rest on form, target and order only; they stand in no name table of the kit. Neither has a landed row or a caller.
  - 0x00461F7C cannot take the 19 bytes: six `#pragma optimize` lines at the end of the file ("y" on or off, "s" off, "t" on, all options back, all back and "s" on) change neither a copy nor the row's own 621 bytes (logs/ends_00461f7c.log). These assignments are compiler-generated and follow the state of the function that uses them, as the row itself does.
- **CORRECTION to C_ONE_06A.** Its README says that its copies stand in landed forms; the search behind it had read only about 250 objects. Against all 52,441 objects, 11 unused copies in 7 of its rows have a form that no other landed object has. Nothing refers to them.
  - Cured here: 0x005EEFB7, with `#pragma optimize("y", on)` at the end of the file. The own function stays at 59 bytes, equal.
  - OPEN, not changed, because no `#pragma optimize` at the end of the file cures them without changing more (logs/ends_06A_rows.log):
    - 0x0043F510 0x0043FDC0: `buffer_size` 6 bytes, others 4; `deallocate` 18, others 20. 0x0043F560 0x0043FE80: `buffer_size` only. With the size state the copies have the landed forms, but the own function changes: 33 bytes for 43 in 0x0043F510 and 0x0043F560, which are template instances themselves; 74 for 46 in 0x0043FDC0 and 0x0043FE80.
    - 0x0066E941 0x0066E985: `_M_set` 23 bytes, others 24; `operator[]` 12, others 15. "s" and "y" on change nothing; "y" off brings four other new forms.
- **Three homes go from strong to pick-any on the MAY list,** all compiler-generated (COMPGEN in the type records of Ego_r.pdb and FableWin.pdb), no source line:
  - 0x00A16D50 `CNavQuadTreeMap::CNavQuadTreeMap()`, 28 bytes, and 0x00A16D70 `~CNavQuadTreeMap`, 61 bytes (FableWin.pdb 0x031C5B40 and 0x031C5BB0, functions 9 and 10 of lib_navigator_manager.obj). Both rows include the source of 0x00A17480, which emits them. Landed 0x00A17480 has both copies with the same bytes, and 0x00A155D0 0x00A17110 0x00A17390 have the destructor. In 0x00A17480 the copies came with C_ONE_11 (5e05c9f5a2), so the full object set of 4390cc42b0 does not show them; the object of today's text does. Fable.exe has no call, jump or stored address for either, so there is no caller to change; the descriptive line of 0x00A16D50 goes.
  - 0x00A2D090 `CMeshBankStateBlock::CAnimationStateBlock::~CAnimationStateBlock`, 66 bytes; the copies in landed 0x00A2D650 and 0x00A2D710 are identical.
- **Two more homes go to pick-any as template instances:** 0x007FDB10 `CThingSearchTools::GetAllThingsInRoughArea<...>` (688) and 0x009F9A50. Size and entry alignment of the own function are unchanged in 41 rows (logs/align_leaf_06C.txt); 0x0048CC60 (490 bytes), whose name changes, was compared by hand.
- **OPEN WORK, 34 rows are in MODEL_TESTS.tsv and keep HEAD's test.** These tests pass, but they hold their own copy of the function, so they are not evidence for the row. In 17 of them the object is HEAD's byte for byte apart from symbol names.
- **8 tests run the row's own object.** New: 0x008942C0 0x009F9A50 0x00D1E310 0x00D408B0. In 0x0047ED0A 0x005957D9 0x009E5420 0x009E54E0 the kit changes comments only; their tests are HEAD's.
- **Wrong variants: 17, all 17 fail** (logs/WRONG_VARIANTS.txt), over the four new tests.
- **Seven rows change only in comments that C_ONE_06A left wrong:** 0x004564EB 0x0046C3B9 0x0047ED0A 0x00557D20 0x005957D9 0x009E5420 0x009E54E0.
- **Local model:** 0x006D41F0 keeps its own `CCharString`, now with the names of the PDB; HEAD's row has the same local classes under a namespace. With the `CCharString` of the shared fable_string.h the row does not match (logs/localmodel_006d41f0.log): Fable.exe has 295 bytes, expands the first of three text comparisons and calls `operator==` 0x004115A0 for the other two; the header's existing forms give 287 bytes with three calls, or 307 with three expansions. Open work.
- **Copies without a home: 252** (logs/COPY_NOHOME.tsv). Same bytes found in Fable.exe: 138 (no proof of the name); not found: 27; too short to search: 87. The own function calls none of them.
  - Compared with every landed object (logs/COPY_FULL.tsv, 246 after leaving out names with an unnamed namespace; 52,441 objects, rows changed since that set was built are read from today's head): 120 copies are equal in every landed object that has them; 56 have a form that is landed already, and other landed objects have another form; 70 stand in no other landed object outside the kit, among them the two of 0x00675C00 above.
- **Names without a PDB: 7 lines added or replaced in DESCRIPTIVE.tsv** (0x00451B4B 0x0046230E 0x0048CC60 0x0048D5C0 0x004ABA70 0x004ADCB0 0x009F9A50). All are instances of STLport templates, whose spelling the PDBs, built with another library, cannot hold. No invented name. For 0x0048D5C0 and 0x004ADCB0 the PDBs name the function object `CFillListIfPlayerStart`, and the one source for the address is the caller.
- **3 descriptive lines go, because the new name is in a PDB set:** 0x0048BC70 `CThing::IsSameScriptName` and 0x009825F0 `CAIFilter_NoOtherYellForHelp::operator()` (both PDBs; the second also stands in slot 0 of that class's table 0x01299350), 0x00A16D50 `CNavQuadTreeMap::CNavQuadTreeMap` (FableWin.pdb only).
- **0x007FDB10 is proven, not descriptive:** Ego_r.pdb 0x007F8BE0 and FableWin.pdb 0x0278AA90 hold the name, with another hash for the unnamed namespace. That hash depends on the path of the source file. The Leaf line holds the row's own hash.
- **EXPECTED_MOVES.tsv is changed by script** (logs/expmoves.py), as in C_ONE_06B: the builder's predictor does not read the descriptive names. 24 moves: 17 to agree_pdb, 7 to agree_descriptive. The pre-check measures exactly these 24.

## Controls

Each was taken out once and the row compiled again (logs/controls_06C.log, logs/controls_06C.txt). Sizes are bytes with / without.

- **0x00D408B0:** `inline_depth(1)` round the constructor and destructor of `CIsThingConscious`, between `#ifdef _MSC_VER` lines: Main 292 / 356. FABLE_RETAIL_CPREDICATEBASE_NOVTABLE (existing switch): without it Main has 292 bytes but differs from Fable.exe. FABLE_RETAIL_CSCRIPTTHING_INLINE_DTOR: Main equal with and without; `~CIsThingConscious` 73 / 14.
- **0x009F9A50:** the new header block compiles the tree's `clear` in the size state: that copy has 41 bytes, as its home 0x00453607; 51 without, and four more helper copies appear. The own function is 51 bytes, equal, both ways.
- **0x00D9C2B0 and 0x00F00AE0:** FABLE_RETAIL_CSCRIPTTHING_INLINE_DTOR (existing): 269 / 211 and 194 / 132. 0x00D1E310 uses the same switch in place of its local class; there the plain `inline` form gives the same object.
- **0x007FD580:** FABLE_RETAIL_THINGFILTER_ISNOTLIST_INLINE_POINTER_LIST_CTOR (existing): own function 194 / 192. FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE (existing): own function equal; its copy of `GetAllThingsInRoughArea` 688 / 822, home 688.
- **0x00488B20 and 0x004A0940:** FABLE_RETAIL_STLP_FIND_IF_RANDOM_ACCESS_BODY (existing): 494 and 413 bytes both ways, but without it the call to `__find_if` 0x0048CC60 is another one. FABLE_RETAIL_STLP_FOR_EACH_BODY (existing): own function equal; without it the body of `for_each` is not in the object.
- **Controls that go:** `auto_inline(off)` in 0x00488B20 0x004A0940 0x007FD580; `pointers_to_members` in 0x00D408B0 0x00E4A060 0x00EC46B0 0x00EF29E0 0x00EF3000; the forced expansions in the local classes of 0x006D41F0 0x007FDB10 0x00A16D70 0x00D408B0 0x00D864B0 0x00D9C2B0 0x00E4A060 0x00EC46B0 0x00EF29E0 0x00EF3000 0x00F00AE0.

## Cures tried for the unused copies

Cures tried for 0x00D408B0 0x00EF7AB0: `#pragma optimize` "s" and "y" at the end of the file: 73 bytes; without FABLE_RETAIL_CSCRIPTTHING_INLINE_DTOR, with inline_depth(0) for the destructor, or with the size state round both members: 14 bytes; without FABLE_RETAIL_CPREDICATEBASE_NOVTABLE it has 84 bytes as the home, and then Main differs from Fable.exe.

Cures tried for 0x00D408B0 0x00CDDB10: `#pragma optimize` "s" and "y" at the end of the file, without FABLE_RETAIL_CSCRIPTTHING_INLINE_DTOR, or with inline_depth(0) for the destructor: 39 bytes; size state round both members: 37 bytes; without inline_depth(1): 98 bytes and Main has 356 for 292; without FABLE_RETAIL_CPREDICATEBASE_NOVTABLE: 30 bytes, and Main differs from Fable.exe.

## Shared headers

| header | addition, each behind its own switch |
|---|---|
| engine/CStringParser.h | FABLE_RETAIL_CSTRINGPARSER_READASSYMBOL_DECL: one declaration |
| engine/CThing.h | FABLE_RETAIL_CTHING_ISSAMESCRIPTNAME: one declaration |
| stlport/fable_map.h | FABLE_RETAIL_STLP_TREE_LONG_CCHARSTRING_CLEAR_SIZE_OWNER: `clear()` of the long/CCharString tree in the size state, in the form of the CCharString/long block above it |
| stlport/member_binders.h | FABLE_RETAIL_STLP_CONST_MEM_FUN1_PTR: STLport's `const_mem_fun1_t` and its `mem_fun` |

Header proof by the builder: 36,650 includers read (headers reached over up to three including headers); the text after preprocessing differs in 6, and all 6 are among the 42 proven rows. None is proven only because of that.
**Deeper than the builder's three include levels:** 38,805 rows reach a changed header at any depth by my count, 36,516 within three levels (logs/hdrdeep.py). The builder's own equiv_check.py over the 2,289 others: 0 differ (logs/HDR_DEEP_ROWS.txt). Control: with a marker line at the end of each changed header the same run reports 26 of them, exactly the 26 that open a changed header; the other 2,263 open none (logs/hdrreach.py).

## Checks

Head `59a8f3bb27` (FullDecomp). Build, tests and pre-check ran on it. Stage hash (sha1 over path and sha1 of FILES.tsv): `49516ce1b3c4c7a33bab8e16be734b49a9f1cc81`, 48 files, each equal to its hash.

Result lines as printed (logs/finish.log, logs/precheck.log):

```
strict leaf + headers: 44 / 44 MATCH or RELOCATION_MATCH with PASS
KIT_TESTS C_ONE_06C 42 rows, 0 not PASS
OWNLINK C_ONE_06C: 42 owner objects: new rc=145 LNK2005/LNK1169 lines=3; HEAD rc=145 LNK2005/LNK1169 lines=3; gained 0
strong-definition pre-check: 42 row objects, 126 self hits compiled, 0 clashes, 0 HEAD debt, 0 with a declared definer (judged by the link), 0 identical copies of a NODUPLICATES home fixed next (STRONGDEF.txt)
CALLTARGETS C_ONE_06C: 435 references, 0 BAD, 0 BAD VALUE, 8 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out
SLOT_CHECK OK: 0 generated rows, 0 in class-table slots, 0 with a real or possible name
class tables with the kit's name tables: 16 objects, 0 bad
PKGATE C_ONE_06C PASS
vthead C_ONE_06C: 16 objects, 0 refused
56778 rows read; orphans: 0
KIT_C_ONE_06C_PRECHECK_PASS
```

The 7b line above links one object per row. With one object per unit, as the final link has them (logs/ownlink_unit.sh): `OWNLINK C_ONE_06C: 42 owner objects: new rc=0 LNK2005/LNK1169 lines=0; HEAD rc=145 LNK2005/LNK1169 lines=3; gained 0`.

## Not checked

- The full gate was not run (no DATUM_WITNESSES.tsv in the kit).
- The census was run on HEAD's texts of these rows, for the builder's preparation; not on the kit's texts.
- No test on the own object of the 34 rows above. The game was not run.

## Landing

- Queue subject: `land: thing search, message filters, containers and quest scripts keep one name each`
- Body: `Functions that had several names, or a stand-in, take the name of the PDBs or of the template that they are, and every caller uses it. Rows take more of their classes from the shared headers. No own function changes a byte.`
