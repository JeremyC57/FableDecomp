# Landing fix2_r5 (2026-12-10, account A, agent FIX2): the CShaderRenderManager projection / ambient pair, now byte-exact

Both rows were in the landed catalog but never byte-matched (full scan 2026-12-09); both now carry their PDB symbols on the shared headers.
- 0x00988A50 UpdateCombinedProjectionTransform: DIFFER(1048v975), test TCC_FAIL -> RELOCATION_MATCH PASS non-strict and strict; self respelled
  from the made-up `...@CShaderRenderManagerProjectionView@@AAEXXZ` to `?UpdateCombinedProjectionTransform@CShaderRenderManager@@AAEXXZ`.
  Purity genuine -> retail_asm: the shared GF_SSE_MATRIX_MULTIPLY helper (ASM_RULES), cited in the row. Catalog rebound 975 -> 978 bytes
  first (`rebound_landed.py`, ledger rebuild/oracles/boundary-rebounds.tsv): the body runs to its ret at 0x00988E21, 3 bytes past the old end
  (mov esp,ebp / pop ebp / ret); int3 padding follows. New test.
- 0x00989760 UpdateAmbient (escalated by FIX1 after 24 grades): DIFFER(85v85) -> MATCH PASS non-strict and strict; self respelled from
  `...@CShaderRenderManagerUpdateAmbientView@@QAEXXZ` to `?UpdateAmbient@CShaderRenderManager@@AAEXXZ`. The key was FableWin 0x03038670: it
  calls SetVSColourConstant(index, colour, alpha_override), which builds vect_data[4] and calls SetVSConstants(index, vect_data, 1); the row
  defines both helpers in-TU (0x00989CB0 precedent; pk EQ against SetVSConstants 0x0098B930). Test rewritten for the shared header (FIX1's
  held t3_tccfail include fix is superseded).
- pk: 00988a50 5 inline NOADDR; 00989760 1 EQ + 1 NOADDR; no NEQ. No header, table or T3 change.
