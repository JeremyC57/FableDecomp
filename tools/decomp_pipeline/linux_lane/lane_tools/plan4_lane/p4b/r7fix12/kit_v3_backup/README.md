# P4B_R7FIX2: the R7FIX follow-on, STLport bound return in row-local models and the R7b-held ports (13 tracker moves)

PLAN4 rulings R7, R7e, R7f (follow-on P4B_R7FIX2), C5-R1, STL-R2. P4B_R7FIX (a714e50abc) gave `stlport/fable_map.h` STLport 4.6.2's
`_Link_type` return for the private `_M_lower_bound` / `_M_upper_bound`. This kit carries the same spelling into the row-local models
R7FIX left (T3 line "22 local-only node-base rows") and lands the ports that waited on it (P4B_STL3 / P4B_STL4 R7b lines).
Built with respell_batch (`--hand`, lane copy, `logs/`) at d1ba59b072 and gated there (see Gate).

No `stlport/*` or other shared header changes. No new row-local model: every edit is in place on the model the row already carries, or
the row's existing port onto the unmodified `stlport/fable_map.h`.

## Rows: 20 (14 in-place respells, 6 ports)
**In-place `_Link_type` respell (14; objeq_rename OBJEQ under the rename map, whole object):**
0x0042AE58, 0x0057FE4A, 0x0057FED6, 0x0059339A, 0x005BB5C5, 0x005D8446, 0x005D84F2, 0x005D8676, 0x005D8933, 0x0082FB90, 0x00AD24F0,
0x00CD2884, 0x00CD28BC, 0x00CD3D2E.
- The edit (as R7FIX's local rows): the private bound's declaration returns `_Link_type`; an out-of-line definition / explicit
  instantiation is spelt `<tree>::_Link_type`; a body whose last-node local is a `_Base_ptr` returns `static_cast<_Link_type>(y)` (the
  node base is at offset 0: no code). Where the local tree lacked the typedef it gets STLport's `typedef _Rb_tree_node<V>* _Link_type;`.
  Source: STLport-4.6.2/stlport/stl/_tree.h:482/495.
- 0x00AD24F0 also takes STLport's private access for its out-of-line `_M_lower_bound` (QBE -> ABE, a `private:` / `public:` pair around
  the one declaration). Its only binder, 0x00AD6740 (ported below), relocates to the private STLport spelling, so the self now equals the
  binder's spelling and 0x00AD24F0 closes (split_unknown -> agree_std).

