# B_SUBDEFRESERVE_1: CArray<pair<unsigned long, CSubDefInfo> >::DeallocateUnusedMemory 0x009B79B0 moves onto the shared headers and binds reserve 0x009B4D80; its range insert, copy, copy_backward and DeallocateMemory callees take their STLport / PDB spellings

REVIEW: header edit (two guarded default-off opt-ins in stlport/fable_containers.h), a binder port of a row-local class model
(0x009B79B0), self respells off descriptive names (0x009B1620, 0x009B18E0, 0x009B5F30) and of a const-iterator spelling (0x009B5310).

Account B link-first kit (B3, group 2: 0x009B4D80 split_fixable; family rows carried). Built with `respell_batch.py prep / build --headers`
(hand row edits; `logs/B_SUBDEFRESERVE_1.tsv`, `logs/edits.patch`). Built at a0c9449aa1.

**Problem.** vector<pair<unsigned long, CDefClassBase::CSubDefInfo> >::reserve 0x009B4D80 carries its PDB spelling (FableWin
0x030642E0 `?reserve@?$vector@U?$pair@KVCSubDefInfo@CDefClassBase@@@std@@...@QAEXI@Z`), but one of its two callers,
CArray<..>::DeallocateUnusedMemory 0x009B79B0 (call 0x009B79FA), was a row-local model with a local `class pair` and same-TU stand-in
bodies, so it bound `?reserve@?$vector@V?$pair@...` and split the self. The same model bound the range insert 0x009B5310 and
DeallocateMemory 0x009B5F30 through V-spellings, and defined its own self as `?DeallocateUnusedMemory@?$CArray@V?$pair@...`.
0x009B5310 itself was a local model spelled with const pair* iterators (PBU), binding a PBU __uninitialized_copy and a PBU __copy, and
0x009B1620 / 0x009B18E0 / 0x009B5F30 carried descriptive SElement12 spellings.

**Type and iterator evidence.** Retail calls (scan of .text): 0x009B79B0 -> 0x009B4D80, 0x009B5310, 0x009B5F30; 0x009B5310 ->
0x009B2550 (six calls: the in-place moves of pair* ranges and the copies of [first, last)), 0x009B18E0, 0x009B1620; 0x009B5F30 ->
0x009B1620. /OPT:NOICF keeps one function per instance, so (1) all six uninitialized copies going to the one <pair*, pair*> instance
0x009B2550 (landed spelling) means the range insert's iterator is pair*, not const pair* (a const range would be a second
<const pair*, pair*> instance), as the caller's non-const begin()/end() give; (2) 0x009B1620 is the copy both of the range insert's
copy(first, last, position) and of DeallocateMemory's erase, so it is __copy<pair*, pair*, int>; (3) 0x009B18E0 is the range insert's
copy_backward and the sub-def pair insertion sort's (0x009B5670), so __copy_backward<pair*, pair*, int>; (4) 0x009B5F30 is the
DeallocateMemory of the CArray whose DeallocateUnusedMemory calls it (both names are Ego_r.pdb 0x00B0D4A0 / 0x00B0D700 and FableWin.pdb
0x03068660 / 0x03064190). The 12-byte stride (0x2AAAAAAB reciprocal) is the pair's.

**Rows (5, all in band).**
- 0x009B79B0 binder port + self respell to `?DeallocateUnusedMemory@?$CArray@U?$pair@KVCSubDefInfo@CDefClassBase@@@std@@@@QAEXXZ`
  (Ego_r + FableWin, proven): stlport/fable_containers.h + engine/CArray.h + engine/CDefClassBase.h with reserve, _M_allocate_and_copy and
  the forward _M_range_insert visible but out of line, DeallocateMemory a same-TU noinline body (the 0x00A74EA0 / 0x009D3FB0 forms).
  RELOCATION_MATCH (as at HEAD), pk_all NEQ 0; its pick-any copies equal retail: reserve 0x009B4D80, _M_allocate_and_copy 0x009B2780,
  _M_range_insert 0x009B5310, __copy 0x009B1620, __copy_backward 0x009B18E0, __uninitialized_copy 0x009B2550, DeallocateMemory 0x009B5F30.
- 0x009B5310 self respell `??$_M_range_insert@PAU?$pair@KVCSubDefInfo@CDefClassBase@@@std@@@?$vector@U?$pair@KVCSubDefInfo@CDefClassBase@@@std@@V?$allocator@U?$pair@KVCSubDefInfo@CDefClassBase@@@std@@@2@@std@@QAEXPAU?$pair@KVCSubDefInfo@CDefClassBase@@@1@00ABUforward_iterator_tag@1@@Z`
  (was PBU): explicit instantiation of the header member under the binder's opt-ins. RELOCATION_MATCH, pk_all NEQ 0.
- 0x009B1620 self respell `??$__copy@PAU?$pair@KVCSubDefInfo@CDefClassBase@@@std@@PAU12@H@std@@YIPAU?$pair@KVCSubDefInfo@CDefClassBase@@@0@PAU10@00ABUrandom_access_iterator_tag@0@PAH@Z`
  (was `Copy_SElement12_009b1620`): explicit instantiation of the header's random-access __copy (existing FABLE_RETAIL_STLP_COPY_NOINLINE).
  MATCH.
