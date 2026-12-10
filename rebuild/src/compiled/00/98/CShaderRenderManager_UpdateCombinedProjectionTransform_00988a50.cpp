// CShaderRenderManager::UpdateCombinedProjectionTransform() -- world x view, then x projection (both AlignedSetMultiplyTransposed), into
// CombinedProjectionMatrix; upload it (4 registers) at the current vertex-shader layout's CombinedProjectionMatrix offset; clear the
// combined-projection update flag.
// Leaf: ?UpdateCombinedProjectionTransform@CShaderRenderManager@@AAEXXZ
// Retail: 0x00988A50, private thiscall. Identity: Ego_r.pdb 0x00AE50F0 / FableWin.pdb 0x03036CC0 (same spelling). Statement order:
//   FableWin debug 0x03036CC0 (CMatrix4x4 local, AlignedSetMultiplyTransposed(WorldMatrix, ViewMatrix), CombinedProjectionMatrix
//   .AlignedSetMultiplyTransposed(local, ProjectionMatrix), GetD3DDevice()->SetVertexShaderConstantF(layout +0x74 Offset,
//   &CombinedProjectionMatrix.E11, 4), the debug-only D3D result check, UpdateFlags &= ~0x80); the sibling UpdateLocalisedSphereMapping
//   0x00988E80 is the landed model (same TU, same shared helpers).
// Flags: none
// Retail-asm: 0x00988A94..0x00988B75 `movaps xmm0, xmmword ptr [edx]` ... `shufps xmm4, xmm4, 0` ... `mulps xmm4, xmm0` ... `addps xmm4, xmm6` ;
//   `movaps xmmword ptr [edi + 0x30], xmm4` (world x view) and 0x00988C56..0x00988D37 (x projection): the shared aligned SSE matrix
//   multiply GF_SSE_MATRIX_MULTIPLY (engine/CMatrix4x4AlignedSSE.h), expanded twice through AlignedSetMultiply. FABLE_PORTABLE selects its
//   C++ twin.
// Plain/intrinsic attempts (ASM_RULES rule 4): engine/CMatrix4x4AlignedSSE.h's intrinsic table (chunk 748: _mm_load_ps / _mm_mul_ps /
//   _mm_shuffle_ps / _mm_store_ps, /arch:SSE and SSE2) -- intrinsics keep `this` in ecx and pick their own xmm registers; the HEAD row's
//   intrinsic spelling grades DIFFER(1048v978). The landed siblings 0x00988E80 / 0x00989230 (same helper, same class) rest on the same table.
// Inline-budget: AlignedSetMultiplyTransposed expands twice (SIMD flag tests at 0x00988A59 / 0x00988C20); FABLE_RETAIL_CMATRIX4X4_SETMULTIPLYTRANSPOSED_FORCEINLINE
//   is the existing opt-in the sibling 0x00988E80 uses.
// Span: retail's body is 978 bytes (ret at 0x00988E21, int3 padding after); the catalog's 975 stops before `mov esp,ebp / pop ebp / ret`.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CVERTEXSHADERCONSTANTLAYOUT
#define FABLE_RETAIL_CMATRIX4X4
#define FABLE_RETAIL_CMATRIX4X4_ELEMENT_ACCESS
#define FABLE_RETAIL_CMATRIX4X4_ALIGNEDSETMULTIPLY_ACCESSORS
#define FABLE_RETAIL_CMATRIX4X4_ALIGNEDSETMULTIPLY_EGOD
#define FABLE_RETAIL_CMATRIX4X4_SIMD_ORIGINAL_FLAG
#define FABLE_RETAIL_CMATRIX4X4_SETMULTIPLYTRANSPOSED
#define FABLE_RETAIL_CMATRIX4X4_SETMULTIPLYTRANSPOSED_FORCEINLINE
#define FABLE_RETAIL_SHADER_DEVICE_GETTER_SPHERE_PASS31
#include "engine/CShaderRenderManager.h"

void CShaderRenderManager::UpdateCombinedProjectionTransform()
{
#ifdef _MSC_VER
    __declspec(align(16))
#elif defined(__GNUC__)
    __attribute__((aligned(16)))
#endif
    CMatrix4x4 wvmatrix;
    wvmatrix.AlignedSetMultiplyTransposed(WorldMatrix, ViewMatrix);
    CombinedProjectionMatrix.AlignedSetMultiplyTransposed(wvmatrix, ProjectionMatrix);
    typedef long HRESULT;
    HRESULT hr = GetD3DDevice()->SetVertexShaderConstantF(
        CurrentVSConstantLayout->CombinedProjectionMatrix.Offset, &CombinedProjectionMatrix.E11, 4);
    UpdateFlags &= ~0x80;
}
