# sort829 (NFB12) -- account B's acctB_b12b13 line 3: the CRegionConnectionNode sort family on the shared STLport / CVectorMap headers

Serves B's request `acctB_b12b13` line 3 (queue line 14435; B's record `batches/2026-12-08_landing_acctB_b12b13`, NAME_FIXES_00828710.tsv:
0x008298F0 is the STLport sort that CVectorMap::Update calls; it replaces SetGuiBoolValue at binder 0x00829950).
Rows (all A rows; none in UNMATCHED_ROWS.tsv, no T3_PORT_QUEUE line, no lock): 0x008298F0, 0x008296F0, 0x00829950, 0x00829970.
orig/ equals HEAD and the main checkout (rows, tests, headers, tables: $W = main for every file this run reads).
Tests: unchanged (the HEAD behaviour tests are standalone and print the registered PassPattern); no tests/ dir.
No header changed (no HEADERS/): existing macros only. No `// Flags:` change (catalog flags stock for all four).

| address | old self | new self |
|---|---|---|
| 0x008298F0 | ?Sort_SElement12_008298f0@@YIXPAUSElement12@@0USCompare@@@Z | ??$sort@PAU?$pair@JV?$CCountedPointer@VCRegionConnectionNode@@@@@std@@V?$CKeyPairCompareLess@..@@@std@@YIX..@Z |
| 0x008296F0 | ?FinalInsertionSort_SElement12_008296f0@@YIXPAUSElement12@@0USCompare@@@Z | ??$__final_insertion_sort@PAU?$pair@JV?$CCountedPointer@VCRegionConnectionNode@@@@@std@@V?$CKeyPairCompareLess@..@@@std@@YIX..@Z |
| 0x00829950 | ?Sort@CVectorMap_T_12_00829950@@QAEXXZ | ?Sort@?$CVectorMap@JV?$CCountedPointer@VCRegionConnectionNode@@@@V?$CKeyPairCompareLess@..@@@@QAEXXZ |
| 0x00829970 | ?OnInitialActivate@@YIXPAVCTCVillage@@@Z | ?Update@?$CVectorMap@JV?$CCountedPointer@VCRegionConnectionNode@@@@V?$CKeyPairCompareLess@..@@@@QAEXXZ |
Full spellings: SELF_SYMBOLS.tsv / RESULTS.tsv.

## Identity
- Callers (retail rel32 scan, tools/refs.py): 0x008298F0 <- 0x00828BDF (InitialiseGraph 0x00828710, B), 0x0082995E (0x00829950), 0x00829985 (0x00829970);
  0x008297F0 <- 0x008298A9 (own recursion), 0x0082992D (sort); 0x008296F0 <- 0x00829937 (sort). 0x00829950 / 0x00829970 have no caller and
  no absolute reference (unreferenced COMDATs).
