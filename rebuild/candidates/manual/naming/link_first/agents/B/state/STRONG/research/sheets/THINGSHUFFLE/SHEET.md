# THINGSHUFFLE: std::sort over CIntelligentPointer<CThing> with CDoNotUseBinaryPredicate

## Names
- 0080af70 ??$__introsort_loop@PAV?$CIntelligentPointer@VCThing@@@@V1@HVCDoNotUseBinaryPredicate@?A0x03a24e3d@@@std@@YIXPAV?$CIntelligentPointer@VCThing@@@@00HVCDoNotUseBinaryPredicate@?A0x03a24e3d@@@Z. Sources: Ego_r.pdb holds the predicate in ?A0x.. with the Dinkumware _Sort / _Push_heap instances over CIntelligentPointer<CThing>*; the landed 0080af70 and 00809f30 have the STLport form. Class key: V (class) in every name of both PDBs (18 in Ego_r.pdb, 38 in FableWin.pdb, no U).
- 00809f30 ??$__insertion_sort@PAV?$CIntelligentPointer@VCThing@@@@VCDoNotUseBinaryPredicate@?A0x692947b3@@@std@@YIXPAV?$CIntelligentPointer@VCThing@@@@0VCDoNotUseBinaryPredicate@?A0x692947b3@@@Z. Sources: Ego_r.pdb holds the predicate in ?A0x.. with the Dinkumware _Sort / _Push_heap instances over CIntelligentPointer<CThing>*; the landed 0080af70 and 00809f30 have the STLport form. Class key: V (class) in every name of both PDBs (18 in Ego_r.pdb, 38 in FableWin.pdb, no U).
- 00807320 ??$__unguarded_insertion_sort_aux@PAV?$CIntelligentPointer@VCThing@@@@V1@VCDoNotUseBinaryPredicate@?A0x13a6f92a@@@std@@YIXPAV?$CIntelligentPointer@VCThing@@@@00VCDoNotUseBinaryPredicate@?A0x13a6f92a@@@Z. Sources: Ego_r.pdb holds the predicate in ?A0x.. with the Dinkumware _Sort / _Push_heap instances over CIntelligentPointer<CThing>*; the landed 0080af70 and 00809f30 have the STLport form. Class key: V (class) in every name of both PDBs (18 in Ego_r.pdb, 38 in FableWin.pdb, no U).

## Rows to edit (2; symbols and opt-ins: rows.tsv)
- 0080b4f0 (draft, NOT compiled: /opt/fable_lane/sr/sheets/THINGSHUFFLE/src/0080b4f0.cpp): self becomes std::sort<CIntelligentPointer<CThing>*, CDoNotUseBinaryPredicate>; one edit settles all three homes; the predicate is a class.
- 00807320 (draft, NOT compiled: /opt/fable_lane/sr/sheets/THINGSHUFFLE/src/00807320.cpp): same body as a template: put "template <class _RandomAccessIter, class _Tp, class _Compare>" on both functions and instantiate explicitly.

## Settled: do not decide again
- SAME KIT as sheet HEAP_THING (SR15): it turns the predicate from struct to class in the other 12 rows of the family, 0080af70 and 00809f30 among them. Built alone, this sheet leaves alias misses. Row order: HEAP_THING rows first, then 00807320, then 0080b4f0.
- The callee is file-local in retail (anonymous namespace). The /ALTERNATENAME generator binds an anonymous-namespace reference to the ONE defined symbol that is equal once the ?A0x hash is blanked, so the declaration only has to be right apart from the hash. A hash written in this sheet is a placeholder: tables take the hash of the compiled object.
- 00807320 calls __unguarded_linear_insert 00806910, which HEAP_THING gives its template name; the reference then binds by that name.
- End state (a later kit, not this one): one compile unit in the B_GETEVENT_1 form. Rows: 0080b4f0, 0080af70, 00809f30, 00807320, 00806910, 00809650 (NPlayerTargeting unit).

## Read or inferred
- Read: 0080b4f0, 00807320, 00809f30.
- Inferred: that the 00809f30 predicate with a char member and the empty one of 00807320 give the same name (they do: only the class name is mangled).

STATUS: READY TO TRY (0080b4f0 new text, 00807320 name-only)
