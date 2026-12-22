// CBaseFilter::GetSetupData() -- no setup data: NULL
// Leaf: ?GetSetupData@CBaseFilter@@UAEPAU_AMOVIESETUP_FILTER@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A3BCD0, thiscall.
// Name (descriptive, one source: DirectShow base classes amfilter.h, "virtual LPAMOVIESETUP_FILTER GetSetupData()"): slot 8 of the CTextureRenderer
//   table 0x0129D08C, between landed slots; the SDK header gives the same slot order. No PDB lists it.
#define FABLE_RETAIL_CBASEVIDEORENDERER_SETUP_TAG
#include "engine/CBaseVideoRenderer.h"

AMOVIESETUP_FILTER* CBaseFilter::GetSetupData()
{
    return 0;
}
