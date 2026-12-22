# HITLOC_SORT: the STLport sort family over ?A0x::THitLocationIntersectionElement

## Names
- 008175d0 ??$__adjust_heap@PAUTHitLocationIntersectionElement@?A0x1035b4e9@@HU12@UTHitLocationIntersectionElementPred@2@@std@@YIXPAUTHitLocationIntersectionElement@?A0x1035b4e9@@HHU12@UTHitLocationIntersectionElementPred@2@@Z (right at HEAD). Sources: Ego_r.pdb holds the same instances (Dinkumware spelling: _Sort_heap / _Make_heap / _Adjust_heap over THitLocationIntersectionElement*, ..Pred in ?A0x5ebd2a70); landed rows 008178e0, 00818450, 00818b00 bind the STLport form.
- 00818240 ??$__linear_insert@PAUTHitLocationIntersectionElement@?A0xf8288bd1@@U12@UTHitLocationIntersectionElementPred@2@@std@@YIXPAUTHitLocationIntersectionElement@?A0xf8288bd1@@0U12@UTHitLocationIntersectionElementPred@2@@Z (right at HEAD). Sources: Ego_r.pdb holds the same instances (Dinkumware spelling: _Sort_heap / _Make_heap / _Adjust_heap over THitLocationIntersectionElement*, ..Pred in ?A0x5ebd2a70); landed rows 008178e0, 00818450, 00818b00 bind the STLport form.
- 00818b00 ??$__introsort_loop@PAUTHitLocationIntersectionElement@?A0xc767ec0a@@U12@HUTHitLocationIntersectionElementPred@2@@std@@YIXPAUTHitLocationIntersectionElement@?A0xc767ec0a@@00HUTHitLocationIntersectionElementPred@2@@Z (right at HEAD). Sources: Ego_r.pdb holds the same instances (Dinkumware spelling: _Sort_heap / _Make_heap / _Adjust_heap over THitLocationIntersectionElement*, ..Pred in ?A0x5ebd2a70); landed rows 008178e0, 00818450, 00818b00 bind the STLport form.

## Rows to edit (5; symbols and opt-ins: rows.tsv)
- 008183e0 (draft, NOT compiled: /opt/fable_lane/sr/sheets/HITLOC_SORT/src/008183e0.cpp): self becomes std::__insertion_sort<element*, Pred>; body unchanged in shape.
- 00818c20 (draft, NOT compiled: /opt/fable_lane/sr/sheets/HITLOC_SORT/src/00818c20.cpp): self becomes std::sort<element*, Pred>.
- 00817540: only its name: same body, now the template instance std::__unguarded_insertion_sort_aux<element*, element, Pred> with the element in the anonymous namespace.
- 008182e0 (draft, NOT compiled: /opt/fable_lane/sr/sheets/HITLOC_SORT/src/008182e0.cpp): rename the row-local namespace N008182e0 away: element and predicate into "namespace { }", the algorithms into "namespace std"; move #include "engine/C3DVector.h" and struct CHitLocation out to global scope.
- 00817950 (draft, NOT compiled: /opt/fable_lane/sr/sheets/HITLOC_SORT/src/00817950.cpp): the element and predicate into "namespace { }", __make_heap and __adjust_heap as STLport templates in std, explicit instantiation at the end.

## Settled: do not decide again
- The callee is file-local in retail (anonymous namespace). The /ALTERNATENAME generator binds an anonymous-namespace reference to the ONE defined symbol that is equal once the ?A0x hash is blanked, so the declaration only has to be right apart from the hash. A hash written in this sheet is a placeholder: tables take the hash of the compiled object.
- All seven names are instances over a type of the anonymous namespace: they are pick-any template instances in retail too, and the hash-blanked spellings meet through the alias table.
- 00817540 is a free global function at HEAD; its caller 00818c20 is the only binder. Its edit is the element/predicate into "namespace { }", the function into std as a template with an explicit instantiation (the landed 00808120 is the same function over another element: copy its frame).
- End state (a later kit, not this one): one compile unit in the B_GETEVENT_1 form. Same unit as HITLOC_BEST (CTCHitLocations, hash 5ebd2a70).

## Read or inferred
- Read: every row of the sheet except the body of 00817540.
- Inferred: that the memberwise element copy in 008183e0 gives the +0x10 induction register (the neighbour 00818240 has the same element).

STATUS: READY TO TRY (008183e0 and 00818c20 are new texts; 008182e0, 00817950, 00817540 are name-only)
