// CRenderManagerCore::DrawCurrentBuffersAsIndexedTris(const CTexture**, ...) -- select the textures, then draw
// Leaf: ?DrawCurrentBuffersAsIndexedTris@CRenderManagerCore@@QAEXPAPBVCTexture@@KKKKK@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A0AB50. Name: FableWin.pdb and Ego_r.pdb.
#define FABLE_RETAIL_CRENDERMANAGERCORE
#define FABLE_RETAIL_CRENDERMANAGERCORE_DRAWASINDEXEDTRIS_TEXTURES
#define FABLE_RETAIL_CTEXTURE
#define FABLE_RETAIL_CRENDERMANAGERCORE_FORCEINLINE_HELPERS
#define FABLE_RETAIL_CMATRIX3X4
#include "engine/CMatrix3x4.h"
#include "engine/CTexture.h"
#include "engine/IDirect3DDevice9.h"
#include "engine/CRenderManagerCore.h"
void CRenderManagerCore::DrawCurrentBuffersAsIndexedTris(const CTexture** textures, unsigned long noTextures, unsigned long minVertexIndex,
    unsigned long vertexCount, unsigned long startIndex, unsigned long triangleCount)
{
    for (unsigned long i = 0; i < noTextures; ++i)
        AttachTextureToStage(i, textures[i]);
    RealiseRenderState();
    PD3DDevice->DrawIndexedPrimitive(4 /* D3DPT_TRIANGLELIST */, 0, minVertexIndex, vertexCount, startIndex, triangleCount);
}