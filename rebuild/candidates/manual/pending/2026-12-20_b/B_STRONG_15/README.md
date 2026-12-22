# B_STRONG_15: three compile units: callers and homes in one object under their real names

Account B link-first kit (B4, strong-copy rows; sheets MESH, CAMBLD, UNIT_00c3ab20). Built with `respell_batch.py prep / build` (hand row edits;
`logs/B_STRONG_15.tsv`, `logs/HAND.tsv`, `logs/edits.patch`). Built at 4fb8de146c. Gated at 60702875d4.

**Problem.** Each caller here matches retail only when the compiler has seen the body of its callee. The landed callers therefore defined their own strong copy of the callee under a made-up name, and a link never reaches
the home. A declaration alone does not match.

**Fix.** Option S units: the lowest or the constructing row owns the source of the whole unit, and the other rows are thin, a comment block and one include.
Opt-ins that already exist; no header edit.

**Units (11 rows).**

| Unit | Owner | Thin rows | Evidence for one object |
|---|---|---|---|
| C3DMeshFileRootChunk | 0x00A9B030 FindFirstSubMesh() const | 0x00A9B0C0 FindNextSubMesh, 0x00A9B460 CountVertices, 0x00A9B550 CountTriangles | one class; member order of Ego_r.pdb; both counters keep the pointer's words in registers across the call of 0x00A9B0C0, which needs its body |
| CTCCameraPointBuilding | 0x0075D940 GetOwnerBuilding | 0x0075DAA0 IsLeafCriteriaMet | one class; two locals share one frame word, which needs the callee's body |
| CDriverIndexList (libpk) | 0x00C3AB20 SDriverIndexNode::GetKey | 0x00C3AF40 IsEqual, 0x00C3AF70 IsLess, 0x00C3AF90 IsKeyEqual, 0x00C3AFB0 IsKeyLess | neighbours in the vtable 0x012B5530; the only direct callers of the getter |

**Names.**
- 0x0075D940: private and const, returns a `const CThingBuilding*` through its argument, in Ego_r.pdb and FableWin.pdb. 0x0075DAA0 now calls 0x00877C40 by its landed name `NCameraModes::CTools::IsLineOfSight`.
- The mesh rows keep their names (both PDBs); the made-up `GetFirstSubMesh` / `GetNextSubMesh` go.
- libpk is in no PDB name set, so its five names are descriptive (DESCRIPTIVE.tsv, three replaced, two new). The class is the one libpk/CBankProcessor.h has already; `CDriverIndexComparator`, for which there is no evidence, goes.

**Home changes.** None: 0x00A9B030, 0x00A9B0C0, 0x00A9B460, 0x00A9B550, 0x0075D940, 0x0075DAA0 and the five libpk rows stay strong. Only the owner's object goes into a link.

**Parents first.** No owner emitted a strong copy of another landed row at HEAD.

**Link order.** 0x00A9B030, 0x00A9B0C0, 0x0075D940 and 0x00C3AB20 are listed in LINK_BREAKING_OPEN. The other rows are the callers whose private copies keep them from
being reached.

**For A to look at.** These are the first units of this form from the scan (OPTION_S.tsv).

**Follow-up.** The twin group for the sample index list (0x00C3B0B0, 0x00C3B4D0, 0x00C3B500, 0x00C3B520, 0x00C3B540) has the same shape and still uses `CSampleIndexComparator`. 0x007FBE50 keeps the old
spelling of 0x00877C40.

**Proof that the leaves are unchanged.** `logs/leafeq.txt`: every row's leaf against its HEAD object, with the renames of LEAFEQ.tsv, and the pick-any copies that differ from retail
(NEQ) at HEAD and now. Every row grades as at HEAD.
**Copies.** `logs/copies.txt`: comdat_cmp of every copy of a home's symbol in another row of this kit against the home's own object.

**Tests.** `logs/kit_tests.log`. The test texts are the landed ones.
**Moves.** EXPECTED_MOVES.tsv.

## Landing

- Queue subject: land: B_STRONG_15, three compile units with callers and homes under their real names
- Body: 11 rows. The mesh chunk, camera point and libpk index list rows become one unit each, so a link reaches the homes.
