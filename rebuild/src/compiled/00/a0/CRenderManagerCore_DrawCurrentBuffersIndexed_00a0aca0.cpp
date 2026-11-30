// CRenderManagerCore::DrawCurrentBuffersIndexed(CTexture* const* textures, unsigned long noTextures, unsigned long minVertexIndex, unsigned long vertexCount, unsigned long startIndex, unsigned long primitiveCount) -- attach every texture of the array to its stage, then draw the bound buffers with the primitive type of the selected index buffer
// Leaf: ?DrawCurrentBuffersIndexed@CRenderManagerCore@@QAEXPAPBVCTexture@@KKKKK@Z
// NF547 (2026-11-30; NF545 screen item 1, port_onto_header R522-7, the landed NF150 form of 0x00A0AD40): was ?DrawCurrentBuffersIndexed@CRenderManagerCore_Methods@@QAEXPBQAVCTexture@@KKKKK@Z (a
//   row-local `CRenderManagerCore_Methods` carrier and a row-local IDirect3DDevice9 vtable); now defined on the retail branch of
//   engine/CRenderManagerCore.h (FABLE_RETAIL_CRENDERMANAGERCORE + FABLE_RETAIL_CRENDERMANAGERCORE_FORCEINLINE_HELPERS + FABLE_RETAIL_CRENDERMANAGERCORE_DRAWINDEXED_TEXTURES) with engine/IDirect3DDevice9.h. Ego_r.pdb / FableWin.pdb spelling.
//   The texture array is the PDB `const CTexture**`; AttachTextureToStage is the header's expanded helper (_FORCEINLINE_HELPERS);
//   the declaration is the _DRAWINDEXED_TEXTURES one (landed caller 0x00B65A20); the primitive-type read is the landed 0x00A0AD40 form.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A0ACA0, length 147 bytes (+13 int3 padding).
// Shape: the overload taking a CTexture array; the loop `for (i = 0; i < noTextures; ++i) AttachTextureToStage(i, textures[i])`
// is the inlined AttachTextureToStage (ebx walks CurrentlySelectedTextures +0x3D00, esi the stage, `inc esi` is the
// stage + 1 of the TextureStagesInUse grow). Then the same tail as the landed four-argument overload.
// Callees: CRenderStateManager::RealiseRenderState @ 0x00A058C0; IDirect3DDevice9::SetTexture (slot 65, +0x104);
// IDirect3DDevice9::DrawIndexedPrimitive (slot 82, +0x148) with the primitive type of PSelectedIndexBuffer (+0x3CF4, its +0x0C), read before RealiseRenderState.
#define FABLE_RETAIL_CRENDERMANAGERCORE
#define FABLE_RETAIL_CRENDERMANAGERCORE_FORCEINLINE_HELPERS
#define FABLE_RETAIL_CRENDERMANAGERCORE_DRAWINDEXED_TEXTURES
#include "engine/CRenderManagerCore.h"

void CRenderManagerCore::DrawCurrentBuffersIndexed(const CTexture** textures, unsigned long texture_count, unsigned long minVertexIndex,
                                                   unsigned long vertexCount, unsigned long startIndex, unsigned long primitiveCount)
{
    for (unsigned long i = 0; i < texture_count; ++i)
        AttachTextureToStage(i, textures[i]);
    long primitiveType = *reinterpret_cast<const long*>(PSelectedIndexBuffer->PrimitiveType);
    RealiseRenderState();
    PD3DDevice->DrawIndexedPrimitive(primitiveType, 0, minVertexIndex, vertexCount, startIndex, primitiveCount);
}
