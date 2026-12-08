# B12B run-3 landing, 2026-12-08 (Account B): 0x00816410

0x00816410 NHitLocations::CPhysicalPrimitiveCylinder::GetClosestPointToPos2D: RELOCATION_MATCH + `00816410_TEST PASS` (strict headers, `/Gr`,
no vland warning), 11 grades; a mutant fails the test. Route (NOTES_00816410.md): the same-source callee GetCylinderBaseAndTop's real body in
the TU (its in-TU copy is byte-identical to retail 0x008158D0), the existing C3DVECTOR_ISNONZERO_ORIGINAL_YXZ opt-in, and one grouping bracket
`vec_x.Dot(vec_x) - (vec_y.Dot(vec_y))` (`// Bracket:` line; owner 2026-11-19 rule) that moves VC7.1's 81-tuple scheduling cut so
`mov edx,[esp+0x60]` lands at retail 0x00816669. `tools/`: B12B's scheduling-region trace scripts.
Pick-any (booked in the row): `??0?$_Vector_base@MV?$allocator@M@std@@@std@@QAE@IABV?$allocator@M@1@@Z` bound at 0x00450E3A, NEQ, not
leaf-referenced; the landed 0x008185B0 object already emits the same copy (existing debt).
