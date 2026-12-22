# FPTARGETSORT: __unguarded_insertion_sort over pair<C3DVector, long> (player targeting)

## Names
- 00808120 ??$__unguarded_insertion_sort_aux@PAU?$pair@VC3DVector@@J@std@@U12@VCCompareTargetedPositionsForFirstPersonTargeting@?A0xac790529@@@std@@YIXPAU?$pair@VC3DVector@@J@0@00VCCompareTargetedPositionsForFirstPersonTargeting@?A0xac790529@@@Z. Sources: Ego_r.pdb (?A0x..::CCompareTargetedPositionsForFirstPersonTargeting with the Dinkumware _Insertion_sort instance over pair<C3DVector,long>*); landed caller 00809e40 binds the front end in the STLport form. Class key: V (class) in every name of both PDBs (30 in Ego_r.pdb, 38 in FableWin.pdb, no U).

## Rows to edit (1; symbols and opt-ins: rows.tsv)
- 00808a30 (draft, NOT compiled: /opt/fable_lane/sr/sheets/FPTARGETSORT/src/00808a30.cpp): replace the row-local PairVectorLong by std::pair<C3DVector, long>, the comparator as a class into "namespace { }", both functions as STLport templates in std (text of the landed 00808120).

## Settled: do not decide again
- SAME KIT as sheet HEAP_FPTARGET (SR15): it turns the comparator from struct to class in the other 14 rows, 00808120 and 00809e40 among them. Built alone, this sheet leaves alias misses.
- The callee is file-local in retail (anonymous namespace). The /ALTERNATENAME generator binds an anonymous-namespace reference to the ONE defined symbol that is equal once the ?A0x hash is blanked, so the declaration only has to be right apart from the hash. A hash written in this sheet is a placeholder: tables take the hash of the compiled object.
- End state (a later kit, not this one): one compile unit in the B_GETEVENT_1 form. Rows: 00808a30 00808120 008074a0 00809e40 0080b900 (NPlayerTargeting).

## Read or inferred
- Read: both rows and the binder table.
- Inferred: nothing.

STATUS: READY TO TRY (name-only; one kit with HEAP_FPTARGET)
