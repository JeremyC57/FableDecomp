# C_ONE_12D: 33 addresses of the scripts, the camera, the hero menus and the fonts get their one name

Fourth part of C_ONE_12. 73 rows with a text of their own; 75 rows proven by the builder with the rows it adds (0x0059B79A 0x009A0B00 0x009A0B30), and one row, 0x008FC430, staged by agent_tools/CX1/handown.py. Every own function keeps its bytes and call targets. In 23 rows the code sections are HEAD's and only names change (in 0x00CBBEB0 they stand in another order in the object); in the other 50, helper copies change too (in 11 of them only from strong to pick-any). Three shared headers get one switch each, off by default. No new compiler flag, no new row, no asm, no volatile. No home goes from strong to pick-any; copies do: `operator==` in 0x00787F29, GetPFirstThing in 0x0056BE00 and Compare in 14 rows.

**On top: decisions and what needs reading**

- **`CBasicString<char>::operator==` (home 0x004A93C0) and `::Compare` (home 0x00411570) have one form each in every landed object now** (full object set of 4390cc42b0 with the objects of this kit in place). 0x00787F29 emits both pick-any, so steps 6b and 7b read every other definer. 31 rows are in the kit for that; in none of them does another function change, except for one new unreferenced copy (logs/cmp3.txt, logs/forms_12D.txt).
  - `operator==`, 34 bytes, in 15 rows: 8 had 35 bytes with the same behaviour (0x00893570 0x00893690 0x00893730 0x008937D0 0x009F83D0 0x00A09F20 0x00D6CDC0 0x00E245E0). 7 had 55 bytes, the body of CCharString::operator== under the wrong name (0x004B0AA0 0x004B0C80 0x004B0FC0 0x00A37060 0x00CB7AA0 0x00CD4FF0 0x00CD5090); they also get an unreferenced copy of `??8CCharString@@QBE_NABV0@@Z`, 56 bytes, as 135 landed objects outside the kit; 13 other landed objects have other forms of it, as at HEAD. The old forms against the home: logs/emu_equal.txt.
  - `Compare`, pick-any like the home, same 40 bytes, in 14 rows that had it strong: 0x009F83D0 0x00A09F20 0x00E245E0 0x004B8FF0 0x0088B980 0x0088B9E0 0x00A6C5A0 0x00A6C5F0 0x00E36D50 0x00E5E240 0x00EBCF70 0x00EC2520 0x00ED7A40 0x00F088E0.
  - `Compare`, 40 bytes in place of 37, in 0x005A04F7 (and 0x0059B79A, which includes its file), 0x0065A075, 0x005A4CDD and 0x005A5B31. fable_string.h is not changed: the two last rows leave out two of its switches and give the two members their bodies themselves.
  - **Why 40 bytes are right in 0x005A04F7 and 0x0065A075:** the name has one address in Fable.exe, 0x00411570, with 40 bytes of code. The two functions do not call it there. They call `operator==(const char*)` 0x004115A0 (ten places, for example 0x005A0D26 and 0x0065A186, read from the exe: logs/callsite.txt), which has Compare expanded.
  - **Left:** the copies of 0x004115A0 in 0x005A04F7, 0x0059B79A (19 bytes) and 0x0065A075 (22) differ from the home (88) and are called, as at HEAD. LEFT.tsv lists them; 0x005A4CDD shows the cure. Six more rows of the kit (0x00E36D50 0x00E5E240 0x00EBCF70 0x00EC2520 0x00ED7A40 0x00F088E0) have such a copy of 19 or 20 bytes that nothing refers to, also as at HEAD.
