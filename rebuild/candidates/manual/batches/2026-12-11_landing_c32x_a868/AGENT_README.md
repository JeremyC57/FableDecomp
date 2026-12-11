# C32X in-place unit A868: respell landed 0x00A86B30's Calculate callee to the PDB spelling

Ruling R-A868-CODEX (coordinator, 2026-12-11): a minimal spelling-only respell of 0x00A86B30. The base is HEAD 3c1bb11b98's text (`orig/`).
Form: BRIEF_FIX1 in-place unit.
- `orig/` holds HEAD's source and test.
- `head/` holds the HEAD payload and `paths.tsv`.
- `rows/00a86b30.cpp` is the new source for the repo path in `head/paths.tsv`:
  `rebuild/src/compiled/00/a8/CPhysicsFacesSegmentBranch_CPhysicsFacesSegmentBranch_00a86b30.cpp`.
- The test is unchanged (none under tests/). There is no header change.

## What changes (evidence/RESPELL.diff)
- HEAD's 0x00A86B30 declares Calculate as a static of its local derived class `CPhysicsFacesSegmentBranch`, with pointer parameters.
  Its object references the stand-in `?Calculate@CPhysicsFacesSegmentBranch@@SI_N...JPAVCPlane@@PAV4@4@Z`.
- The respell moves the declaration to the local base class `CIPhysicsFacesSegmentBase` as a protected static with reference parameters.
  This is the Ego_r.pdb / FableWin.pdb member `?Calculate@CIPhysicsFacesSegmentBase@@KI_N...JAAVCPlane@@AAV4@4@Z` (T3 nf298 entry 10).
- The two calls pass the plane and the two lists by reference, and the callee comment line follows.
- No statement, type layout or other declaration changes. The bytes are the same, because a pointer and a reference to an object
  pass identically, and the declaration changes only the mangled name.

## Grades (vland --recheck-landed; ns = plain, st = LANDVERIFY_STRICT_HEADERS=1 + LANDVERIFY_STRICT_LEAF=1)
```
address   head_ns           head_st        new_ns            new_st         test
00a86b30  RELOCATION_MATCH  HEADER_POLICY  RELOCATION_MATCH  HEADER_POLICY  PASS
```
Strict stays HEADER_POLICY, as at HEAD (pre-existing: the row models six classes locally while engine/ headers exist). Clearing it is
Codex's restructuring onto headers, which the ruling leaves out. RESULTS.tsv reads CHECK only because the strict grade is not a match.
That is no regression: the plain grade, the test and every other gate are unchanged.

## Other gates
- The new object references `?Calculate@CIPhysicsFacesSegmentBase@@KI...` (U symbol) where HEAD referenced the stand-in.
- pk_all on the new object is identical to HEAD's, line for line (1 EQ, 2 NEQ, 7 NOADDR). The two NEQ are pre-existing at HEAD:
  `??_GCIPhysicsFacesSegmentBase` 0x00A85F90 and `??_GCPhysicsFacesSegmentBranch` 0x00A86F60.
- Self symbol unchanged (the ctor). No relabel, no catalog change.
- TABLE_CHANGES.tsv: remove the stand-in line (reloc_bindings line 14139 at HEAD), `?Calculate@CPhysicsFacesSegmentBranch@@SI... 00a868c0 00a86b30`.
  0x00A86B30 was its only witness, and no other source emits the spelling. The PDB spelling is already bound to 00a868c0, with witness 00a86cd0
  (line 17561).
- Tracker: on its own the unit moves nothing (evidence/TRACKER_SIM.tsv: 0 moves). Together with the new row 0x00A868C0 (runs/a868c0) and the
  line removal: 00a868c0 split_fixable -> agree_pdb (runs/a868c0/evidence/TRACKER_SIM_with_A868.tsv).

## Landing order
Land this unit and runs/a868c0 in the same commit: the respell, the new row, and the table removal.
Codex's restructurings are not used (ruling R-A868-CODEX). Its return carries respells for seven landed rows
(`rows/00a868c0/respell/`): 0x009B4A20, 0x00A85F90, 0x00A85FF0, 0x00A86B30, 0x00A86F60, 0x00A87120 and 0x00A87140.
- For 0x00A86B30, Codex's version is a rewrite onto engine/ headers; only the spelling change above is taken from it.
- The other six (rows moved onto `#include` headers, and 0x009B4A20's own Leaf respelt) are not used.
They stay in Codex's return as data.
