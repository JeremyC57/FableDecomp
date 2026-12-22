# ANIMCOMP_005E29D0: two callers of the anim-component vector's growth function (OPEN_1 finding 10)
Problem: 005e3620 has a strong stand-in for 005e29d0 under a made-up class (CKeyedCountedList), 005e3110 binds and defines the vector without namespace std and allocator.

## Names
- 005e3620 CVectorMap<EAnimComponent, CIVCountedPointer<CAnimComponentBase> >::Insert(const EAnimComponent&, const CIVCountedPointer<..>&): FableWin 01fa2b80 (one PDB). The body agrees: pair built, push_back, Dirty at +0Dh.
- 005e3110 std::vector<pair<..> >::push_back: no PDB lists it; the landed 005dd670 binds it so at nine calls, and it calls 005e29d0. STLport 4.6 text.
- 005e29d0 is right and stays a thin row of 005dd090.

## Rows to edit
- 005e3620 and 005e3110: drafts in src/ (shared headers, explicit instantiation, pick-any). SR6 graded 005e3620's recipe TRIED_OK; 005e3110's draft is the same header set with the other member.
- Both tests use the old local models: port them.
- tables.tsv: two self lines, two reloc_bindings lines.

## Settled: do not decide again
- Separate from SR6's group ANIMSET: 005dd440 and 005e3c60 wait for 00471a09 and do not touch these rows.
- Not in VECMEM_ANIMCOMP: that sheet lists 005e29d0 only as a copy to compare. No order between the two.

## Compare
- Pick-any copies of both members exist in 005dd090 005dd670 005deb40 (compare.tsv). 005dd670 builds its pair through make_pair, so its Insert copy may differ; it is forced inline there, so check first whether the object holds the copy at all.
- Alternative if a copy of 005dd090 equals retail: both rows as thin rows of 005dd090, like 005e29d0.

## Claims
- None on 005e3620 005e3110: claim both. No conflict with a kit in progress.

## Read or inferred
- Read: sources, retail bytes, xrefs, SR6 and SR13 tables. 005e3620 has no direct caller in the image. Not compiled: 005e3110's draft.

STATUS: READY TO TRY (compile 005e3110; 005e3620 matched for SR6)
