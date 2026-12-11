# C32X run d6b: owner 0x00A57140 for the new Option S member 0x00A571A0 (unit REGATE:D6, 2 of 6; lands with runs/d6bn)

The landed row 0x00A57140 `C2DLineF::GetPointOnInfiniteLine` is re-authored in place as the Option S owner of lib_line.obj. Its source is
Codex pass 32's `option-s/rebuild/.../C2DLineF_GetPointOnInfiniteLine_00a57140.cpp`, unchanged:
- the landed body, unchanged;
- then, in retail address order, the body of `C2DLineF::GetPointOnLine` (0x00A571A0);
- three defines and two includes for that body: C2DVECTOR_DIVASSIGN_PASS26, C2DVECTOR_MAGNITUDE_GFFASTSQRT_PASS26, C3DVECTOR_MAGNITUDE2D,
  rebuild_abi.h and C3DVector.h.

## Why
- Built alone, 0x00A571A0 grades DIFFER at 654 bytes: VC7.1 loses EDX across the out-of-line call to GetPointOnInfiniteLine.
- With the callee's genuine non-inline definition in the same TU (both PDBs put both methods in lib_line.obj), the allocation is retail's.
  This is the coordinator's DIFFER(654v654) / LINK_FAIL.

## Gates
- 0x00A57140: MATCH strict and plain, head and new. Landed test unchanged, PASS. Leaf and self unchanged.
- Purity genuine. PDB sets: egor, fablewin.
- **pk (landing form):** 1 EQ / 11 NOADDR. The EQ is the gained GetPointOnLine copy, at 0x00A571A0.
  - Gained-copy check: 0 holds (evidence/GAINED.txt). The NOADDR copies are pick-any inline helpers (sqrt, GFFastSqrt, C2DVector
    operators).
- No includers of this file at base.
- **Callers (evidence/CALLERS_d6b.txt):** all landed callers of both members were compiled at HEAD: GetDist 0x00A57430 / 0x00A57730,
  GetSquaredDist 0x00A57770, CSBIAgents::Process 0x00A87960 and CSBCCorridor::Process 0x00A880C0. Each references the members (`U`) and none
  defines a copy. engine/C2DLineF.h declares both out of line.
- The owner's two COMDATs (90 and 654 bytes) have the same sha1, with relocation fields zeroed, as the thin row's (runs/d6bn).
- **s_unit_check:** OK, DEF checked (runs/d6bn/evidence/S_UNIT_CHECK.txt).
- Tracker: no move. Table, catalog, self, descriptive and debt files: header only.

## Landing order
d6b first, then d6bn, in one landing: d6bn's thin row includes this source.