- 0x009B18E0 self respell `??$__copy_backward@PAU?$pair@KVCSubDefInfo@CDefClassBase@@@std@@PAU12@H@std@@YIPAU?$pair@KVCSubDefInfo@CDefClassBase@@@0@PAU10@00ABUrandom_access_iterator_tag@0@PAH@Z`
  (was `CopyBackward_SElement12_009b18e0`): explicit instantiation (existing RANDOM_ACCESS_COPY_BACKWARD + COPY_BACKWARD_NOINLINE). MATCH.
- 0x009B5F30 self respell `?DeallocateMemory@?$CArray@U?$pair@KVCSubDefInfo@CDefClassBase@@@std@@@@QAEXXZ` (was CArray<SElement12>;
  Ego_r + FableWin, proven): the landed 0x009D3FB0 body on the shared headers + COPY_NOINLINE. RELOCATION_MATCH, pk_all NEQ 0.
- comdat_cmp of the new objects' shared pick-any COMDATs: 0x009B79B0 vs 0x009B5310 22/0 differ, vs 0x009B5F30 32/0, vs 0x009B1620 1/0,
  vs 0x009B18E0 1/0; 0x009B5310 vs 0x009B1620 1/0, vs 0x009B18E0 1/0; 0x009B5F30 vs 0x009B1620 1/0. No row-local class model is left in
  the five rows. Their behaviour tests are self-contained copies of the old shapes and are left unchanged.

**Headers.** stlport/fable_containers.h, two add-only opt-ins, default off (build `--headers`: no landed includer preprocesses
differently; HDR_AS_HEAD.txt lists only kit rows):
- FABLE_RETAIL_STLP_VECTOR_RANGE_INSERT_POINTER_RANGE, nested in the FABLE_RETAIL_STLP_VECTOR_RANGE_INSERT body: for a pointer range the
  random-access distance / advance inline (`sub ; imul 2AAAAAABh ; sar` at 0x009B5323) and copy(first, last, position) as the
  random-access __copy (0x009B53C2 / 0x009B5435 push the tag reference and the (int*)0 distance). The old input-iterator form stays the
  default (the tree-iterator insert of 0x00523CF0).
- FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_OUTOFLINE_BODY: the STLport _M_allocate_and_copy body for the existing ALLOCATE_COPY_DECL
  declaration, out of class and not inline, so the TU sees it while /Ob1 keeps the call (reserve 0x009B4D80 calls 0x009B2780).
No flags changed.

**Names.** grep -F of the full spellings in the three PDB name sets: DeallocateUnusedMemory and DeallocateMemory 2 each (proven, no line);
reserve 1 (unchanged); the range insert, __copy and __copy_backward 0 each (PDBs are Dinkumware): DESCRIPTIVE.tsv adds those three
(`one-source:caller-binding`). Old spellings: definer_check 0 kept (the PBU range insert, the SElement12 copies / DeallocateMemory and the
V-pair DeallocateUnusedMemory had no binders outside the kit).

**Link items cleared (group 2 wrong binding).** 0x009B4D80 (split_fixable), 0x009B5310, 0x009B5F30 and 0x009B2550 (split_unknown).
0x009B79B0 now carries its PDB spelling and moves split_unknown -> split_fixable (its caller CDefinitionManager::RemoveUnusedMemory
0x009AE5F0 binds a local `CArray<SSubDefEntry>`: next family step). Renamed, still split: 0x009B1620 (RemoveSubDef 0x009B0170 binds a local
`CSubDefPair` __copy), 0x009B18E0 (__linear_insert 0x009B4650 binds a `pair<unsigned long, SValue8>` stand-in).

**Home changes.** None (the selves stay the pick-any homes of their instances; no copy retired, no strong home added).

**In band / out of band.** All rows and targets are in band; out of band: none. In no pause file at build time.

**Moves.** EXPECTED_MOVES.tsv (5): 0x009B4D80 split_fixable -> agree_pdb; 0x009B5310 split_unknown -> agree_descriptive; 0x009B5F30
split_unknown -> agree_pdb; 0x009B2550 split_unknown -> agree_std; 0x009B79B0 split_unknown -> split_fixable (tracker run with the kit's
TABLE_CHANGES, SELF_SYMBOLS and DESCRIPTIVE lines applied).

**Left.** 0 lines.

## Landing
- Queue subject: `land: CArray<pair<unsigned long, CSubDefInfo> >::DeallocateUnusedMemory 0x009B79B0 leaves its local model for the shared STLport / CArray headers, binding reserve 0x009B4D80; range insert, __copy, __copy_backward and DeallocateMemory take their STLport / PDB spellings, 5 rows, 5 tracker moves`
- Body: `Link-first group 2 (account B, B3): 0x009B79B0's local pair model bound V-spelled reserve / range insert / DeallocateMemory, splitting reserve 0x009B4D80 (FableWin name). It now builds on fable_containers.h + CArray.h + CDefClassBase.h (two new default-off opt-ins: the pointer-range _M_range_insert and an out-of-line _M_allocate_and_copy body) and takes its PDB self spelling; the range insert 0x009B5310 takes the pair* iterator its six calls to the one __uninitialized_copy 0x009B2550 prove, and 0x009B1620 / 0x009B18E0 / 0x009B5F30 leave SElement12 for __copy / __copy_backward / the PDB CArray<pair<..> >::DeallocateMemory. RELOCATION_MATCH / MATCH, pk_all NEQ 0, shared COMDATs identical; three descriptive one-source:caller-binding names.`
