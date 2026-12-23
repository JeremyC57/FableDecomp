// CTextureRenderer::CTextureRenderer(LPUNKNOWN, HRESULT*, CTexture*) -- DirectShow video renderer that draws into a texture (own texture when none is given)
// Leaf: ??0CTextureRenderer@@QAE@PAUIUnknown@@PAJPAVCTexture@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A3B510, 113 bytes (+15 int3). thiscall, `ret 0Ch`. VIDEO/RENDER LAYER (DirectShow
//         strmbase + D3D9 texture; replacement candidate).
// Identity: Ego_r.pdb / FableWin.pdb ??0CTextureRenderer@@QAE@PAUIUnknown@@PAJPAVCTexture@@@Z; RTTI .?AVCTextureRenderer@@.
// Callees: CBaseVideoRenderer::CBaseVideoRenderer(REFCLSID, LPCTSTR, LPUNKNOWN, HRESULT*) 0x00CA7360 with CLSID 0x0129D150
//          and name L"Texture Renderer" 0x0129D160 (UNICODE strmbase). Vtables: 0x0129D08C +0x00 (CUnknown), 0x0129D04C +0x0C
//          (IBaseFilter), 0x0129D030 +0x10 (IAMovieSetup), 0x0129D008 +0xE0 (IQualProp), 0x0129CFF0 +0xE4 (IQualityControl).
// Shape: the five vtable stores, init list PVideoSys(0), CreateOwnTexture(false) through one `xor ecx,ecx`; the body stores
//        *phr = S_OK, Texture = texture and sets CreateOwnTexture when no texture was passed.
// Layout: engine/CTextureRenderer.h, opt-in FABLE_RETAIL_STRMBASE_TABLES (the abstract bases AM_NOVTABLE, the overrides of the five tables declared).
// History: landed on CUnknownPart / CBaseFilterPart stand-ins with `struct GUID` (the vtable spelled ??_7CTextureRenderer@@6BCUnknownPart@@@,
//   the base ctor ...ABUGUID@@...); re-authored on the strmbase hierarchy in naming wave 32 (family dshow).
#define FABLE_RETAIL_STRMBASE_TABLES
#include "engine/CTextureRenderer.h"
extern "C" const GUID CLSID_TextureRenderer;                // 0x0129D150

CTextureRenderer::CTextureRenderer(IUnknown* pUnk, long* phr, CTexture* texture)
    : CBaseVideoRenderer(CLSID_TextureRenderer, L"Texture Renderer", pUnk, phr), PVideoSys(0), CreateOwnTexture(false)
{
    *phr = 0;
    Texture = texture;
    if (!texture)
        CreateOwnTexture = true;
}
