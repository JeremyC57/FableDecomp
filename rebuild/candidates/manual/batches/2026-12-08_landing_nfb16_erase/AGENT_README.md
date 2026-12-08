# run erase (agent NFB16, 2026-12-08): set<long> `_M_erase` 0x004A9CB0 / `~_Rb_tree` 0x004AC140

9 rows, all ACCEPT. 2 self respells, 7 binder ports. No header change (HEADERS/ empty). 7 reloc_bindings deletes, no adds.

## Self respells
| address | was (made-up) | now (STLport, repo spelling) |
|---|---|---|
| 0x004A9CB0 | `?FreeTree_CTreeOwner_004a9cb0@CTreeOwner_004a9cb0@@QAEXPAUSNode@@@Z` | `?_M_erase@?$_Rb_tree@JJU?$_Identity@J@std@@U?$less@J@2@V?$allocator@J@2@@std@@AAEXPAU?$_Rb_tree_node@J@2@@Z` |
| 0x004AC140 | `??1CRetailTree_erase004a9cb0@@QAE@XZ` | `??1?$_Rb_tree@JJU?$_Identity@J@std@@U?$less@J@2@V?$allocator@J@2@@std@@QAE@XZ` |

- No PDB name set (egor / fablewin / egod_carved / egod_pdb) spells `_Rb_tree` (evidence/CCRIMESET.txt), so both take the repo's STLport spelling
  (EXTRA_RULES 2026-11-20); a std:: spelling needs no descriptive_names line (tracks agree_std).
- Access / const-ness from stlport/fable_map.h as compiled: `_M_erase` is private non-const (AAE), `~_Rb_tree` public (QAE). Both pairs are
  already in reloc_bindings (`_M_erase` -> 004a9cb0 witness 00519100; `~_Rb_tree` -> 004ac140 witness 005ad305), so no add lines.
- Rows: `template` explicit instantiations of the shared `stlport/fable_map.h` (no local model). New tests tests/004a9cb0_test.cpp and
  tests/004ac140_test.cpp (STLport set<long>, print `<addr>_TEST PASS`).
- Grades: non-strict and strict RELOCATION_MATCH (HEAD strict: LEAF_MISMATCH). 0x004AC140 shows `WARN STANDIN_LEAF` until relabel.tsv is
  applied (the catalog label still reads CRetailTree_erase004a9cb0::~CRetailTree_erase004a9cb0); label_agrees(new symbol, relabel) = True for both.

## 0x004AC140's second binding `??1CCrimeSet@@QAE@XZ` (witness 0x0065B598): wrong binding, no fold
- `CCrimeSet` is in no PDB name set and not in struct_layouts_egor; Ego_r types `CTCVillage::PlayersCrimes` as `set<long,std::less<long>,std::allocator<long>>`.
- Retail ~CTCVillage 0x0065B654 calls 0x004AC140 directly (the set<long> destructor; same 66 bytes as 0x004AC8A0 / 0x00519F50 / ~CMapDesc 0x00517850).
  There is no separate CCrimeSet function to fold. 0x0065B598 now models the member as `std::set<long>` and calls `~_Rb_tree` by its STLport spelling;
  the CCrimeSet binding is deleted. FOLD_LIST_ADDS: none.

## Binder ports (self unchanged; only the erase / dtor relocation changes)
- 0x0065B598 ~CTCVillage: `std::set<long> PlayersCrimes` (+0x64); `#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY` keeps the /Os TU from emitting
  NEQ /Os pick-any copies of `~_Rb_tree` / `_M_erase`.
- 0x006380C0 NThingMap Clear: `std::set<long> ActiveGameMaps; ActiveGameMaps.clear();` with `FABLE_RETAIL_STLP_TREE_ERASE` (set::clear) and
  `FABLE_RETAIL_STLP_TREE_MERASE_NOINLINE` (without it VC7.1 inlines one recursion level of `_M_erase`: 221 B v retail 188).
- 0x0075FC40 CTCCameraPointScriptedSpline destroy: the +0xC0 tree is `typedef std::set<long> CValidAnimList` (Ego_r ValidAnimList).
- 0x006CF1D0 ~CTCWife: `std::set<long> ThingsSeenThePlayerWear` (+0x98).
- 0x004AD8D0: the +0x2C member is `std::set<long>`.
- 0x004AC8A0 / 0x00519F50: the local tree derives from the STLport `_Rb_tree<long,...>`; their selves stay the made-up `??1CRetailTree_erase004a9cb0@@QAE@XZ`
  (retail copies with no references: FLAGS).
- Opt-in macros used (all existing in stlport/fable_map.h, none added): FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY, FABLE_RETAIL_STLP_TREE_ERASE,
  FABLE_RETAIL_STLP_TREE_MERASE_NOINLINE.

## Gates
- Non-strict: all 9 RELOCATION_MATCH, at HEAD tables and after the tables (evidence/GRADE_after_ns.txt).
- Strict, unchanged from HEAD:
  - HEADER_POLICY: 0x0065B598, 0x006380C0, 0x0075FC40, 0x006CF1D0;
  - LEAF_MISMATCH: 0x004AC8A0, 0x00519F50, 0x004AD8D0.
  - **R-NFB11-3:** these seven are binder-only ports whose strict result is exactly HEAD's, so they land non-strict.
- pk_all, new v HEAD objects (gates.sh): no new NEQ. Every gained `_M_erase` / `~_Rb_tree` copy is EQ at 0x004A9CB0 / 0x004AC140.
  The NEQs that remain are HEAD's own: 0x0065B598 LowerBound 0x0040F020, and 0x006CF1D0's four map<long,long> copies.
