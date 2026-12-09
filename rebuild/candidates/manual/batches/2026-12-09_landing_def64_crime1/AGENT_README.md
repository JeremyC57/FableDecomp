# run crime1 (agent DEF64, 2026-12-09): the set<long> erase(iterator) 0x00638D70 and its CCrimeSet binder (PRIORITY nfb21, D-NFB17-2 part 1)

HAND_TABLE_CHANGES is empty. No header change, no test change. 2 rows, both ACCEPT. Independent of lf3a / lf3b / lf3c.

| row | before | after |
|---|---|---|
| 0x00638D70 | made-up `?Remove_00638d70@CRemovalTable_00638d70@@QAEXPAX@Z` ("removal table" model, helper stand-in) | `?erase@?$_Rb_tree@JJU?$_Identity@J@std@@U?$less@J@2@V?$allocator@J@2@@std@@QAEXU?$_Rb_tree_iterator@JU?$_Nonconst_traits@J@std@@@2@@Z`: an explicit instantiation on stlport/fable_map.h (FABLE_RETAIL_STLP_TREE_ERASE + _ERASE_BODY, the 0x00756420 pattern) |
| 0x0065A7A9 | CTCVillage::RemoveTimedoutCrimes on a local CCrimeSet / SCrimeIterator / SNode model | std::set<long> PlayersCrimes (FABLE_RETAIL_STLP_SET, _TREE_ERASE, FABLE_RETAIL_UI_SET_ERASE_POSITION_PASS30, FABLE_RETAIL_INVENTORY_ITER_CALL_PASS29); self unchanged |

## 0x00638D70: the name
- The body is STLport 4.6 _tree.h erase(iterator): `_Rb_global<bool>::_Rebalance_for_erase` 0x0042A34E on the header's parent / left / right, the
  node freed when non-null, `--_M_node_count`. On the header the row now binds `?_Rebalance_for_erase@?$_Rb_global@_N@std@@...` (bound, witness
  0x004B9C10) instead of the stand-in `?Helper_0042a34e@@YAPAXPAXPAPAX11@Z` (that line stays: its table witness is 0x004C36C0, not this row).
- Element type: its one landed caller 0x0065A7A9 erases from CTCVillage::PlayersCrimes, a set<long> (Ego_r.pdb); the same tree's range erase
  0x00638EE0 and insert_unique 0x00512DA0 already carry the `_Rb_tree@JJU?$_Identity@J@std@@...` spelling. No PDB holds STLport instances
  (descriptive by library, as 0x00756420). Strict goes from LEAF_MISMATCH to RELOCATION_MATCH.
- The test is self-contained (its own model), prints the catalog PassPattern and is unchanged.

## 0x0065A7A9
- The loop compares `it._M_node != end._M_node` in place. With `it != end` this size-optimised TU (`optimize("s")`, frame pointers on) emits its own
  `??9_Rb_tree_base_iterator@std@@QBE_NABU01@@Z` copy, NEQ against retail's /O2 copy at 0x0041C830 (a gained NEQ, R524-1). Bytes are the same either way.
- The set block sits after the row's `FABLE_RETAIL_STLP_BITSET_TEST_DECL`, so the first include of the STLport headers still sees that macro.

## Tables
- SELF_SYMBOLS: 00638d70 -> the erase(iterator) spelling. relabel: 00638d70 `std::_Rb_tree<long,long,std::_Identity<long>,std::less<long>,std::allocator<long> >` erase
  (the Module text 0x00639590 carries).
- TABLE_CHANGES (1 delete, 1 add, not in main): 00638d70: delete `?erase@CCrimeSet@@QAEXUSCrimeIterator@@@Z` (witness 0065a7a9); add the new self spelling.
- T3_PULL / CATALOG_CHANGES: none.

## Gates (evidence/)
- Grades, non-strict: HEAD, new, after tables: 2 RELOCATION_MATCH PASS. Strict: 0x00638D70 LEAF_MISMATCH -> RELOCATION_MATCH PASS; 0x0065A7A9
  HEADER_POLICY at HEAD and new (R-NFB11-3).
- relsym: HEAD 1 problem (the helper stand-in), new and after tables 0.
- pk_all, worktree and main tables + this run: no new NEQ. 0x0065A7A9's 2 NEQ (HasTC, CVectorMap::LowerBound copies) are HEAD's. Gained copies are NOADDR.
- Post simulation: 0 holds. ppcheck 2 same. vtgate2 / vtmi OK. purity genuine / genuine. passchk 0 bad.
- land_check pre: screen OK, stops at the claim check. lcrest PASS.
- Witness: control 1 / 1 reproduced, 0 rows with a missing pair.
- Tracker against main, fresh before, same at the worktree: 1 move, 00638d70 split_unknown -> agree_std.

## reloc_bindings lines deleted
`?erase@CCrimeSet@@QAEXUSCrimeIterator@@@Z	00638d70	0065a7a9`. None respelt.
