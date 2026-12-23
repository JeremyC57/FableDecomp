# B_VECCOPY_1: twelve block copies of vector<T> and the growth of vector<CRGBColour> use the shared vector and take their STLport names

Account B link-first kit (B4). Built with `respell_batch.py prep / build` of FullDecomp (hand row edits; `logs/B_VECCOPY_1.tsv`, `logs/HAND.tsv`, `logs/edits.patch`).
Built at 920e11319fb. Gated at c788d20bcb. It needs no other open kit.

**Problem.** Each row had a vector or element class of its own. For eleven rows that gave a symbol which their callers do not bind, so a link leaves the calls open. All 15 are explicit instantiations of templates of stlport/fable_containers.h on the element's shared header now; one of them has its body in the row (below). No header changes.

| Row | Function | Element | Its caller, which binds this name at HEAD |
|---|---|---|---|
| 0x00454586 | _M_allocate_and_copy | CDegradableInfo | operator= 0x00454467 |
| 0x0045BBC5 | _M_allocate_and_copy | CRGBColour | operator= 0x0045BAAA |
| 0x00460BEC | _M_allocate_and_copy | CSoundBankEntry | operator= 0x00460ACA |
| 0x00460E66 | _M_allocate_and_copy | CMusicEntry | operator= 0x00460D75 |
| 0x00460FC6 | _M_allocate_and_copy | CMusicSetEntry | operator= 0x00460EB5 |
| 0x00461136 | _M_allocate_and_copy | CReverbEnvironmentEntry | operator= 0x00461017 |
| 0x0047204B | _M_allocate_and_copy | COpinionDeedReactionDef | operator= 0x00471CC5 |
| 0x004E3047 | _M_allocate_and_copy | CExplosionRing | operator= 0x004E2F56 |
| 0x004E6088 | _M_allocate_and_copy | CEngineGraphic | operator= 0x004E5F70 |
| 0x004E70CF | _M_allocate_and_copy | pair<EHeroMorphType, CTextureMorphEntry> | operator= 0x004E6F74 |
| 0x004E7279 | _M_allocate_and_copy | pair<EHeroMorphType, CParticleMorphs::CEntry> | operator= 0x004E711E |
| 0x004E741D | _M_allocate_and_copy | pair<unsigned long, CSkeletalMorphs::CEntry> | operator= 0x004E72C8 |
| 0x00469012 | _M_fill_insert | CRGBColour | 0x00468FA5 |
| 0x0046916B | _M_insert_overflow | CRGBColour | _M_fill_insert 0x00469012, a row of this kit |
| 0x00469149 | uninitialized_fill_n | CRGBColour | _M_fill_insert 0x00469012, a row of this kit |

0x00460E66, 0x00460FC6, 0x0047204B and 0x004E3047 have the right name at HEAD already. They are here because their own vector class goes.

**One member body in a row.** 0x00469012 has the template body of `vector<_Tp, _Alloc>::_M_fill_insert` in the row and instantiates it for CRGBColour; `FABLE_RETAIL_STLP_VECTOR_FILL_INSERT_DECL_ONLY`, an existing opt-in, leaves the shared body out. It is the shared body but for one place: retail expands the backward copy of the tail in this size-optimised unit (the loop at the end of the first arm, no call), where the shared text calls `std::__copy_backward_ptrs`, which cl keeps out of line under /Os. The row has STLport's counted loop there. The object holds no copy of `__copy_backward_ptrs` or `__copy_backward`. All four calls go to retail's targets: 0x0045BB8F twice, 0x00469149, 0x0046916B.

**Opt-ins.** The rows define existing opt-ins only, and only the ones they need: every define line was taken out in turn and stays out where the row still matches.

**Tests.** All 15 rows have new tests that link with the row's object; the pass lines are unchanged. `logs/kit_tests.log`.

**Copies.** Homes: 0x00454586, 0x00469149 go from strong to pick-any; the other 13 are pick-any at HEAD.
Step 6b compiled and compared 0 copies of the new names (kit rows and others) with their homes: 0 identical, 0 different
None of the 15 rows gains a pick-any copy of a name whose home is strong. No row has a differing (NEQ) copy, neither at HEAD nor now.

**Link order.** 0x0046916B is not in LINK_BREAKING_OPEN. It is here because 0x00469012, which is, calls it under a class of its own. The other 14 are listed.

**Compiler flags.** None change.

**Proof that the leaves are unchanged.** `logs/leafeq.txt`.

**Moves.** EXPECTED_MOVES.tsv.

## Landing

- Queue subject: land: B_VECCOPY_1, twelve block copies and the growth of vector<CRGBColour> come from the shared vector and take their STLport names
- Body: 15 rows. _M_allocate_and_copy of vector<T> for twelve element types, and _M_fill_insert, _M_insert_overflow and uninitialized_fill_n of CRGBColour; the vector and element classes written into the rows go.