- **0x008FC430 changes three data names together with the offset.** It reads the table `UnitSet` at 0x013893AC now (+12, +24, +36) in place of `g_XAxis`, `g_YAxis`, `g_ZAxis`. DATA_ADDEND.tsv has the three pairs (rule R-B2-1); the builder does not support it, so the row is staged by handown.py and gate step 7d proves it. Run by hand here: `LEAFEQ PASS (876 bytes, 24 relocations, map 1 lines)`, nine references compared with their addends (logs/LEAFEQ_008fc430.txt).
  - The address is the same before and after at each of the three places. Evidence for the name: Ego_r.pdb and Ego_d.pdb have `UnitSet` as a file static (S_LDATA32), FableWin.pdb names its initializer in an unnamed namespace.
  - data_vas.tsv is written from the bindings. Its lines for 0x013893B8, 0x013893C4 and 0x013893D0 go with the three bindings; no row text writes one of these addresses as a number.
- **0x0096A7A0 `CAIStateGroup_WhisperRetreat::IsRunnableLeaf` is in the kit because of 0x0056BE00.** Both held a stand-in body of `GetPFirstThing<CThingFilter_HasScriptName, CThing>` (home 0x0056D050). 0x0056BE00 sees the shared body now, so the stand-in left in 0x0096A7A0 stopped step 6b. It takes the shared classes, like its sibling 0x0096C2E0. Own function unchanged; the copies of GetPFirstThing and GetSubDef equal 0x0056D050 and 0x00956590. In the full object set only 0x0056BE00, 0x0096A7A0 and 0x0096C2E0 (changed since) held the 34-byte stand-in.
- **0x00CB8930 `CScriptBase::PostAddScriptedEntities` was not in the plan.** It had a local `CVectorMap` whose `Sort` was the body of `Update`. With the shared header it calls `Update` by its name. Its own 33 bytes and its target `std::sort` 0x00CBDF70 are unchanged.
  - Its copy of `Sort` is 25 bytes, equal to 0x00CBDFF0; its copy of `Update` is 32 bytes, equal to 0x00CBE030: same instructions, same target in both. The old copy called Sort had 32 bytes.
- **`StatToUndo`, `pmouse`, `pyes_no`, `AbilToUndo` at 0x013B8AFC..0x013B8B08.** Ego_r.pdb (section 3, 0x75E8C, 0x75E90, 0x75E94, 0x75E98) and FableWin.pdb (section 4, 0x827A4, 0x827A8, 0x827AC, 0x827B0) have the four records in tc_inventory_experience.obj, four bytes apart in this order, like Fable.exe. Ego_d.pdb has all four names.
  - The PDBs record `pmouse` and `pyes_no` as file-local. Here they are external, because their six users are files of their own (rule of C_ONE_12B; each file says so). No object of the full set (52,441) defines or uses one of the four names today.
  - descriptive_names.tsv: the lines of 0x013B8AFC, 0x013B8B08 and 0x013D2E0C (`PMeshDataBank`) go, because the names are in the PDBs; that of 0x013B8B00 is replaced, with the PDB records as its basis.
- **The pair 0x00CBA750 `std::__pop_heap`, 0x00CBB9D0 `std::sort_heap`.** sort_heap stands letter by letter in FableWin.pdb and Ego_d.pdb. `__pop_heap`, `__adjust_heap`, `__partial_sort` and `__make_heap` of these elements stand in none of the three .pdb files (searched byte by byte). The PDB builds use another library: Ego_d.pdb and FableWin.pdb have its `_Pop_heap`, `_Sort_heap` and `sort` for the same element and the same CKeyPairCompareLess. The element type rests on sort_heap in the PDBs, on the 0x18 bytes of the element and on the landed neighbours 0x00CBD370, 0x00CBB920 and 0x00CBAAB0.
- **`Sort`, `Update` and `Insert` of the two script maps** (0x00CBDFD0 0x00CBDFF0 0x00CBE010 0x00CBE030 0x00CBD5D0) stand letter by letter in FableWin.pdb and Ego_d.pdb, key `_K` and CCharString. 0x00CBA190 `LowerBound`: the PDBs have both forms with another library's iterator class; the landed spelling of 0x00CB9840 is used.
- **0x008FAA80 `DoCreatureEvasion` is public and virtual now (UAE),** as in all three PDBs and in the two derived classes (0x008FCBB0, 0x008FCDD0). Slot 5 of the base class is pure; no class table and no direct call in Fable.exe holds 0x008FAA80 (every dword and every rel32 read). The one caller in the tree, 0x008FA660, calls through the class table.
- **`Compare_00411570` is gone from every table.** 0x00787F29 calls `CBasicString<char>::Compare` 0x00411570, like 0x004A93C0. The one binding (reloc_bindings.tsv) goes by a delete line that the builder does not write (logs/tab12D.py); a search over the bindings of all kit rows found no other line of that kind (logs/stalebind.txt). No object of the full set outside 0x00787F29 has the name. RESIDUAL_OK.tsv has a line for it, written by hand with this evidence: 40 other landed rows have the name in their text only.
  - It stays as text: in the two rows of the clean-up round (declaration and unused `operator==`), in comments, and in tests that define a function of that name for themselves.
