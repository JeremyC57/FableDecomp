# B12B run-15 landing, 2026-12-08 (Account B): 0x00A57140 and 0x00B2F760

Both pass under strict headers with no WARN and a passing test, 2 grades each. No header changes; only existing opt-ins are used.

- **0x00A57140 C2DLineF::GetPointOnInfiniteLine: MATCH.**
  - FableWin's statement form: the PDB locals `vector` / `point2D`, a copy of the point, and the Dot-over-Dot quotient passed straight into
    operator*.
  - Opt-ins FABLE_RETAIL_C2DVECTOR and C2DLINEF_POINT_ON_LINE_PASS24.
  - The emitted inline C2DVector COMDATs are unbound, and the leaf has no calls.
- **0x00B2F760 CEnginePrimitiveOcclusionManager::CEnginePrimitiveOcclusionManager: RELOCATION_MATCH.**
  - FableWin's body order: member assignments in the body, not an init list, plus LastCameraPosition.Clear().
  - The emitted ??_G is unbound. It is EQ by hand against the landed retail 0x00B2FAF0, and the leaf references only the vtable.
  - The landed ??_G row 0x00B2FAF0 could become a thin include of this ctor (the NF422 pattern).
