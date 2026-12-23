// CTextureRenderer::~CTextureRenderer() -- DirectShow texture renderer filter destructor: delete the texture when the renderer owns it (inline ~CTexture -> Uninitialise), then ~CBaseVideoRenderer
// Leaf: ??1CTextureRenderer@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A3B970, int3 padding before and after, thiscall, tail `jmp ~CBaseVideoRenderer` 0x00CA7310.
// Identity (proven, two sources): (1) it stores vtable 0x0129D08C (RTTI .?AVCTextureRenderer@@ : CBaseVideoRenderer : CBaseRenderer
//   : CBaseFilter : CUnknown ...) and its sole caller is the scalar deleting destructor 0x00A3BDC0 at slot 3 of that vtable (the
//   CUnknown slot of the virtual dtor), which this TU's ??_G matches (RELOCATION_MATCH); (2) Ego_r.pdb 0x00B96330 / FableWin.pdb
//   0x0320C610 ??1CTextureRenderer@@ with Ego_r members Texture / CreateOwnTexture. Spelling decision: both PDBs spell it QAE
//   (non-virtual) because in those builds CTextureRenderer was a 28-byte class with no base; in retail it derives from
//   CBaseVideoRenderer, whose virtual dtor makes this one virtual, and VC7.1 mangles an implicitly virtual dtor UAE (test-compiled).
// Callees: CTexture::Uninitialise 0x009F9F70 (?Uninitialise@CTexture@@QAEXXZ, via the inline ~CTexture), operator delete
//   0x00BFE9BC, ??1CBaseVideoRenderer@@UAE@XZ 0x00CA7310 (tail).
// Shape: `if (Texture && CreateOwnTexture) delete Texture;`, then the base dtor.
// Layout: engine/CTextureRenderer.h, opt-in FABLE_RETAIL_STRMBASE_TABLES (the overrides that fill the five class tables); CTexture is engine/CTexture.h
//   FABLE_RETAIL_CTEXTURE (inline ~CTexture() { Uninitialise(); }).
#define FABLE_RETAIL_STRMBASE_TABLES
#include "engine/CTextureRenderer.h"
#define FABLE_RETAIL_CTEXTURE
#include "engine/CTexture.h"

CTextureRenderer::~CTextureRenderer()
{
    if (Texture && CreateOwnTexture)
        delete Texture;
}