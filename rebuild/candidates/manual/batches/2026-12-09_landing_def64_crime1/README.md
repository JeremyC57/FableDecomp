# Landing def64_crime1 (2026-12-09): 0x00638D70 is the set<long> tree erase(iterator); RemoveTimedoutCrimes uses std::set<long> (nfb21, D-NFB17-2 part 1)

Agent DEF64 (brief `pending/2026-12-06_alloc_factories/BRIEF_DEF64.md`, queue `PRIORITY nfb21`), coordinator account A. Agent README: AGENT_README.md.

- 0x00638D70: self respelled from the made-up `?Remove_00638d70@CRemovalTable_00638d70@@QAEXPAX@Z` to
  `?erase@?$_Rb_tree@JJU?$_Identity@J@std@@U?$less@J@2@V?$allocator@J@2@@std@@QAEXU?$_Rb_tree_iterator@JU?$_Nonconst_traits@J@std@@@2@@Z`,
  an explicit instantiation on stlport/fable_map.h (the 0x00756420 pattern). Basis: the STLport erase(iterator) body, and its caller erases
  from CTCVillage::PlayersCrimes (set<long>). Strict goes LEAF_MISMATCH -> RELOCATION_MATCH.
- 0x0065A7A9 (CTCVillage::RemoveTimedoutCrimes): binder port, the local CCrimeSet model replaced by `std::set<long>`; self unchanged.
- F-DEF64-5 (accepted as debt): the row compares `it._M_node != end._M_node`, not `it != end`. With `it != end` this size-optimised TU emits
  its own `??9_Rb_tree_base_iterator` copy, NEQ against retail's /O2 copy at 0x0041C830 (an R524-1 hold). Row bytes are the same either way.
- Table: 1 delete (`?erase@CCrimeSet@@QAEXUSCrimeIterator@@@Z` at 0x00638D70), 1 add (the new self spelling). No header or test change.
- Gates: pre PASS; lander 2 landed, 0 held; multi-target 21 -> 21; tracker exactly the 1 expected move (00638d70: split_unknown -> agree_std);
  pk --leaf OK (2 NEQ debt lines, each also NEQ at HEAD); re-witness 2 of 2, control 1 of 1; post PASS.
