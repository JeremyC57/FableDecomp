# 00816410 NHitLocations::CPhysicalPrimitiveCylinder::GetClosestPointToPos2D (B12B run 2)

Best: v/v2.cpp, `// Flags: /Gr`, DIFFER(1180v1174), 22 hunks. Grades: 3 (b0, v1, v2).

v2 has the same 353 instructions as retail, in the same order except:
1. frame 0x6c v retail 0x60 (retail: 8 slots, `mag` lives in the owner parameter slot);
2. the store order of the `closest_pos(pos)` copy (around insn 170);
3. IsNonZero load order: retail `fld [ecx+4]; fld [ecx]; ...; fld st0; fmul st1; fld st2; fmul st3`, v2 loads X first.

Source of v2 from the FableWin listing at 0x024E4760 (fw.txt; tools/fwnames.py names the thunks)
plus PDB locals (ellipse_centre, min_amp, max_amp, ax_maj, ax_min, vec_x, vec_y, out_vector,
roots, closest_pos, thet1/2, extreme_pos1/2). Includes the landed 008185b0 TU (GetRootsNumerically
template, the anonymous functor, GFSin/GFCos) and `#pragma intrinsic(sqrt)`.

Frame finding (pk traces in pk/): base and top each take their own slot because their address
reaches the out-of-line GetCylinderBaseAndTop declaration. DIAGNOSTIC ONLY v/x1.cpp (a stand-in
noinline body; not landable) gives 1174 bytes but frame 0x54: unexposing both over-shrinks.
Retail frame needs exactly one 12-byte slot to become shareable.

## Run 2, later: v3 (best) DIFFER(1174v1174), 4 grades
v/v3.cpp: shared headers only (no local CTCPhysicsBase / CThingCreatureBase copies; local NHitLocations::CPhysicalPrimitiveCylinder
model, no header exists, derived from engine/NHitLocations_CPhysicalPrimitiveBase.h), the real body of the same-source callee
GetCylinderBaseAndTop 0x008158D0 defined ahead of this function (the in-TU copy is BYTE-IDENTICAL to retail 0x008158D0, 460 bytes,
copydiff `same True`), and C3DVECTOR_ISNONZERO_ORIGINAL_YXZ (FableWin donor 0x01B4F100 order).
- Frame fixed: base reaches GetDummyObject (escapes), top is only assigned (shares a slot) -> 0x60. Probes x2a/x2b (diagnostic only)
  showed exactly this split; the real body reproduces it.
- IsNonZero fixed by the YXZ opt-in (several IsNonZero opt-ins tie; this one cites the FableWin donor).
- One residue left: `mov edx,[esp+0x60]` (roots._M_finish for `roots.size()==2`) is scheduled after the first closest_pos store in ours,
  after all three stores in retail (0x00816669). Insensitive to: copy-ctor opt-ins (ORIGINAL_COPY_FORMAL, CTCTARGETINGAI_ATTACK), the
  compare spelling (`2 == size()`, `== 2u`), `= pos` vs `(pos)`, escaping closest_pos or roots (y6/y7), removing the explicit
  instantiation (z20). An opaque roots template (z24) breaks the frame, so the roots body must stay visible. FableWin has an
  ASSERT(roots.size()==2) between the call and the copy (debug only). Looks like an in-block list-scheduler tie; left open.
- Headers: no overlay needed (all opt-ins exist). No NAME_FIXES.
- v3 regraded once (grade 5) with the full fg output in exp/v3_fg.txt: of its 7 hunks, 5 are fg.py normalisation artifacts
  (fg's norm() turns a bare `0` immediate into REL on OUR side only when the bytes hold 00000000, so identical
  `mov dword ptr [..], 0` lines show as `replace`). The real residue is the single insert/delete pair: `mov edx,[esp+0x60]`.
