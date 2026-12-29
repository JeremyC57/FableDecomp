// CEngineScreenEffectColourFilter::UpdateUVs() -- recompute the texture coordinates of the four texture-to-back-buffer vertices with a quarter-texel offset for the current back-buffer size
// Leaf: ?UpdateUVs@CEngineScreenEffectColourFilter@@AAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B5A160, length 108 bytes (+ int3 padding). No callees.
// Globals: NEngineInternal::GPDisplayManager @ 0x01436E1C (back-buffer width +0x18c, height +0x190); float pool 0.25f @ 0x0123078C, 1.0f @ 0x0122DED8.
// Layout: engine/CEngineScreenEffectColourFilter.h -- TextureToBackBufferVerts (CTVertexColTex1[4], 0x18-byte vertices with
// U1 at +0x10 and V1 at +0x14) at +0x48, so the UVs land at +0x58/+0x5c, +0x70/+0x74, +0x88/+0x8c, +0xa0/+0xa4.
// Shape: the size is copied as one 8-byte C2DExtentsI local into the frame (both words loaded, then `fild` from the frame), `0.25f / (float)w` gives `fild ; fdivr`;
// the two offsets stay on the x87 stack and `1.0f + dv` / `du + 1.0f` are each computed once (CSE) and stored twice.
#define FABLE_RETAIL_CENGINESCREENEFFECTCOLOURFILTER
#define FABLE_RETAIL_CENGINESCREENEFFECTCOLOURFILTER_MEMBERS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CSURFACE
#define FABLE_RETAIL_CTEXTURE
#define FABLE_RETAIL_CPIXELFORMAT
#define FABLE_RETAIL_CDISPLAYMANAGER
#define FABLE_RETAIL_CDISPLAYMANAGER_PEEKBACKBUFFERRESOLUTION
#include "fable_string.h"
#include "engine/CEngineScreenEffectColourFilter.h"
#include "engine/Direct3D9Types.h"
#include "engine/CDisplayManager.h"
namespace NEngineInternal { extern CDisplayManager* GPDisplayManager; }   // 0x01436E1C, Ego_r.pdb and FableWin.pdb

void CEngineScreenEffectColourFilter::UpdateUVs()
{
    C2DExtentsI size = NEngineInternal::GPDisplayManager->PeekBackBufferResolution();
    float du = 0.25f / (float)size.X;
    float dv = 0.25f / (float)size.Y;
    TextureToBackBufferVerts[0].U1 = du;
    TextureToBackBufferVerts[0].V1 = 1.0f + dv;
    TextureToBackBufferVerts[1].U1 = du + 1.0f;
    TextureToBackBufferVerts[1].V1 = 1.0f + dv;
    TextureToBackBufferVerts[2].U1 = du + 1.0f;
    TextureToBackBufferVerts[2].V1 = dv;
    TextureToBackBufferVerts[3].U1 = du;
    TextureToBackBufferVerts[3].V1 = dv;
}
