// 00988e80 CShaderRenderManager::UpdateLocalisedSphereMapping
// Leaf: ?UpdateLocalisedSphereMapping@CShaderRenderManager@@AAEXXZ
// Flags: none
// Leaf identity: both donor PDBs and the call from PrepareForRender identify this private member.
// Retail-asm: 0x00988ED3..0x00988F13 `movaps xmm0, xmmword ptr [edx]` ... `shufps xmm4, xmm4, 0` ... `mulps xmm4, xmm0` ... `addps xmm4, xmm6` ;
//   `movaps xmmword ptr [edi], xmm4`: the shared aligned SSE matrix-vector multiply expanded in place. FABLE_PORTABLE selects its C++ twin.
// Plain/intrinsic attempts (ASM_RULES rule 4): engine/CMatrix4x4AlignedSSE.h's intrinsic table (chunk 748: _mm_load_ps / _mm_mul_ps /
//   _mm_shuffle_ps / _mm_store_ps, /arch:SSE and SSE2) -- intrinsics keep `this` in ecx and pick their own xmm registers; the landed
//   sibling 0x00989230 (same helper, same class) rests on the same table.
// Inline-budget: the transposed matrix wrapper expands at 00988ea5. Leaving its existing force-inline opt-in off produces an out-of-line multiply.
// Bracket: grouping the three V products places the second reciprocal-square-root seed in retail order at 00989159. The singly grouped products leave a different scalar matrix path.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CVERTEXSHADERCONSTANTLAYOUT
#define FABLE_RETAIL_CMATRIX4X4
#define FABLE_RETAIL_CMATRIX4X4_ELEMENT_ACCESS
#define FABLE_RETAIL_CMATRIX4X4_ALIGNEDSETMULTIPLY_ACCESSORS
#define FABLE_RETAIL_CMATRIX4X4_ALIGNEDSETMULTIPLY_EGOD
#define FABLE_RETAIL_CMATRIX4X4_SIMD_ORIGINAL_FLAG
#define FABLE_RETAIL_CMATRIX4X4_SETMULTIPLYTRANSPOSED
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_ORIGINAL_COMPONENT_CTOR
#define FABLE_RETAIL_GFFASTONEOVERSQRT_ORIGINAL_UNION
#define FABLE_RETAIL_FLASH_SQRT_SEED_PASS30
#define FABLE_RETAIL_CMATRIX4X4_SETMULTIPLYTRANSPOSED_FORCEINLINE
#define FABLE_RETAIL_C3DVECTOR_NORMALISE_SQUARE_HELPER
#define FABLE_RETAIL_SHADER_DEVICE_GETTER_SPHERE_PASS31
#define FABLE_RETAIL_C3DVECTOR_SQUARE_GROUPED_PASS23
#include "engine/CShaderRenderManager.h"

void CShaderRenderManager::UpdateLocalisedSphereMapping()
{
    if (CurrentVSConstantLayout->SphereMapMatrix.Count >= 2) {
#ifdef _MSC_VER
        __declspec(align(16))
#elif defined(__GNUC__)
        __attribute__((aligned(16)))
#endif
        CMatrix4x4 wvmatrix;
        wvmatrix.AlignedSetMultiplyTransposed(WorldMatrix, ViewMatrix);
        float spheremap_matrix[2][4];
        C3DVector uvect(wvmatrix(0, 0), wvmatrix(0, 1), wvmatrix(0, 2));
        uvect.Normalise();
        spheremap_matrix[0][0] = uvect.X * 0.5f;
        spheremap_matrix[0][1] = uvect.Y * 0.5f;
        spheremap_matrix[0][2] = uvect.Z * 0.5f;
        spheremap_matrix[0][3] = 0.5f;
        C3DVector vvect(-wvmatrix(1, 0), -wvmatrix(1, 1), -wvmatrix(1, 2));
        vvect.Normalise();
        spheremap_matrix[1][0] = ((vvect.X * 0.5f));
        spheremap_matrix[1][1] = ((vvect.Y * 0.5f));
        spheremap_matrix[1][2] = ((vvect.Z * 0.5f));
        spheremap_matrix[1][3] = 0.5f;
        typedef long HRESULT;
        HRESULT hr = GetD3DDevice()->SetVertexShaderConstantF(
            CurrentVSConstantLayout->SphereMapMatrix.Offset, &spheremap_matrix[0][0], 2);
    }
    UpdateFlags &= ~0x8000;
}