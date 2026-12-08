# 0x00A5A9D0 std::transform<const C3DVector*, back_insert_iterator<vector<C2DVector> >, CTransformWorldCoordsToPlaneCoords> -- B12B run 17

## What made it match (symptom -> source form)
- The old local-model draft (209v203 / 211v203: the X dot product went through a named local, frame 0x14 v 0x0c) -> the landed
  TU-mates' text on the shared headers: FABLE_RETAIL_C3DVECTOR / _C2DVECTOR / _STLP_BACK_INSERTER, the functor
  `return C2DVector(offset.Dot(*AxisX), offset.Dot(*AxisY));` (0x00A58B50 / 0x00A593F0 text) and STLport's transform, explicitly
  instantiated, /Gr as the TU-mates. RELOCATION_MATCH on the first grade.

## Lessons applied
- A template instance called by landed rows: start from their TU text (they already emit the same COMDAT) before any new idea.
- Per-TU anonymous-namespace hash: the Leaf line carries the PDB's ?A0xfeefc00d (EXTRA_RULES 2026-11-20).

## Self-check
- vt.py PASS (negative copy FAILs). vland strict: RELOCATION_MATCH PASS, no WARN / RELOC_ lines.
- Pick-any: pickany_vs_retail.py: EQ 0x00405C10 (5), 0x00440E60 (14), 0x004416E0 (259; the leaf's callee), 0x004428B0 (58). By hand
  (cmpcopy.py, rel32 masked): back_insert_iterator::operator= EQ 0x00A5A910 (69), functor operator() EQ 0x00A58720 (100). Remaining
  copies (C3DVector ctor / operator- / Dot, C2DVector ctors, __false_type ctor, iterator * / ++, vector helpers) have no binding.
  No NEQ copy.
- Names: _M_insert_overflow is called as the owner row 0x004416E0 spells itself (IAE, __false_type); the 0x00A5A910 caller binding
  (QAE, __true_type) and the 0x00A58720 owner spelling ??RCProjectOntoPlane@@ are stand-ins -> NAME_FIXES.tsv.
- Grades this run: 2 (count_grades.py).
