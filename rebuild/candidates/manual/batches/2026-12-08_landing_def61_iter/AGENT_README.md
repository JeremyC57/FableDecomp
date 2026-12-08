# Run iter (DEF61, rest of def58): the two map<CComponent*, CComponent*> distance selves; the rest held

Scope (BRIEF_DEF61 scope 2 = BRIEF_DEF58 scope 1 tail): the 11 iterator selves 0x004293DB..0x005CBF58, the distance selves
0x0042A8BD / 0x004753B1, D55-1. This run lands 2 rows (0x0042A8BD and its out-of-line distance() caller 0x0042B44A). The 11 iterator
selves, 0x004753B1 (with its binder 0x0047536C) and D55-1 are held (`$A/HELD.tsv`; D55-1 needs ruling RN61-1). Both rows are A's,
neither is in UNMATCHED_ROWS, and no claim other than DEF61's covers them.

## Rows
| address | was | now | evidence |
|---|---|---|---|
| 0x0042A8BD | `?MemoryAllocator_CountAllocatedBlocks@@YAHPAPAX0@Z` (made-up) | `std::__distance<_Rb_tree_iterator<pair<NUISystem::CComponent* const, NUISystem::CComponent*>, _Nonconst_traits<..> > >(const&, const&, const input_iterator_tag&)` | the landed erase(key) 0x0042CDE0 of map<CComponent*, CComponent*> calls it at 0x0042CE01 (two equal_range iterators by reference, tag pushed) and already binds this exact spelling; byte-identical (35 bytes) to the landed __distance 0x005B1AFD, whose form (FABLE_RETAIL_STLP_LIST_SIZE_DISTANCE on stlport/fable_map.h, explicit instantiation) this row takes |
| 0x0042B44A | `?GetCellBoundingBox@@YADKK@Z` (a label propagated from a byte-identical body), calling the made-up `helper_5b155a` | `std::distance<same iterator>(const&, const&)` | its one call (0x0042B458) is to __distance<that iterator> 0x0042A8BD with the tag temporary `lea eax,[ebp-1] ; push eax`; STLport _iterator_base.h `distance()` is the template that forwards (first, last) with the category tag to `__distance`, so its iterator is the callee's. NF82's FABLE_RETAIL_STLP_DISTANCE_INPUT_NOINLINE keeps `__distance` out of line as retail calls it. No call site or reference reaches 0x0042B44A (unreferenced COMDAT) |

- 0x0042A8BD's source also carried an unrelated made-up `MemoryPool_AdvancePointer` (no retail address, no binding, no test use); dropped.
- Leaves were read from cl's output (evidence/LEAVES.tsv). Tests unchanged (standalone).

## Tables
- TABLE_CHANGES.tsv: 1 delete, `_helper_5b155a -> 0x0042A8BD` (witness 0x0042B44A). The real (symbol, target) pair already exists (witness
  0x0042CDE0), so there is no add. HAND_TABLE_CHANGES / CATALOG_CHANGES / T3_PULL: none.
- relabel.tsv: 0x0042A8BD -> `std` / `__distance` (as 0x005B1AFD), 0x0042B44A -> `std` / `distance`; this clears both STANDIN_LEAF warnings.
- SELF_SYMBOLS.tsv: 2 lines. No descriptive_names line (STL spellings, agree_std).

## Gates (evidence/)
| gate | result |
|---|---|
| grade non-strict / strict | 2 RELOCATION_MATCH, tests PASS; HEAD strict was LEAF_MISMATCH on both |
| relsym | 2 objects, 0 problems |
| pk_all | 0x0042A8BD 1 EQ / 1 NEQ / 2 NOADDR; 0x0042B44A 2 EQ / 1 NEQ / 2 NOADDR. The one NEQ in each is the gained pick-any `??9_Rb_tree_base_iterator@std@@QBE_NABU01@@Z` (retail 0x0041C830 is a 22-byte /O2 copy, ours 18 bytes /Os). It is symeq-identical (hash 032155c953b9) to the copy the landed 0x005B1AFD object already emits from the same header and opt-in, so the link gains no new body for that symbol. No `??_G` / `??_E` |
| purity | genuine x2 (HEAD and new) |
| ppcheck | same x2 |
| witness | 0 add lines to reproduce; 0 of 2 rows miss a pair |
| land_check pre | screen / stale OK; stops at the DEF61 claim (the coordinator's); lcrest PASS |
| tracker | exactly EXPECTED_MOVES.tsv: 0x0042A8BD split_unknown -> agree_std, 0x0042B44A standin -> agree_std |

## Held
- 0x004293DB 0x0042A0CE 0x00578DF1 0x00578E02 0x0059AB5F 0x005B1546 0x005B1876 0x005B1890 0x005BA222 0x005BA51F 0x005CBF58 (the 11
  iterator selves): each is the byte-identical `_Rb_tree_iterator::operator++()` body. A whole-image scan (E8/E9 calls, Jcc and short jumps,
  absolute dwords in every section) finds no reference to any of them, so neither callers nor bytes give a value type. Held as NFB12 did.
- 0x004753B1 (+ binder 0x0047536C): retail calls it with two arguments (0x0047536C pushes only the two iterators, then `add esp,4`), so
  it is `std::distance` over map<CCharString, long>'s iterator with the `__distance` loop inlined (35 bytes). No probe made VC7.1 inline
  `__distance` into an out-of-line `distance`. Every probe gives the 24-byte forwarder: the fable_map.h opt-ins (LIST_SIZE_DISTANCE,
  with and without PASS29), /O2 and /Ot instead of /Os, explicit and implicit instantiation, and 0x0042CDE0's local STLport model. The
  try is in `$A/held/iter/`.
- D55-1 (0x005334A0 / 0x00535AB0 / 0x00535AC0): needs RN61-1, a ruling on a single-TU, multi-row object form.