**Ports (6; leafeq LEAFEQ PASS, the callee pairs in LEAFEQ.tsv, 9 lines):**
| row | route | callee(s) now on the STLport spelling | self |
|---|---|---|---|
| 0x0059B5D7 map<FRONTEND_SCREEN, CComponent*>::operator[] | P4B_STL4 port onto fable_map.h (BOUNDS_OUTOFLINE + MAP) | `_M_lower_bound` 0x0059AF83, `insert` 0x0059B559 | unchanged |
| 0x00A617E0 map<CWideString, CChecksumCacheFile::CEntry>::operator[] | P4B_STL4 port (BOUNDS_OUTOFLINE + insert set) | `_M_lower_bound` 0x00A609C0, `insert_unique` 0x00A614B0 | STLport spelling (split_fixable -> agree_pdb) |
| 0x00AD6740 map<pair<long,long>, CCountedPointer<CVertexPairContraction> >::operator[] | P4B_STL4 port (DECAL_HEAP + BOUNDS_OUTOFLINE + insert set) | `_M_lower_bound` 0x00AD24F0, `insert_unique` 0x00AD5630 | STLport spelling (split_fixable -> agree_pdb) |
| 0x00813530 map<u64, CGroupMemberData>::equal_range | P4B_STL3 widened row-local model | `_M_lower_bound` 0x00813200 | STLport spelling |
| 0x006F2760 map<u64, CThingCreatureBase*>::equal_range | P4B_STL3 widened model, `_M_lower_bound` made private | 0x006F0C70 | STLport spelling |
| 0x006F27B0 map<u64, CCombatantInfo>::equal_range | P4B_STL3 widened model, `_M_lower_bound` made private | 0x006F0CF0 | STLport spelling |
- The widened models keep their body (STL3 measured the header port NEQ: lower bound out of line with the upper bound expanded, a shape
  fable_map.h has no opt-in for) and now spell the private `_Link_type` bound, as the header does. STL3's gate stop on 0x006F2760 /
  0x006F27B0 (the landed caller units 0x006F3200 / 0x006F50B0 emit the same equal_range from the header, comdat_cmp DIFFERENT only in the
  callee's return spelling) is the case R7FIX removed; gate step 6b below rechecks it.
- 0x00813530 and 0x00A617E0 are also R7FIX's local-only rows: the port replaces the in-place respell (one edit per row).
- Each port note in the source says where its text was measured (P4B_STL3 / P4B_STL4) and what it was.

## Measured, not built, or left (T3_ADD.tsv: 6 lines)
- **K6O rows (7):** 0x0047547D, 0x004754C6, 0x00475D07, 0x00475D50 and their binders 0x00475453, 0x00475CDD, 0x00519230 (0x00519230 is a
  binder of 0x0047547D found by the coupled-target check). All seven respell OBJEQ in the lane, but the dry run's step 3c stops: the
  byte-identical selves 0x0047547D / 0x00475D07 (and 0x004754C6 / 0x00475D50) already share one stand-in self spelling, and the respell
  would put a new name at two addresses. They are N1_K6O rows (R7: K6O rows stay parked), so they stay node-base with K6O.
- **0x005F9E60 / 0x005F9EA5:** the STL4 port with BOUNDS_OUTOFLINE added is LEAFEQ PASS, but respell_batch's pk_all check finds a gained
  NEQ pick-any `_M_create_node` copy in each TU (one round spent).
- **0x00A609C0:** keeps two spellings (as at HEAD, no gain): its self model spells `class pair` and a public bound.
- **Pair thunks 0x0122AD00 / 0x0122AD20:** measured NEQ (the initializer TUs emit a 10-byte `_$E2`, retail's thunks are 30 bytes with
  the CDynamicObjectHeap destructor inlined). Not built.
- **Pair thunk 0x01229B40:** the initializer 0x0121EF70's `_$E3` has retail's 10-byte shape, but the datum 0x013BADD8 is the compiler
  temporary `_$S2` that the reference static NFire::OPINION_SOURCE_DEF_NAME binds; EP9's DATUM_WITNESSES form does not cover it. Not built
  (a question to the coordinator).
- **0x005B3167 (QBE -> ABE at 0x0042AE90):** the private-access respell is OBJEQ in the lane, but the row's HEAD source (changed by R7FIX)
  has no census cache entry yet, so respell_batch prep cannot read its HEAD pairs. Not in this kit; its R7FIX T3 line stays.

## Proof
- **Local rows:** objeq_rename OBJEQ (14 / 14) under `logs/HAND.tsv` (each old `...PAU_Rb_tree_node_base@2@...` bound symbol paired with
  its `...PAU?$_Rb_tree_node@<V>@2@...` twin; 0x00AD24F0's line also changes Q -> A).
- **Ports:** leafeq LEAFEQ PASS (6 / 6) with up to two callee pairs per row (one LEAFEQ.tsv line each; gate step 7d reads every line).
  0x0059B5D7 is a binder whose self does not change: lane respell_batch copy, `len(calls) in (1, 2)` (as P4B_STL2's lane copy).
- **Coupled targets:** every census binder of each respelt (symbol, target) is a kit row, or keeps a spelling the kit does not change
  (no address gains a spelling: dry run gain_spelling 0).
- **Tests:** unchanged. The 20 tests are self-contained behaviour models (no row link, no includers).

## Tracker moves: 13 (EXPECTED_MOVES = the tracker dry run, which agrees with respell_batch's own check)
- split_unknown -> agree_std: 11 (0x0059AF83, 0x0059B559, 0x006F0C70, 0x006F0CF0, 0x006F2760, 0x006F27B0, 0x00813200, 0x00813530,
  0x00A614B0, 0x00AD24F0, 0x00AD5630).
- split_fixable -> agree_pdb: 2 (0x00A617E0, 0x00AD6740).
- No address goes backwards; gain_spelling 0 over 37 owner and target addresses.

## Passed / failed / unopened
- **Local node-base rows (R7FIX's 22):** 14 passed in place, 2 closed by their ports (0x00813530, 0x00A617E0), 6 held (K6O, step 3c).
- **Waiting rows (11 addresses):** STL3 6 / 6 closed (0x006F0C70, 0x006F0CF0, 0x00813200, 0x006F2760, 0x006F27B0, 0x00813530);
  STL4 3 / 5 closed (0x0059AF83, 0x00A614B0, 0x00AD5630), 2 failed (0x005F8992, 0x005F89B7: gained NEQ `_M_create_node`).
- **Pair thunks:** 0 / 3 (two NEQ, one needs a ruling); not built.
- **0x005B3167 access respell:** measured OBJEQ, not in kit (no HEAD census entry).

GATE_SECTION

## Lane copy of respell_batch (`logs/respell_batch_lane_copy.diff`)
- the import path; `_flagstrip` as the gate reads `// Flags:` (from P4B_R7FIX);
- the N1_IDB binder leafeq takes one or two callee pairs (from P4B_STL2).
No tools change ships.

## T3 lines
- **Closed by this kit (strike-list for the coordinator):**
  - P4B_R7FIX "22 local-only node-base rows" line: 16 of 22 closed; reword to the 6 K6O rows (now in this kit's K6O T3 line) or strike in
    favour of that line.
  - P4B_STL3 0x00813530 line (V6 / R7b): closed.
  - P4B_STL3 0x006F2760 0x006F27B0 line (V6 / R7b): closed.
  - P4B_STL4 "0x0059AF83 0x005F8992 0x005F89B7 0x00A614B0 0x00AD5630" line: 0x0059AF83, 0x00A614B0, 0x00AD5630 closed; 0x005F8992 /
    0x005F89B7 move to this kit's 0x005F9E60 / 0x005F9EA5 line.
  - P4B_EP5 "0x006F0C70 0x006F0CF0 0x00A609C0 0x00B2E830" (bound return parked, R7(b)): 0x006F0C70 / 0x006F0CF0 closed; 0x00A609C0 moves
    to this kit's line; 0x00B2E830 unchanged.
- **Added (T3_ADD.tsv):** 5 (K6O seven; 0x005F9E60 / 0x005F9EA5; 0x00A609C0; 0x0122AD00 / 0x0122AD20; 0x01229B40).

## Landing
- **Queue subject:** `land: STLport bound return _Link_type in 14 row-local tree models and 6 R7b-held ports (STL3 widened equal_range x3, STL4 operator[] x3), 16 table lines renamed, 13 tracker moves (PLAN4 kit P4B_R7FIX2)`
- **Body:** `R7f follow-on: the private _M_lower_bound / _M_upper_bound of 14 row-local STLport _Rb_tree models return _Link_type as STLport-4.6.2 _tree.h:482/495 declares them (0x00AD24F0 also private, as STLport), each OBJEQ under its rename map; the P4B_STL3 widened equal_range models 0x00813530 / 0x006F2760 / 0x006F27B0 and the P4B_STL4 operator[] ports 0x0059B5D7 / 0x00A617E0 / 0x00AD6740 land now that fable_map.h spells the bound return, each LEAFEQ PASS with its callee pairs; 16 reloc_bindings deletes and 21 adds, 13 self_symbols lines; 13 tracker moves (11 split_unknown -> agree_std, 2 split_fixable -> agree_pdb); K6O rows, 0x005F9E60 / 0x005F9EA5, 0x00A609C0 and the three pair thunks on T3 lines.`
