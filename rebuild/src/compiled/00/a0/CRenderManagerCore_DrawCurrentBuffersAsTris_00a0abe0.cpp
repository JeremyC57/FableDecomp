// CRenderManagerCore::DrawCurrentBuffersAsTris(CTexture* const* textures, unsigned long noTextures, unsigned long startVertex, unsigned long triangleCount) -- attach every texture of the array to its stage, realise the render states, then draw the bound vertex buffer as a triangle list
// Leaf: ?DrawCurrentBuffersAsTris@CRenderManagerCore@@QAEXPAPBVCTexture@@KKK@Z
// NF547 (2026-11-30; NF545 screen item 1, port_onto_header R522-7, the landed NF150 form of 0x00A0AD40): was ?DrawCurrentBuffersAsTris@CRenderManagerCore_Methods@@QAEXPBQAVCTexture@@KKK@Z (a
//   row-local `CRenderManagerCore_Methods` carrier and a row-local IDirect3DDevice9 vtable); now defined on the retail branch of
//   engine/CRenderManagerCore.h (FABLE_RETAIL_CRENDERMANAGERCORE + FABLE_RETAIL_CRENDERMANAGERCORE_FORCEINLINE_HELPERS + FABLE_RETAIL_CSTATICFONTBANK_RENDER_PASS28) with engine/IDirect3DDevice9.h. Ego_r.pdb / FableWin.pdb spelling.
//   The texture array is the PDB `const CTexture**`; AttachTextureToStage is the header's expanded helper (_FORCEINLINE_HELPERS,
//   the expanded-here form); the declaration is the _CSTATICFONTBANK_RENDER_PASS28 one (landed caller 0x00AB7C20).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A0ABE0, length 127 bytes (+1 int3 padding).
// Shape: the overload taking a CTexture array; the loop `for (i = 0; i < noTextures; ++i) AttachTextureToStage(i, textures[i])`
// is the inlined AttachTextureToStage (ebx walks CurrentlySelectedTextures +0x3D00, esi the stage, `inc esi` is the
// stage + 1 of the TextureStagesInUse grow). Then the same tail as the landed four-argument overload.
// Callees: CRenderStateManager::RealiseRenderState @ 0x00A058C0; IDirect3DDevice9::SetTexture (slot 65, +0x104);
// IDirect3DDevice9::DrawPrimitive (slot 81, +0x144), D3DPT_TRIANGLELIST.
#define FABLE_RETAIL_CRENDERMANAGERCORE
#define FABLE_RETAIL_CRENDERMANAGERCORE_FORCEINLINE_HELPERS
#define FABLE_RETAIL_CSTATICFONTBANK_RENDER_PASS28
#include "engine/CRenderManagerCore.h"

void CRenderManagerCore::DrawCurrentBuffersAsTris(const CTexture** textures, unsigned long texture_count,
                                                  unsigned long start_vertex, unsigned long triangle_count)
{
    for (unsigned long i = 0; i < texture_count; ++i)
        AttachTextureToStage(i, textures[i]);
    RealiseRenderState();
    PD3DDevice->DrawPrimitive(4 /* D3DPT_TRIANGLELIST */, start_vertex, triangle_count);
}