- **Tests of rows that the builder joined or that keep their test:** 0x009A0B30's landed test defined the old glyph array and did not compile against the changed 0x009A1090; its one line has the new name now. The model tests of 0x0056E866 and 0x008FADB0 take the new names too. Nothing else in the three changes (staged by logs/stagetest.py).
- **0x013B8A98 is `NUISystem::CList::GPreviousSelected`** in 0x0056BE00 and 0x00625ED0, the name that the landed 0x0054AC90 binds.
- **0x00787F29 reads `CCharString::NullChar` 0x0129AAF4 where HEAD had the text constant `""`.** The address in Fable.exe is the same.
- **The Leaf hashes of 0x007100A0, 0x0085A9C0, 0x00807B70** were empty or old (`?A0x@`). They are the hashes the builder's objects write. The callers 0x0070D580 (0x0070D716), 0x00804020 (0x00804D45), 0x008093D0 (0x008094BE) and 0x00856E50 (0x00856E88) call the same addresses in Fable.exe; the tracker is not changed.
  - The binding of 0x0085A9C0 had the empty hash as well, so the tracker could not join it: a delete and an add line give it the row's hash (logs/tab12D.py).
- **0x00EBCF70, class table of `CScriptGameResourceObjectMovieBase`:** vtgate2 says BAD for slot 0 (the copy of the deleting destructor differs from Fable.exe). HEAD's object gives the same verdict line for line, which the gate accepts (vthead: 0 refused); this kit does not touch it. It is the "1 bad" below.
- **For the clean-up round:** 0x0051F070 and 0x0051FBA0 keep an unused `operator==`; they are not in this kit.

**Shared headers, additions only, all off by default:** the builder read 72 includers; the text after preprocessing differs in 10 rows, all of them in the kit and proven, and in 0x008FC430 (staged by hand). No row lies deeper than the builder's three include levels (67 rows at any depth, 67 within three; logs/HEADERS_DEEP.txt).

- engine/NCameraModes_CPhysicsForceModelBase.h `FABLE_RETAIL_CPHYSICSFORCEMODELBASE_UNITSET_ANONYMOUS`
- engine/CQ_MinionCampScript.h `FABLE_RETAIL_CQ_MINIONCAMPSCRIPT_CFADEINSUMMONER`
- engine/CAIStateGroup_WhisperRetreat.h `FABLE_RETAIL_CAISTATEGROUP_WHISPERRETREAT_ISRUNNABLELEAF`

**New inline controls (14 rows, each between `#ifdef _MSC_VER` and `#endif`), with the sizes measured with and without.** Only the `noinline` rows need them for their own function.

