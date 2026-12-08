# 0x00F3EA50 CTriangleStripifier2::GenerateTriangleListAndStrip (index list) -- MATCHED (B12B 2026-12-08, 5 grades)
What made it match (symptom -> source form), in the landed compiland 0x00F3E120 (the row is include-only of it):
- retail adds poly_order.size() to polys_done in the loop preheader AFTER the zero-trip guard -> polys_done is a per-polygon counter
  (`++polys_done` inside the poly_order loop; VC7.1 replaces it by the closed form), not `polys_done += poly_order.size()` before the loop.
- retail re-reads poly_buffer[i] after vertex_used.resize -> no `vert` local; compare spelled `vertex_used.size() <= poly_buffer[i]`
  (retail `cmp size,vert ; ja`), and vertex_used declared before the loop with the bound written inline as `num_polys * 3`.
FableWin cross-check (debug build, FableWin 0x03325190, fwdis listing $W/fw.txt): polys_done [ebp-0x48] gets +1 at the top of each
poly_order iteration (03325a76..), and the vertex loop compares i with `num_polys*3` computed inline (03325c76: imul ecx,ecx,3), so
there is no num_indices local; the final source follows both (num_indices removed after the match: cmpcopy against the graded
object is SAME 2379/2379, bytes+relocs). FableWin also keeps a dead counter [ebp-0x4c] (zeroed 03325c4b, ++ inside
`if (!vertex_used[...])` at 03325d89, never read; then asserts polys_done == num_polys). Release drops it. Its name comes from
FableWin.pdb AND Ego_d.pdb (proc carved by name, 3912 B; $S/w22/b1208/00651273/tools/carve.py): BPREL32 -0x4c `vertex_count`. The compiland now carries
`long vertex_count = 0;` and `++vertex_count` in the `if` (exp/cu8: SAME 2379/2379 against the graded object; HEAD v cu8 304 SAME / 1 DIFF).
OPEN (names, lander follow-up): both PDBs give every local of this function. The landed compiland uses other names throughout:
 - params: in_list / out_list / out_strip;
 - poly_count, polys_processed_count (= polys_done, -0x48), polys_still_to_add (CArray<bool>), verts_processed (CArray<bool> = vertex_used);
 - global_vertex_to_poly_map / global_vertex_link_map, back_face_toggle, last_strip_vertex;
 - total_cache_misses and section_count, which the compiland does not have;
 - block: vertex_to_poly_map, sec_polys, sec_strip, sec_poly_count, sec_poly_ids, rings, vertex_link_map, vertex_list,
   vertex_to_ring_pos_map, poly_mask, sub_section_to_main_buffer_poly_map, sub_poly_buffer, vertex_to_ring_map, start_vert,
   ignore_cache_checking, n, pl, poly;
 - the last loop's index: id.
A full rename (and the missing dead counters) is a whole-function port of a landed body. I did not do it here: cmpcopy can check it
without a grade.
vt PASS needs the patched object as the third argument (`vt.py 00f3ea50 test exp/cu8.obj`); with no object it LINK_FAILs on the lane.
Hand-back: /opt/fable_lane/w22/b1208/00f3ea50/compiland.patch (to rebuild/src/compiled/00/f3/CTriangleStripifier2_FindBestStartVertex_00f3e120.cpp; full patched copy in
/opt/fable_lane/w22/b1208/00f3ea50/compiland/) + the include-only row /opt/fable_lane/w22/b1208/00f3ea50/00f3ea50.cpp (repo-relative include, flags /Gr /d2inlT70) + test (pending 2026-12-04 fixture).
Safety: the patched and HEAD compilands compiled with /Gr /d2inlT70 differ in exactly one COMDAT (this function); the other 304 are
byte/reloc/selection SAME, so the landed include-only rows (0x00F3B970 .. 0x00F3F890 and 0x00F3E120) are unaffected.
vt PASS (against the patched object; also PASS on HEAD's). Strict vland (lane copy /opt/fable_lane/w22/b1208/00f3ea50/00f3ea50_lane.cpp including the patched compiland by
absolute path): RELOCATION_MATCH PASS, one RELOC_NAME: FillInPolygons -> 0x00F3C990, whose manifest label
'CTriangleStripifier2_GenerateStrips_Part1' is an unlanded placeholder (NAME_FIXES.tsv; 0x00F3C990 is itself a pool-B row).
