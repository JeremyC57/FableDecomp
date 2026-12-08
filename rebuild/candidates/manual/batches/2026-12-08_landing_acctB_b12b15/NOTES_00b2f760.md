# 00b2f760 CEnginePrimitiveOcclusionManager::CEnginePrimitiveOcclusionManager -- RELOCATION_MATCH (run 15, B12B), 2 grades
What made it match: FableWin 0x02DC4B70's statement form on the shared header -- every member set in the BODY (not an init list) in
FableWin's order: InvalidateOcclusion, NewSceneFlag, PrimitiveOccludeDelay, LastCameraDirection = C3DVector(1,0,0),
LastCameraPosition.Clear() (?Clear@C3DVector@@QAEXXZ, FableWin callee 0x01D8BC00: retail's Z/Y/X zero stores +0x28/+0x24/+0x20),
MaxCameraAngleStep = 1/6, MaxCameraPositionStep = 4. Symptom fixed: the draft's init-list + C3DVector(0,0,0) form (DIFFER 101v95).
- Headers: engine/CEnginePrimitiveOcclusionManager.h with existing opt-ins FABLE_RETAIL_CENGINEPRIMITIVEOCCLUSIONMANAGER(_SET) and
  engine/C3DVector.h FABLE_RETAIL_C3DVECTOR_CLEAR. No overlay, no new opt-in. Stock flags.
- vt PASS; vland strict: RELOCATION_MATCH PASS, no WARN / RELOC_ lines.
- Pick-any: the TU emits ??_7 (vtable), ??_GCEnginePrimitiveOcclusionManager@@UAEPAXI@Z, ?Clear / ??0 C3DVector COMDATs. None is in
  reloc_bindings.tsv (tools report nothing). Checked ??_G by hand against retail 0x00B2FAF0 (landed row, vtable 0x012A124C slot 0): EQ
  (same 28 bytes; calls ??1CEngineComponent 0x00B59730 and operator delete). The leaf references ??_7 only (data), not ??_G directly.
  C3DVector Clear/ctors have no out-of-line retail copy (inlined everywhere).