| Row | Control | Copies: with / without |
|---|---|---|
| 0x0056BE00 | `optimize("s")` around three template members written out as specialisations | vector::erase 30 / 58 (home 0x00485AA7), vector::clear 11 / 41 (0x00485D25), _List_base::clear 39 / 47 (0x004855A3) |
| 0x00625ED0 | `optimize("s")` at the end of the file | the same three (30 / 58, 11 / 41, 39 / 47); also map::clear 5 / 51, __copy_ptrs 18 / 40, ~CDefPointer and its Release 24 / 27, _Unchecked_test 33 / 37, _S_maskbit 13 / 15, deallocate 20 / 18, GetTC 70 / 112 and 72 / 70 |
| 0x00787F29 | `optimize("")` at the end of the file | operator== of CBasicString 34 / 33 (0x004A93C0), Compare 40 / 37 (0x00411570), CCharString::operator== 56 / 113, allocator::deallocate 18 / 20 |
| 0x00E245E0 0x00E36D50 0x00E5E240 0x00EBCF70 0x00EC2520 0x00ED7A40 0x00F088E0 | `__declspec(noinline)` on the template `Compare`, in place of `auto_inline(off)` / `(on)`, which does not hold there; Fable.exe does not expand it | own functions 372 / 489, 1471 / 1431, 261 / 429, 5572 / 5448, 778 / 1200, 546 / 613, 325 / 500 |
| 0x005A04F7 0x0065A075 0x005A4CDD 0x005A5B31 | `optimize("ty")` around the inline specialisation of `Compare` (in the two last rows also around `operator==(const char*)`, which fable_string.h had that way) | Compare 40 / 37 |

0x0056BE00 also needs the visible body of GetPFirstThing: without it two stack words of the function lie elsewhere.

## Tests

22 rows have a new test, 4 landed tests change only names (0x00AEAAB0 0x009A0B30 0x0056E866 0x008FADB0). All 76 pass (logs/kit_tests.log).

- 18 run on the row's own object: 0x0056BE00 0x00625ED0 0x00787F29 0x0096A7A0 0x00CB7B00 0x00CB7B60 0x00CB8930 0x00CB8960 0x00CB9FA0 0x00CBA190 0x00CBB9D0 0x00CBD5D0 0x00CBDEF0 0x00CBDFD0 0x00CBDFF0 0x00CBE010 0x00CBE030 0x00D9FD80.
- 4 include the source of the row, as the landed tests of 0x005AF64E and 0x00869020 do: 0x008FAA80 0x008FAF70 0x008FC050 0x008FC430. They read a table of an unnamed namespace, whose symbol changes with the path.
- **Wrong variants: 65 variants over 23 rows (the 22 and 0x00AEAAB0), each compiles, runs and fails** (logs/WRONG_VARIANTS.txt).
- **OPEN WORK: 50 rows are in MODEL_TESTS.tsv.** Their tests hold a copy of the function of their own and are not evidence for the row. In 20 of them only names change against HEAD; in the other 30 only the copy of `operator==` or `Compare` changes.
- 0x0059B79A and 0x009A0B00, joined by the builder, keep HEAD's tests unchanged.

## Copies without a home

178 unused copies in 24 of the new objects have no landed home (logs/COPY_NOHOME.tsv). No object calls one of them.

- 80 were found in Fable.exe, 4 more with only 4 fixed bytes, 70 are too short to search, 24 are not there.
- In the full object set of 4390cc42b0 (52,441 objects, logs/COPY_FULL.tsv) 102 equal every other copy, 45 equal a landed form while others differ, 27 have no other copy.
- **4 are forms no landed object has,** all in 0x00625ED0: `GetTC<CTCInventory>` 70 and 72 bytes and `GetTC<CTCQuestCompletionUI>` 70 and 73 bytes (landed: 73 and 112, 70 and 75, 73 and 112, and another form of 73). The cause is the size region at the end of the file together with the bitset test that the header keeps as speed code. They are not called and have no home.

## How the callers were found

All references in the code of Fable.exe to the addresses of C_ONE_12, and for unused copies the symbol tables of the full object set, newer objects where compiled (logs/oldall.py).

## Moves

