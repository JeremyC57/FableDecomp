# Landing def61_iter (2026-12-08): the map<CComponent*, CComponent*> `__distance` / `distance` selves (rest of def58)

Agent DEF61 (brief `pending/2026-12-06_alloc_factories/BRIEF_DEF61.md`, queue `PRIORITY def61`), coordinator account A. Agent README: AGENT_README.md.

## Rows (2 respelt)
- 0x0042A8BD -> `std::__distance` over the `map<NUISystem::CComponent*, NUISystem::CComponent*>` iterator, the spelling 0x0042CDE0 already binds.
- 0x0042B44A -> `std::distance` over the same iterator. It calls 0x0042A8BD by its real spelling, so the `_helper_5b155a` reloc_bindings line
  is deleted.
- Both RELOCATION_MATCH strict and non-strict (HEAD strict was LEAF_MISMATCH). relabel.tsv clears both STANDIN_LEAF warnings.

## Landing
- Lander: 2 landed, 0 held. Multi-target lines: 21 -> 21.
- Tracker: exactly the 2 expected moves (agree_std).
- reloc_bindings: 1 delete (`_helper_5b155a 0042a8bd 0042b44a`). Not B's.
- Witness (run separately after the pk FAIL): 0 of 2 rows miss a pair; no control lines. logs/REPORT_post_witness.md.

## pk: one finding per row, accepted as the 2026-11-21 pick-any case (coordinator)
- Each row gains a NEQ copy of `??9_Rb_tree_base_iterator@std@@QBE_NABU01@@Z` (18 bytes /Os v retail 0x0041C830's 22 bytes /O2). pk flags it as
  NF532-4, a gained copy at a table address.
- It is neither leaf-referenced nor reachable. It is bound at HEAD (witness 0x0041E6D3).
- The coordinator recompiled both rows and the landed 0x005B1AFD: all three objects have the same symeq hash, 032155c953b9 (logs/SYMEQ.txt). The
  link gains no new body.
- Booked as debt in `naming/T3_PORT_QUEUE.tsv` (tag def61_iter, 2 lines), as `batches/2026-12-08_landing_t1b14_b1`.

## Held (agent)
- The 11 iterator selves 0x004293DB..0x005CBF58: nothing in the image references them.
- 0x004753B1 and its binder 0x0047536C: no VC7.1 form inlines `__distance` into an out-of-line `distance`.
- D55-1 waits on ruling RN61-1 (several rows in one object).
