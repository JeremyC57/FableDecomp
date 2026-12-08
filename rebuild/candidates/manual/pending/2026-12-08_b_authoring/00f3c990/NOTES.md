# 0x00F3C990 CTriangleStripifier2::FillInPolygons -- B12A run 10 notes

## Identity
- Retail 0x00F3C990 = ?FillInPolygons@CTriangleStripifier2@@AAEXABV?$CArray@G@@ABV?$CArray@V?$CArray@J@@@@0ABV?$CArray@_N@@AAV?$CArray@J@@AAV2@_N@Z
  (rebuild/oracles/reloc_bindings.tsv, called by landed 0x00F3EA50; FableWin.pdb 0x03321ED0, Ego_r name set). The manifest autoname
  `CTriangleStripifier2_GenerateStrips_Part1` is wrong -> NAME_FIXES.tsv.

## Lessons
1. The landed whole-TU file rebuild/src/compiled/00/f3/CTriangleStripifier2_FindBestStartVertex_00f3e120.cpp (Flags /Gr /d2inlT70,
   no /GS) ALREADY defines FillInPolygons (lines 544-642, copy in tu_fillinpolygons.txt). Include-only form t0 (/Gr /d2inlT70 /GS)
   grades DIFFER(1427v1463) 89 hunks = the Codex p11 draft a0 (/GS) -> same residue.
2. Residue gate = the frame: retail `push ebp; mov ebp,esp; and esp,-8; sub esp,6Ch` + cookie (/GS) and ebp-based parameter access;
   ours `sub esp,64h`, esp-based. Everything after (ebp lost as register, slot offsets) follows. No x87 / 64-bit / rep ops in retail.
3. FableWin locals (mod 1090): poly_count, vertex_count, polys_added / verts_cached (CArray<bool>), vert_to_list_pos, per-loop
   vt / vert / best_poly / best_poly_score / pl / poly / score / times_rotated / new_vert_ids (unsigned short[3]) / i / vert2 /
   this_vert / rotated / t1 / t2 / cache_order1 / cache_order2 / temp; second block times_rotated / new_vert_ids / rotated / ...;
   tail block `if (!ignore_cache_checking) { CArray<bool> msk; long sec_poly_count = CalcSectionPolyMask(...); 3 ASSERTs }` is absent
   from retail (no CalcSectionPolyMask call, [ebp+20h] never read). No 8-byte local in FableWin.
4. Probe compiles (NOT grades, not compared with retail; prologue only): ushort/char arrays of 3..256 elements under /GS never align
   the frame; memset intrinsic with a VARIABLE count does (m1), constant count does not (m3); the landed 0x00994230 aligns.
   The row source /FAs listing: CArray<bool> is 12 bytes in the repo model.
5. Ego_d locals (egod_locals.txt via pending/2026-11-18_egod2/lane/egod_locals.py) = FableWin's exactly; no 8-byte local, no larger array.
6. t2 (whole-TU copy + FableWin's first-loop ASSERT(vertex_list[vt] < vert_to_list_pos.size()) in the dead-arm form) and t3 (t2 + VC6
   for-scope macro `if(false){}else for` on all 11 for loops, as FableWin's xor/je/jmp triads show): both DIFFER(1427v1463) 89 hunks,
   prologue unflipped (/Gr /d2inlT70 /GS).
7. Probe m1 listing: the variable-count memset intrinsic aligns the frame with no 8-byte local in the listing (frame = 256 buffer +
   cookie), so VC7.1's `and esp,-8` can come from a codegen path, not only from a local's type. Retail FillInPolygons has no rep/string
   op, so that path is not it either. Unexplained.

## State (run 10, parked)
- Best: v/a0.cpp = Codex p11 draft = the landed TU body (differ/00f3c990_a0.cpp). DIFFER(1427v1463), 89 hunks. 4 grades this run.
- Landing shape (coordinator): the landed 0x00F3E120 file already defines FillInPolygons (lines 544-642) under Flags /Gr /d2inlT70 (no
  /GS); retail FillInPolygons carries a /GS cookie. An include-only row needs the landed file / its flags changed; an own-source row is
  a strong duplicate of that body (FillInTriStrip 0x00F3BDD0 is the precedent).
- Next experiment: find what makes VC7.1 emit `and esp,-8` for a function without 8-byte locals or string ops (c2 frame-alignment
  heuristic): bisect the m1 probe (variable memset) for the deciding IL; then look for the same IL in retail FillInPolygons.