- symeq (evidence/SYMEQ.txt): the one gained `??_G` is the set<long> scalar deleting destructor in 0x0075FC40.
  - It is EQ, 86/86 bytes, at retail 0x00519100 (pk_all --addrs).
  - Its symeq hash is identical to the landed row 0x00519100's own object (HEAD source, catalog flags): 3b88bda4e001, 31 instructions.
  - The leaf does not reference it.
- ppcheck: 11 same, 0 DIFF. purity: all genuine, at HEAD and new.
- vtgate2 / vtmi: OK, except 0x0065B598 and 0x006CF1D0, whose BAD output is byte-identical to HEAD's (stand-in slot names in untouched code).
- Tracker (trkrun2): 0x004A9CB0 and 0x004AC140 move split_unknown -> agree_std (EXPECTED_MOVES.tsv). No other moves.
- Witness stage (wit.sh): control reproduced 14/14.
  - derive proposes 1 HAND line (`??1CThingPointerList` 0x004B8940) and 4 SLOT lines (CTCVillage / CTCWife vtables).
  - All five come from code this run does not touch and are present at HEAD, so they are not proposed here (evidence/witness/).
- Post simulation (evidence/POST_SIM.txt): land_check post's pk checks (R524-1, NF532-4, RN564-2) run on the new objects against HEAD's
  pk_head. No hold.
  - The gained copies are all NOADDR, reach n.
  - The leaf-referenced NEQs (0x0065B598 LowerBound; 0x006CF1D0's map<long,long> `_M_erase`) meet all four RN564-2 conditions: same symeq
    hash in HEAD and new, and the symbols are not in the run's tables.
  - The run has no RENAME_MAP.tsv, so post skips the rename-only stage.
- relsym: 3 UNDEF problems, the same 3 at HEAD (evidence/RELSYM_HEAD.txt), all in untouched code.
- land_check pre: screen OK; it stops at "claim NFB16 is still claimed" (the coordinator's).
  - lcrest (holds / results / stale) PASSes with `REL=nf374`.
  - See T3 below.

## T3 (T3_PULL.tsv): a proposal, for the coordinator to decide
- 0x0065B598 is named by T3 line `nf374 0x0065B598 standin_alias port`, which reads "binder 0x0066126B: stand-in class/namespace in the
  binder". With that line, lcrest holds the row; with `REL=nf374` it passes.
- This run does **not** resolve that line. The line looks stale at HEAD, on two sources:
  1. Since NF423, binder 0x0066126B calls `??1CTCVillage@@UAE@XZ`, qualified, on a declaration-only `class CTCVillage`. reloc_bindings has
     `??1CTCVillage@@UAE@XZ 0065b598 0066126b`.
  2. The tracker at `$W` (x/trk_before/rec.json) has 0x0065B598 as agree_pdb, self `??1CTCVillage@@UAE@XZ` (egor, fablewin), n_spellings 1,
     spellings `??1CTCVillage@@UAE@XZ (0066126b,self)`.
- 0x0066126B's own self (`?CTCVillage_ScalarDeletingDestructor@@YIPAXPAXHI@Z`, a free-function stand-in for `??_ECTCVillage@@UAEPAXI@Z`,
  tracker agree_unverified) is a separate issue (FLAGS F-NFB16-6).
- **Fallback, if the line is kept: land the 8-row variant.**
  - Drop 0x0065B598 from rows.txt / RESULTS / rows / orig / head.
  - Drop the `??1CCrimeSet@@QAE@XZ 004ac140 0065b598` delete line (its witness) and empty T3_PULL.tsv.
  - None of the other 8 rows depends on 0x0065B598.
  - Until 0x0065B598 is ported, 0x004AC140 keeps the wrong second name `??1CCrimeSet@@QAE@XZ` in the table (debt).

## reloc_bindings lines this run deletes (TABLE_CHANGES.tsv, all witnessed by run rows)
```
?FreeTree_CTreeOwner_004a9cb0@CTreeOwner_004a9cb0@@QAEXPAUSNode@@@Z	004a9cb0	004a9cb0
?Erase@CRetailTree_erase004a9cb0@@QAEXPAUnode@1@@Z	004a9cb0	004ac140
?EraseFrom@CRetailEntryList_004ad8d0@@QAEXPAUSEntryNode_004ad8d0@@@Z	004a9cb0	004ad8d0
?Erase@CActiveGameMapsSet@NThingMap@@QAEXPAUNode@12@@Z	004a9cb0	006380c0
?Erase@Tree@@QAEXPAUNode@@@Z	004a9cb0	0075fc40
?_M_erase@CLongTree@@QAEXPAUSLongNode@@@Z	004a9cb0	006cf1d0
??1CCrimeSet@@QAE@XZ	004ac140	0065b598
```
Note: 0x004AC8A0 and 0x00519F50 bind the erase only through `?Erase@CRetailTree_erase004a9cb0@@...`, whose table line is witnessed by 0x004AC140.
After the port all three call the STLport spelling, so the delete is safe.

## Not ported (FLAGS.tsv)
- 0x004AB570 / 0x00638E50 (`?Detach_004a9cb0@CTCCarryable@@QAEXI@Z`, unbound).
- 0x00AD9120 (`V?$less` J tree spelling).
- 0x004ADD30 (3-argument local `_Rb_tree@JJU?$less@J@@@@`).
- The other made-up CCrimeSet members:
  - 0x0065CE56, 0x0065C2D0, 0x0065A7A9 and 0x0065C146;
  - the bound `?erase@CCrimeSet@@QAEKABJ@Z` -> 0x00639590 and `?erase@CCrimeSet@@QAEXUSCrimeIterator@@@Z` -> 0x00638D70.
