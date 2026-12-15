# PLAN3 census CENSUS_LINK: every landed row compiled and linked in address order: LNK2005, non-identical pick-any copies, and which copy the link keeps

This is a census, not a landing kit. It changes nothing in the tree. It answers the coordinator's two questions:
- Which symbols does a whole-tree link define twice strongly (LNK2005)?
- For the symbols with several pick-any definers whose copies are not all identical, which copy does an address-ordered link keep?

That second answer is the input for the next caller-copy rounds. GetDef / GetSubDef symbols stay in the lists but are N2's to fix.

## Method (`scripts/`)
**1. Objects (`fw.py`, `run.sh`, `run2.sh`).** Every landed catalog row of the tree was compiled once, as the grader does: census/drv.py's
`verify_and_land` path, with the row's toolset, catalog flags and census sweep overrides. The output is one object per row.
- At 0cac405827: 55,909 objects. 2,269 thin rows (Option S members and EH funclets that only include another row's source) and
  451 toolchain-library stubs get no object of their own. 0 failures.
- Then a delta to 69940c3a88: 374 rows, being the 68 changed sources plus every includer of the 11 changed headers. 363 were recompiled
  and 11 became thin.
- Result: **55,898 objects at 69940c3a88**.

**2. Pick-any copies (`pickany.py`).**
- Every external symbol defined by two or more objects is grouped by copy. A copy is the comdat_cmp comparison: selection, size, raw
  bytes and relocations with target names, with `?A0x` hashes normalised.
- 43,092 symbols have 2+ pick-any definers. **8,456** of them have copies that are not all identical. In only 6 of those do the copies
  differ by compiler-local `$L` / `$SG` labels alone.
- The kept copy is the first definer in address order, because VC7.1 keeps the first pick-any COMDAT it reads. The definers are listed
  in address order with their copy class (A, B, ...).
- `annotate.py` adds each symbol's home: the landed row whose self it is (a graded self_symbols line, else its full `// Leaf:`). It also
  adds the home's copy class and `home_kept`, which is y when the address-ordered link keeps a copy equal to the home's.
- Result: **1,417** symbols keep a non-home copy, 1,228 keep the home's copy, and 5,811 have no landed home that emits a copy.

**3. Strong / NODUPLICATES multi-definers (`pickany.py`, `.strong` list).**
- **3,602** symbols have a NODUPLICATES or plain-section definer plus another definer. This is the set an address-ordered link must
  report as LNK2005 (or LNK1169).

**4. The link (`link_all.py`, `memscan.py`, `tail_link.py`).**
- One VC7.1 `link.exe /DLL /NOENTRY /FORCE:UNRESOLVED` of all 55,898 objects in address order, through a response file (17:41).
- The link read objects at about 300 per minute and could not finish inside its 7000 s timeout. Its captured output was therefore
  salvaged from the driving python process's memory at 19:33 (`memscan.py`: every LNK2005 line in its anonymous memory, deduplicated),
  and the link was stopped. By then it had read 50,155 objects, up to 0x00D7AE00 (index 50,155 of 55,898). The salvage holds 9,590 distinct LNK2005 lines (object, symbol, first definer) over 2,924 symbols. Every strong-list symbol whose definers all lie before 0x00D7AE00 is among them, and no symbol outside the list appears.
- `tail_link.py` then linked every object from 0x00D7AE00 on, plus every earlier definer of a strong-list symbol that also has a definer
  in that tail (5,744 tail objects + the other definers of the 721 strong-list symbols that reach the tail = 7,821 objects). It wrote its output straight to a file. It ran in 3 minutes and reported 2,798 LNK2005 lines, ending, as any link of this tree does, with LNK1169. `/FORCE:UNRESOLVED` forces unresolved externals, not multiply defined ones, so the LNK2005 lines all come before the fatal stop (`tail_link_log_tail.txt`).
- The LNK2005 list is the union of the two runs.

## Results
**LNK2005: 3,602 symbols, 11,015 lines (object, symbol, first definer), in `lists/LNK2005_0[1-3].tsv`.**
- The `source` column says where each line comes from: 8,217 from the salvaged full link only, 1,425 from the subset (tail) link only, and
  1,373 from both. The overlap is pairs whose definers all lie before the boundary but which share a symbol with a tail definer.
- **The prediction is exact.** The linker reports every one of the 3,602 strong / NODUPLICATES multi-definer symbols, and no LNK2005 symbol
  falls outside that list.
- A line names the object and the first definer only. The linker does not name a second pick-any copy, so 4,271 (symbol, definer) pairs
  of the strong list appear in no line; their definers are in `lists/STRONG_MULTI_0[12].tsv`.
- Shape: 1,860 symbols have only strong / NODUPLICATES definers, and 1,742 mix a strong definer with pick-any copies. 1,909 have 2 definers,
  1,284 have 3 to 5, and 409 have 6 or more. 92 are C (undecorated) symbols. 85 are GetDef / GetSubDef (N2's). Top families are in
  `LNK2005_FAMILIES.txt`: GetSubDef<> 70, CPersistTraits::TransferBinaryIn 16, GetDef<> 15, Transfer<> 10, __uninitialized_copy<> 9.

**Non-identical pick-any copies: 8,456 symbols** (`lists/PICKANY_DIFF_*.tsv`):
- 1,417 keep a non-home copy;
- 1,228 keep the home's copy;
- 5,811 have no landed home copy.

7,114 have 2 copy classes, 975 have 3, 191 have 4, and 176 have 5 or more.

## Ranking of the 1,417 "address-ordered link keeps a non-home copy" symbols, by cause (`CAUSES_NONHOME.tsv`, `CAUSES_RANKING.txt`)
`causes.py` compares the kept copy with the home's copy (sizes, callee names, stand-in markers, flags). The groups follow N2's DIFF_CAUSES.

| group | symbols | causes | main families |
|---|---|---|---|
| **stand-in body** | 686 (1 GetDef/GetSubDef) | callees 674 (same size and bytes, different callee names), standin 12 | 653 are deleting destructors (`??_G`) of script and quest classes, whose kept copy calls a stand-in destructor name. Examples: 58 copies call `??1?$CLevelScriptBase<CQ_SunnyvaleMasterData>`, 12 `<CEmptyData>`, 7 `<CDanyalTestScriptsData>`, while the home calls `??1CScriptBase@@UAE@XZ`. Also 14 std / template members and 12 other members |
| **out-of-line inline body** | 447 (3) | outofline 263 (the kept copy is an out-of-line body where the home's TU inlines callees), inlined 184 (the reverse) | `vector::_M_insert_overflow` 35, `CCountedPointer::DeleteData` 30, `_Rb_tree::_M_create_node` 28, `vector::erase` 15, `map::operator[]` 14, `_Rb_tree::erase` 10, `GetAllThingsInRoughArea<>` 9 |
| **size mode (compile flags)** | 133 (2) | flags 133 (the kept copy's TU compiles /Os or /O2 against the home's other mode) | `vector::erase` 18, `vector::_M_insert_overflow` 14, `vector::resize` 11, `vector::_M_fill_insert` 9, `_Rb_tree::_M_create_node` 4 |
| **anything else** | 151 (11) | codegen 128 (same size, different bytes), letters 20 (the relocation names differ by access / const letters only), vftable 3 | `CCountedPointer::ReleaseData` 14, `GetDef<>` 10, `vector::resize` 9, `vector::push_back` 8, `GetPBestThingInRoughArea<>` 6 |

17 of the 1,417 are GetDef / GetSubDef, which are N2's to fix. They stay in the lists.

## Cross-check with N2 (`N2_JOIN.tsv`)
N2's `PICKANY_HOME_COPIES.tsv` (S2_K002 logs) has 137 DIFFERENT (home, caller) lines over the GetDef / GetSubDef homes. All 137 are
accounted for:
- **76** are pick-any v pick-any. All 76 are in this census's non-identical pick-any list, with different copy classes.
- **61** are N2 selection `2/1`: the caller's copy is NODUPLICATES, an explicit `template<>` specialisation (e.g. 0x005B43A2). They are in
  this census's strong list, the LNK2005 set, not in the pick-any list. That is by design.

In the reverse direction, this census has **7** DIFFERENT (home, caller) pairs for N2's homes that N2's table lacks:
- 0x0042B040 v 0x00607330 and v 0x00869020;
- 0x00430096 v 0x00B26360;
- 0x00410890 v 0x004084B0, 0x00408500, 0x00408550 and 0x004085A0.

Those rows emit a copy without binding the home's address. For example, 0x004084B0's copy comes from a CUserProfileManager inline that
calls GetDef. N2 builds its pairs from census binders, so it cannot see these. That is a coverage gap of the binder method, not a
comparison bug; the coordinator passes them to N2.

## Files
| file | content |
|---|---|
| `lists/LNK2005*.tsv` | the 11,015 LNK2005 lines: symbol, object, already_defined_in, source (salvage / tail / salvage+tail), in_strong_list |
| `lists/PICKANY_DIFF_home_not_kept_01.tsv` | the 1,417 symbols whose kept copy is not the home's |
| `lists/PICKANY_DIFF_home_kept_0[12].tsv` | the 1,228 whose kept copy equals the home's |
| `lists/PICKANY_DIFF_no_home_0[1-5].tsv` | the 5,811 with no landed home copy |
| `lists/STRONG_MULTI_0[12].tsv` | the 3,602 strong / NODUPLICATES multi-definer symbols, with every definer and its kind |
| `CAUSES_NONHOME.tsv`, `CAUSES_RANKING.txt` | the cause of each of the 1,417, and the ranking |
| `N2_JOIN.tsv` | the 137-line join |
| `T3_ADD.tsv` | 9 lines: the 3 Process<list> homes' local list models (header port), the 4 V01 owners' vftable shape debt, and 2 naming items (V01-1 0x00419300, and 0x0087DD70) |
| `LNK2005_FAMILIES.txt`, `tail_link.out.txt`, `tail_link_log_tail.txt` | LNK2005 families; the subset link's object counts and its last lines |
| `scripts/` | fw.py, run.sh / run2.sh, link_all.py, memscan.py, salvage.sh, tail_link.py, lnk_parse.py, pickany.py, annotate.py, causes.py, rank.py, join2.py |

The objects (about 340 MB) are not committed; they are under `$S/names3/flink/obj` until the run folder is cleaned.
