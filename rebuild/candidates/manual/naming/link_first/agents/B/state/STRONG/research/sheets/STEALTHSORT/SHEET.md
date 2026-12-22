# STEALTHSORT: std::sort over const CThing* with CCompare_FurthestFromInitPos2D (CTCStealth unit)

## Names
- 007496b0 ??$__introsort_loop@PAPBVCThing@@PBV1@HVCCompare_FurthestFromInitPos2D@?A0x6d0c1777@@@std@@YIXPAPBVCThing@@00HVCCompare_FurthestFromInitPos2D@?A0x6d0c1777@@@Z (right at HEAD). Sources: Ego_r.pdb (predicate class V, ?A0x.. of the CTCStealth unit); landed caller 00747c70 binds the sort front end as ??$sort@PAPBVCThing@@VCCompare_FurthestFromInitPos2D@?A0x..

## Rows to edit (3; symbols and opt-ins: rows.tsv)
- 00749740 (draft, NOT compiled: /opt/fable_lane/sr/sheets/STEALTHSORT/src/00749740.cpp): self becomes std::sort<const CThing**, CCompare_FurthestFromInitPos2D>, the name its landed caller 00747c70 already binds.
- 00749170: name only: predicate as class in "namespace { }", iterator const CThing**, function as STLport template with explicit instantiation.
- 00748c10: name only: the same three changes.

## Settled: do not decide again
- SAME KIT as sheet HEAP_FURTHEST (SR15): it renames 007483e0 and five neighbours over the same predicate; 00749170 and 00748c10 must bind its new names.
- The callee is file-local in retail (anonymous namespace). The /ALTERNATENAME generator binds an anonymous-namespace reference to the ONE defined symbol that is equal once the ?A0x hash is blanked, so the declaration only has to be right apart from the hash. A hash written in this sheet is a placeholder: tables take the hash of the compiled object.
- The landed 007496b0 is the frame for the two name-only rows (same class text, same __value_type).
- End state (a later kit, not this one): one compile unit in the B_GETEVENT_1 form. Rows: 007496b0 007483e0 00748760 00748b60 00748c10 00749170 00749530 00749740 00747c70 (CTCStealth).

## Read or inferred
- Read: 00749740, 007496b0, head of 00747c70; the selves of 00749170 and 00748c10, not their bodies.
- Inferred: nothing else.

STATUS: READY TO TRY (00749740 new text; 00749170, 00748c10 name-only)