- **0x00829950 is Sort, 0x00829970 is Update (correction to B's note; RULINGS_NEEDED R-NFB12-1).** 0x00829950 has no Dirty test
  (`push esi; mov esi,ecx; mov edx,[esi+4]; mov ecx,[esi]; xor eax,eax; mov al,[esi+0Ch]; push eax; call sort; mov byte [esi+0Dh],0`);
  0x00829970 is the same body behind `mov al,[esi+0Dh]; test al,al; je`. FableWin.pdb has both for this instance: ?Sort@?$CVectorMap@J..
  CRegionConnectionNode..@@QAEXXZ 0x027DC7D0 and ?Update@.. 0x027DB9B0; Ego_r.pdb has no CRegionConnectionNode instance (one PDB, used as
  proven, noted; no descriptive line). The pair is byte-identical (but for the call displacement) to the landed NF180 pair 0x00CB77E0 Sort /
  0x00CB7800 Update (CScriptInfo), and uses its recipe verbatim (FABLE_RETAIL_CVECTORMAP_SORT + FABLE_RETAIL_STLP_SORT_FASTCALL).
- 0x008298F0: STLport 4.6 sort (magic divide by 12, __lg loop, depth 2*lg, out-of-line __introsort_loop + __final_insertion_sort, ret 4):
  the NF180 0x00CB7780 recipe (FABLE_RETAIL_STLP_SORT_FASTCALL_BODY + FABLE_RETAIL_STLP_SORT_FINAL_INSERTION_OUTOFLINE). The depth argument
  mangles `H` (int), equal to 0x008297F0's landed leaf.
- 0x008296F0: STLport __final_insertion_sort (threshold 0xC0 = 16 x 12, `push 0` value-type pointer); the header's FINAL_INSERTION_OUTOFLINE
  declaration defined in the row in the _algo.c text (the NF180 0x00CB70E0 body), on the shared headers (no local std::pair / comparator).
- STLport instances are in neither PDB set (FableWin holds the Dinkumware `??$sort@V?$_Vector_iterator@..` at 0x027DF3C0); the repo's STLport
  spelling (EXTRA_RULES 2026-11-20), as NF180. 0x008297F0 / 0x008295E0 / 0x00828D80 already carry their STLport selves.

## Table (TABLE_CHANGES.tsv; every line witnessed by a row of this run)
Deletes (made-up second names; each address then has one spelling, its self):
- `?InsertionSort_008295e0@@YIXPAUSElement12@@0USCompare@@@Z 008295e0` (witness 008296f0)
- `?UnguardedInsertionSortAux_00828d80@@YIXPAUSElement12@@00USCompare@@@Z 00828d80` (witness 008296f0)
- `?FinalInsertionSort_008296f0@@YIXPAUSElement12@@0USCompare@@@Z 008296f0` (witness 008298f0)
- `?IntrosortLoop_008297f0@@YIXPAUSElement12@@00JUSCompare@@@Z 008297f0` (witness 008298f0)
- `?SetGuiBoolValue@@YIXPAXH_N@Z 008298f0` (witness 00829950)
Adds (witness stage derive: self-call pairs with no line, as NF180's `__final_insertion_sort 00cb70e0 00cb7780`): `??$__insertion_sort@.. 008295e0`,
`??$__unguarded_insertion_sort_aux@.. 00828d80` (witness 008296f0), `??$__final_insertion_sort@.. 008296f0` (witness 008298f0).
Not added: `??$sort@.. 008298f0` (B's 0x00828710 already binds it) and `??$__introsort_loop@.. 008297f0` (witness 008297f0): no duplicate pair.
0x00829970's old row called 0x008298F0 as `?InnerActivate_008298f0@@YIXPAUCInner@@PAXE@Z`, which no table line binds (address-suffix name): nothing to delete.

relabel.tsv (headerless): the four rows, plus 0x00828D80 (catalog label `_global::_Copy_impl<CNavigationPosition*,CNavigationPosition*>`, a
propagated label; its self is already the STLport `__unguarded_insertion_sort_aux`): it removes the RELOC_NAME warning 0x008296F0 would
otherwise print. A catalog-only change on a row outside rows.txt; drop that line if the lander prefers.

## Gates (evidence/)
- vland --recheck-landed, $W tables, HEAD and new, strict + non-strict: new RELOCATION_MATCH PASS x4 both (HEAD strict: LEAF_MISMATCH x3).
- After sandbox (mkafter tables, rows at landed paths): RELOCATION_MATCH PASS x4, strict and non-strict, 0 WARN (GRADE_after_*.txt).
- relsym ($W table): 2 UNDEF on 0x008296F0 (`__insertion_sort` / `__unguarded_insertion_sort_aux`): the landed selves of 0x008295E0 / 0x00828D80,
  bound by this run's two add lines (relsym reads $W's table, which lacks them).
- pk_all: no NEQ. NOADDR only (__lg, __unguarded_insertion_sort, vector begin / end). Against the after tables (pk_after_*.tsv) 0x00829970's
  object's Sort COMDAT is EQ at 0x00829950. No ??_G / ??_E gained (no symeq needed).
- ppcheck 4 same; vtgate2 / vtmi OK (new and HEAD); purity genuine x4 (HEAD and new).
- Tracker (TRACKER.txt): 7 moves (EXPECTED_MOVES.tsv). Witness stage: 0 rows with a missing pair, 0 add lines (WITNESS.txt).
- land_check pre: stops only at the claim line (`claim NFB12 is still claimed`); lcrest PASS (no T3 line, lock or claim names a row; results; stale).
