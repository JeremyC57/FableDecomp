# r5_combproj: CShaderRenderManager::UpdateCombinedProjectionTransform + UpdateAmbient (agent FIX2)

| address | function | HEAD | new |
|---|---|---|---|
| 0x00988A50 | CShaderRenderManager::UpdateCombinedProjectionTransform | DIFFER(1048v975) TCC_FAIL | RELOCATION_MATCH PASS (ns + st, 978-byte span) |
| 0x00989760 | CShaderRenderManager::UpdateAmbient | DIFFER(85v85) | MATCH PASS (ns + st) |

Both rows drop their local view structs (`CShaderRenderManagerProjectionView`, `CShaderRenderManagerUpdateAmbientView`) for the shared
`engine/CShaderRenderManager.h` and take the PDB leaves (SELF_SYMBOLS.tsv).

0x00988A50: FableWin.pdb debug body 0x03036CC0 gives the order: a CMatrix4x4 local = AlignedSetMultiplyTransposed(WorldMatrix, ViewMatrix),
CombinedProjectionMatrix.AlignedSetMultiplyTransposed(local, ProjectionMatrix), then SetVertexShaderConstantF(layout CombinedProjectionMatrix
.Offset, &CombinedProjectionMatrix.E11, 4), then UpdateFlags &= ~0x80. It uses the same opt-ins as the landed sibling 0x00988E80. The SSE
kernel is the shared GF_SSE_MATRIX_MULTIPLY, so the row grades retail_asm and carries the `// Retail-asm:` citation. Spelling the upload
pointer as `&CombinedProjectionMatrix.E11` rather than `&(0,0)` is what fixes the x87 product order in the second expansion.

Catalog: the retail body is 978 bytes. Its `mov esp,ebp / pop ebp / ret` ends at 0x00988E21 and int3 padding follows; the catalog's 975
cuts those three bytes off. The grade used a work oracle patched to 978. The coordinator runs REBOUNDS.tsv's command (dry run accepted)
before landing, otherwise the row grades as a span mismatch.

0x00989760: FIX1 escalated this row after 24 grades. FableWin 0x03038670 shows the missing piece: UpdateAmbient calls
`?SetVSColourConstant@CShaderRenderManager@@AAEXJABVCRGBFloatColour@@M@Z` (0x030386D0) with (layout->Ambient.Offset, AmbientColour, 1.0f).
That helper builds `float vect_data[4]` and calls SetVSConstants(index, vect_data, 1). The FableWin.pdb locals are index, colour,
alpha_override and vect_data. Retail expands both helpers inline. The row defines them in-TU, which is the CShaderRenderManager.cpp
convention: the SetVSConstants text is row 0x0098B930's, as in 0x00989CB0 and 0x00989230. The flag clear is spelled `~4u` because the
UPDATE_FLAG_AMBIENT enum sits in an opt-in branch this TU does not take.

Tests: 00988a50 is new. It covers both GEnableSIMD arms with exact integer matrices and checks the upload register, count and source
pointer, the flag and an unchanged World. 00989760 is rewritten for the shared header. It replaces FIX1's held t3_tccfail test, which was
written against the view struct this row retires, so that held fix is superseded rather than carried. It checks the register, count and
colour, alpha 1.0, the flag, the zero-count no-op in SetVSConstants and the alpha_override pass-through.

Gates: grade ns and st both clean (evidence/GRADE_*). Purity: 00988a50 genuine -> retail_asm (shared asm helper, cited); 00989760 genuine.
pk: evidence/PKLAND_*. No header change, so no ppid run. No table, name-fix, descriptive-name or T3 change.

Cleanup after landing: the HEAD manual candidates `rebuild/candidates/manual/00/98/CShaderRenderManager_UpdateAmbient_00989760.cpp` and
the 00988a50 pending/differ copies still name the view structs. They are historical and are not built.

Landing order: rebound 00988a50 first, then the two rows plus tests. Independent of r1-r4.
