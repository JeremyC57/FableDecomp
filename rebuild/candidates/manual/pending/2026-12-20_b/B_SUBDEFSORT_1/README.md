# B_SUBDEFSORT_1: the sub-def info map's __partial_sort 0x009B6AD0 and __introsort_loop 0x009B7DD0 move onto the shared STLport header; __partial_sort binds sort_heap 0x009B5AF0

REVIEW: binder ports of row-local class models (0x009B6AD0, 0x009B7DD0) and a self respell of an agree_std row (0x009B3C00 __make_heap
template-argument order).

Account B link-first kit (B3, group 2: 0x009B5AF0 split_fixable; family rows carried). Built with `respell_batch.py prep / build --headers`
(hand row edits; `logs/B_SUBDEFSORT_1.tsv`, `logs/HAND.tsv`, `logs/edits.patch`). Built at 45f5555801. Gated at 98e7f8020a: `KIT_B_SUBDEFSORT_1_GATES_PASS` (`logs/land_check.log`; FILES.tsv stale 0).

**Problem.** sort_heap 0x009B5AF0 carries its FableWin.pdb spelling
`??$sort_heap@PAU?$pair@KVCSubDefInfo@CDefClassBase@@@std@@V?$CKeyPairCompareLess@KVCSubDefInfo@CDefClassBase@@@@@std@@...` (FableWin
0x03078D00), but its only caller, __partial_sort 0x009B6AD0 (call 0x009B6B61), was a row-local model (local pair, CKeyPairCompareLess and
same-TU heap / insertion-sort helper bodies) that called a made-up `__sort_heap` (STLport 4.6 __partial_sort calls `sort_heap`), so the self
lost its binding. 0x009B6AD0's own caller, __introsort_loop 0x009B7DD0 (call 0x009B7EB6), was a row-local `FableSort_009b7dd0` model over
pair<unsigned int, pair<unsigned int, unsigned int> > that bound 0x009B6AD0 and __unguarded_partition 0x009B3800 through local spellings, so
both of those were split too.

**Type evidence.** 0x009B6AD0, 0x009B3800 and 0x009B3C00 are already pair<unsigned long, CDefClassBase::CSubDefInfo> under
CKeyPairCompareLess (allocation 0x009B2780 / reserve 0x009B4D80 <- CParentDefClassBase::InternalLoadBinary 0x009AED70); retail calls
(scan of .text): 0x009B6AD0 -> 0x009B3C00, 0x009B2F30, 0x009B5AF0; 0x009B7DD0 -> 0x009B3800, 0x009B7DD0, 0x009B6AD0. /OPT:NOICF keeps the
instances apart, so 0x009B7DD0 is that instance's introsort loop (12-byte element, unsigned key at +0 compared by a 4-byte comparator).

**Rows (3, all in band).**
- 0x009B6AD0 binder port (spelling unchanged): stlport/fable_containers.h with the opt-in set of the landed 0x005E2EB0 (PARTIAL_SORT_BODY,
  PARTIAL_SORT_INLINE_MAKE_HEAP, HEAP: make_heap the inline front end over the out-of-line __make_heap, the visible __pop_heap expanded,
  sort_heap called out of line) over engine/CVectorMap.h (CKeyPairCompareLess) and engine/CDefClassBase.h (CSubDefInfo). RELOCATION_MATCH
  (as at HEAD), pk_all NEQ 0; leafeq with two HAND pairs (-> sort_heap 0x009B5AF0, -> __make_heap 0x009B3C00).
- 0x009B3C00 self respell `??$__make_heap@PAU?$pair@KVCSubDefInfo@CDefClassBase@@@std@@V?$CKeyPairCompareLess@KVCSubDefInfo@CDefClassBase@@@@U12@H@std@@YIXPAU?$pair@KVCSubDefInfo@CDefClassBase@@@0@0V?$CKeyPairCompareLess@KVCSubDefInfo@CDefClassBase@@@@0PAH@Z`:
  STLport 4.6 _heap.c `__make_heap(first, last, comp, _Tp*, _Distance*)` (template <Iter, Compare, _Tp, _Distance>, the order of every other
  landed __make_heap self, e.g. 0x004BAC90, 0x004CC740, 0x0073DF30, 0x0086B5C0); the old `<.., int, T>(.., int*, T*)` order was the local
  model's. Header FABLE_RETAIL_STLP_HEAP + MAKE_HEAP_BODY (__adjust_heap 0x009B2F30 declared only, as retail calls it). RELOCATION_MATCH.
  Its only binder is 0x009B6AD0 (this kit).
