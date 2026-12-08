# B12B landing 2, 2026-12-08 (Account B): 0x00F3EA50 in the stripifier compiland

0x00F3EA50 CTriangleStripifier2::GenerateTriangleListAndStrip (index-list overload, 2379 B) lands as an include-only row of the
original stripifier compiland `rebuild/src/compiled/00/f3/CTriangleStripifier2_FindBestStartVertex_00f3e120.cpp` (account A's
2026-12-04 translation unit, pending/2026-12-04_stripifier_tu), flags `/Gr /d2inlT70` like its siblings. RELOCATION_MATCH +
`00f3ea50_TEST PASS` (strict headers), 5 grades.

The compiland changed in one function only (`compiland_00f3e120.patch`, 25 changed lines), evidenced by FableWin 0x03325190:
`polys_done` is a per-polygon counter inside the poly_order loop (VC7.1 folds it to the closed form after the zero-trip guard),
and the vertex_used loop re-reads `poly_buffer[i]` with the bound written inline as `num_polys * 3` (no `num_indices` / `vert`
locals); the dead `vertex_count` counter carries its PDB name (FableWin.pdb + Ego_d.pdb BPREL32 -0x4c). B12B measured the
patched and HEAD compilands: one COMDAT differs (this function), the other 304 are byte / reloc / selection SAME.

**Recheck of every row the compiland feeds** (strict, `--recheck-landed`, on the patched tree): 0x00F3E120, 0x00F3B970, 0x00F3BA70,
0x00F3CF50, 0x00F3D200, 0x00F3D830, 0x00F3D980, 0x00F3F3A0, 0x00F3F5A0, 0x00F3F820, 0x00F3F890 all RELOCATION_MATCH PASS.

Open for A (naming, `NAME_FIXES_00f3ea50.tsv`, queued as `acctB_b12b2`): the call target 0x00F3C990 is
`?FillInPolygons@CTriangleStripifier2@@...` (Ego_r + FableWin); its catalog label `CTriangleStripifier2_GenerateStrips_Part1`
is a placeholder (the row itself is unlanded). NOTES also lists the PDB local names of this function, which the landed compiland
spells differently (a whole-function respell of a landed body; not done here).