EXPECTED_MOVES.tsv is changed by script (logs/expmoves.py), as in C_ONE_12B. 36 lines: 17 to agree_descriptive, 15 to agree_pdb, 1 to agree_std; 3 addresses (0x013893B8, 0x013893C4, 0x013893D0) leave the record, because nothing binds them any more. The pre-check measures exactly these 36.

## Checks

Head `0c22c97149` (FullDecomp). Build, tests and pre-check ran on it. Stage hash (sha1 over path and sha1 of FILES.tsv): `436f1077c8598940b3ddb4b7007eb3977ac30424`, 100 files, each equal to its hash.

Result lines as printed (logs/finish.log, logs/precheck.log):

```
KIT_TESTS C_ONE_12D 76 rows, 0 not PASS
OWNLINK C_ONE_12D: 76 owner objects: new rc=145 LNK2005/LNK1169 lines=11; HEAD rc=145 LNK2005/LNK1169 lines=31; gained 0
strong-definition pre-check: 76 row objects, 437 self hits compiled, 0 clashes, 2 HEAD debt, 0 with a declared definer (judged by the link), 0 identical copies of a NODUPLICATES home fixed next (STRONGDEF.txt)
CALLTARGETS C_ONE_12D: 2358 references, 0 BAD, 0 BAD VALUE, 0 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out
SLOT_CHECK OK: 0 generated rows, 0 in class-table slots, 0 with a real or possible name
class tables with the kit's name tables: 8 objects, 1 bad
PKGATE C_ONE_12D PASS
vthead C_ONE_12D: 8 objects, 0 refused
56778 rows read; orphans: 0
KIT_C_ONE_12D_PRECHECK_PASS
```

Strict step (logs/strict_leaf.log): `strict leaf + headers: 76 / 76 MATCH or RELOCATION_MATCH with PASS`. This is a second run. The first, inside finish.sh (logs/finish.log), said `strict leaf + headers: 75 / 76 MATCH or RELOCATION_MATCH with PASS`: the tree held HEAD's test of 0x009A0B30 instead of the kit's, which does not compile against the new name. The second run had the kit's files in the tree, each compared with the stage. 43 of the 76 rows had local classes at HEAD already (HDR_AS_HEAD.txt); for them the header rule only warns.

The gate links one object per unit (`onetu` in land_check.sh). Measured in that form (logs/ownlink_unit.sh): `OWNLINK C_ONE_12D: 76 owner objects: new rc=0 LNK2005/LNK1169 lines=0; HEAD rc=145 LNK2005/LNK1169 lines=31; gained 0`. The 7b line of finish.log links one object per row. The gate itself was not run.

6b, read with the texts of this kit in the tree (logs/newself_scan.log):

```
strong-definition pre-check: 76 row objects, 437 self hits compiled, 0 clashes, 2 HEAD debt, 0 with a declared definer (judged by the link), 0 identical copies of a NODUPLICATES home fixed next (STRONGDEF.txt)
selection-change check (tools02g): 16 symbols an owner now emits pick-any instead of NODUPLICATES, read with the new selves
new-self check (S2_CST-2): 32 new selves (0 homes define no copy, 0 anonymous-namespace), 5439 candidate objects read (3039 landed compiled, 0 not compilable), 3296 define the self: 3296 identical pick-any copies, 0 T3 pick-any debt, 0 pre-existing outside copies listed (OUTSIDE_COPIES.txt)
```

## Not checked

- The full gate was not run (no DATUM_WITNESSES.tsv in the kit).
- The census was not run on the kit's texts, only on HEAD's texts of these rows.
- No test on the own object of the rows in MODEL_TESTS.tsv. The game was not run.
- The full object set is from 4390cc42b0, older than this head.

## Landing

- Queue subject: `land: 33 addresses of the scripts, the camera, the hero menus and the fonts get their one name`
- Body: `The undo values of the experience menu, the unit vectors of the camera physics, the glyph table, the script maps with their sort and heap functions and the fade of the summoner take the names the PDBs record, and every caller uses them. No own function changes a byte.`