- 0x009B7DD0 self respell `??$__introsort_loop@PAU?$pair@KVCSubDefInfo@CDefClassBase@@@std@@U12@HV?$CKeyPairCompareLess@KVCSubDefInfo@CDefClassBase@@@@@std@@YIXPAU?$pair@KVCSubDefInfo@CDefClassBase@@@0@00HV?$CKeyPairCompareLess@KVCSubDefInfo@CDefClassBase@@@@@Z`
  (/Gr): header FABLE_RETAIL_STLP_INTROSORT_LOOP (the opt-in of the landed 0x006A3E00). RELOCATION_MATCH, pk_all NEQ 0; leafeq with two HAND
  pairs (-> __unguarded_partition 0x009B3800, -> __partial_sort 0x009B6AD0). It stays split_unknown: its caller sort 0x009B84C0 binds a
  descriptive stand-in (`IntrosortLoop_009b7dd0`), and 0x009B84C0 has four other stand-in binders (next family step).
- comdat_cmp of the new objects' shared pick-any COMDATs: 0x009B6AD0 vs 0x009B3C00 1/0 differ; vs HEAD 0x009B5AF0 1/0, 0x009B2F30 2/0;
  0x009B3C00 vs HEAD 0x009B5AF0 1/0, 0x009B2F30 1/0. No row-local class model is left in the three rows.

**Names.** sort_heap, the target of the port, is FableWin.pdb (proven, no line). The two new self spellings are in no PDB name set (grep -F
on the full mangled name in the three sets: 0 each): DESCRIPTIVE.tsv adds both (`one-source:caller-binding`). 0x009B6AD0's and 0x009B3800's
spellings are unchanged. Old spellings: definer_check 3 deletes, 0 kept (the local __sort_heap, __make_heap order and the FableSort spellings
had only the kit's rows as binders).

**Headers / flags.** None changed (0x009B7DD0 keeps its /Gr).

**Link items cleared (group 2 wrong binding).** 0x009B5AF0 (split_fixable), 0x009B6AD0 and 0x009B3800 (split_unknown). Renamed: 0x009B3C00
(agree_std -> agree_descriptive), 0x009B7DD0 (stays split_unknown, now on its STLport spelling).

**Home changes.** None (the selves stay the pick-any homes of their instances; no copy retired, no strong home added).

**In band / out of band.** All rows and targets are in band; out of band: none. In no pause file at build time.

**Moves.** EXPECTED_MOVES.tsv (4): 0x009B5AF0 split_fixable -> agree_pdb; 0x009B6AD0, 0x009B3800 split_unknown -> agree_std; 0x009B3C00
agree_std -> agree_descriptive (tracker run with the kit's TABLE_CHANGES, SELF_SYMBOLS and DESCRIPTIVE lines applied).

**Left.** 0 lines.

## Landing
- Queue subject: `land: the sub-def info map's __partial_sort 0x009B6AD0 and __introsort_loop 0x009B7DD0 leave their local models for the shared STLport header, binding sort_heap 0x009B5AF0 and __unguarded_partition 0x009B3800; __make_heap 0x009B3C00 takes STLport's template order, 3 rows, 4 tracker moves`
- Body: `Link-first group 2 (account B, B3): __partial_sort 0x009B6AD0 called a made-up __sort_heap, so sort_heap 0x009B5AF0 (FableWin spelling) lost its caller, and __introsort_loop 0x009B7DD0 bound its callees through a FableSort_009b7dd0 model. Both now instantiate fable_containers.h (opt-ins of the landed 0x005E2EB0 / 0x006A3E00) over CVectorMap.h / CDefClassBase.h; __make_heap 0x009B3C00 takes the STLport <Iter, Compare, T, Distance> order every other landed __make_heap uses. RELOCATION_MATCH each, leafeq with four HAND pairs, shared COMDATs identical; no header, no flag; two descriptive one-source:caller-binding names.`
