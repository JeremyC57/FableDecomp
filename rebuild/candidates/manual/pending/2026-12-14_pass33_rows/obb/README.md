# 0x00ADE080 C3DBoundingBox::InitialiseFromOBB: bounded intrinsic attempt (2026-12-14)

**Update (2026-12-14): landed** in 84996247fc (kit g09) as grade `retail_asm` through a macro-wrapped `__asm` in a shared header with a
`FABLE_PORTABLE` twin, after the owner allowed the asm header on this evidence. The text below is the record of the attempt.

ASM_RULES rule 2 lets a row go past plain C++ only on retail bytes no VC7.1 C++ or intrinsic spelling emits, cited by address and
instruction; rule 2 also says register choice and scheduling never qualify. Codex ran 75 trials (27 C++, 24 intrinsic, 24 matrix;
`../../2026-12-14_codex_pass33_return/codex_answers/obb/OBB_SHAPES.tsv`): best non-asm size 2745 v 2735; its asm macro form
(OBB_KERNEL.tsv) is 2735.

This pass added four intrinsic spellings of the 40-instruction kernel 0x00ADE334..0x00ADE3B1 in the whole row (`ATTEMPTS.tsv`, sources
`i1.cpp` / `i4.cpp`; VC7.1 RTM 3077, the row's flags, HEAD headers with `<xmmintrin.h>` in place of the asm header): 2745, 2745, a
compile error, 2739. `kernel_retail_v_i4.diff` is the closest one's kernel next to retail: every instruction has an intrinsic, and what
differs is register assignment (retail: center xmm2, min xmm0, max xmm1, one base pointer eax reloaded from `[esp+24h]` at 0x00ADE334),
and order (retail emits both copies of the center before both the add and the sub, VC7.1 interleaves each copy with its op). That is
scheduling and register choice: under rule 2 it is not proof that the original used asm. FableWin's flag that lib_3d_bounding_box.obj's
procedure contains inline asm, and rule 2's "hand SIMD kernels" example, are corroboration only. **Held**: landing it as asm needs an owner
or advisor ruling that this evidence suffices, plus the ASM_RULES review of `engine/C3DBoundingBoxOBBSSE.h` (FABLE_PORTABLE twin and
dual-path test exist in Codex's `codex_answers/obb/`).
