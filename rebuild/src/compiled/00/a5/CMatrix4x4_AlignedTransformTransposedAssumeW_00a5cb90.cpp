// CMatrix4x4::AlignedTransformTransposedAssumeW(const C4DVector*, C4DVector*, unsigned long, float) const -- transform count aligned vectors by the transposed matrix with W taken as w (SSE four at a time when available, x87 for the rest)
// Retail-asm: 0x00A5CC1B `mov eax,[ebp-24h]` + 0x00A5CC24 `movaps xmm0,[eax]` .. 0x00A5CD03 `movlps xmm0,[eax]` .. 0x00A5CE05 `jne` (the GF_SSE_MATRIX_ALIGNED_TRANSFORM_TRANSPOSED_ASSUME_W
//   block of engine/CMatrix4x4TransformSSE.h: every pointer re-read from a frame word, fixed xmm schedule, esi / edi / ecx clobbered behind the compiler); the row has no asm of its own.
// Name: Ego_r.pdb + FableWin.pdb ?AlignedTransformTransposedAssumeW@CMatrix4x4@@QBEXPBVC4DVector@@PAV2@KM@Z; reloc-bound from CParticleSimulation::ApplyDragging 0x00ADF300.
// Flags evidence: /Zi -- the realigned ebx frame copies the return address (0x00A5CB9D `mov ebp,[ebx+4]` / 0x00A5CBA0 `mov [esp+4],ebp`, `sub esp,8`); VC7.1 emits that
//   copy only when the TU carries debug information (measured: without /Zi `push ecx` and no copy, 832v847).
// Shape: x87 remainder = the inline TransformTransposedAssumeW(const C4DVector&, C4DVector&, float) of engine/CMatrix4x4.h; the two empty constructors run through `vector constructor iterator`.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A5CB90, 847 bytes, `ret 10h`, `and esp,-16` frame.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00a5cb90 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// CMatrix4x4::AlignedTransformTransposedAssumeW(const C4DVector*, C4DVector*, unsigned long, float) const -- transform count aligned vectors by the transposed matrix with W taken as w (SSE four at a time when available, x87 for the rest)
// Leaf: ?AlignedTransformTransposedAssumeW@CMatrix4x4@@QBEXPBVC4DVector@@PAV2@KM@Z
// Flags: /O2 /Oy /W3 /Z7
// Retail-asm: 0x00A5CC1B `mov eax,[ebp-24h]` + 0x00A5CC24 `movaps xmm0,[eax]` .. 0x00A5CD03 `movlps xmm0,[eax]` .. 0x00A5CE05 `jne` (the GF_SSE_MATRIX_ALIGNED_TRANSFORM_TRANSPOSED_ASSUME_W
//   block of engine/CMatrix4x4TransformSSE.h: every pointer re-read from a frame word, fixed xmm schedule, esi / edi / ecx clobbered behind the compiler); the row has no asm of its own.
// Name: Ego_r.pdb + FableWin.pdb ?AlignedTransformTransposedAssumeW@CMatrix4x4@@QBEXPBVC4DVector@@PAV2@KM@Z; reloc-bound from CParticleSimulation::ApplyDragging 0x00ADF300.
// Flags evidence: /Zi -- the realigned ebx frame copies the return address (0x00A5CB9D `mov ebp,[ebx+4]` / 0x00A5CBA0 `mov [esp+4],ebp`, `sub esp,8`); VC7.1 emits that
//   copy only when the TU carries debug information (measured: without /Zi `push ecx` and no copy, 832v847).
// Shape: x87 remainder = the inline TransformTransposedAssumeW(const C4DVector&, C4DVector&, float) of engine/CMatrix4x4.h; the two empty constructors run through `vector constructor iterator`.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A5CB90, 847 bytes, `ret 10h`, `and esp,-16` frame.
#define FABLE_RETAIL_CMATRIX4X4
#define FABLE_RETAIL_CMATRIX4X4_FROMMATRIX3X4
#define FABLE_RETAIL_CMATRIX4X4_ALIGNEDTRANSFORMTRANSPOSEDASSUMEW
#include "engine/CMatrix4x4.h"
// /Z7 retains the debug frame, just as /Zi on the original standalone unit.
// Shared with the box test so the same PDB-named method is selected in either link order.
#define FABLE_RETAIL_MATRIX_ALIGNED_TRANSPOSE_MEMBER_PASS33
#include "engine/CMatrix4x4AlignedTransformTransposedAssumeW.h"
namespace {
template<class T> struct MatrixTransform {
    typedef void (T::*Transform)(const C4DVector*, C4DVector*, unsigned long, float) const;
    static Transform Member() { return &T::AlignedTransformTransposedAssumeW; }
};
template struct MatrixTransform<CMatrix4x4>;
}
