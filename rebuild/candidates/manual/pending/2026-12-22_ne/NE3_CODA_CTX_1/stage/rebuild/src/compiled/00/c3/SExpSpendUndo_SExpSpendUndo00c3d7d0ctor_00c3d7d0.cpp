// CCodaContext::CCodaContext() -- no platform and no object memory yet, one environment, default listener scales (330 distance units per second)
// Leaf: ??0CCodaContext@@QAE@XZ
// Flags: /O2 /Oy /W3 /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C3D7D0, oracle length 212 bytes. Built under /EHsc.
// Identity: stores the vtable 0x012B5870; called by the static initialiser 0x01224BA0 of CODA (0x0143BB58). GameCODA 2.10 SDK CODAApi.lib defines the symbol; it was SExpSpendUndo (propagated label).
#define FABLE_RETAIL_CCODAOBJECTBASE_INLINE_DTOR
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CCODACONTEXT_LIFETIME
#define FABLE_RETAIL_CCODAOBJECTLIST_CDTOR
#include "engine/CCodaContext.h"

CCodaContext::CCodaContext()
{
    m_nMax2DSources = -1;
    m_nMax3DSources = -1;
    m_nMaxListeners = -1;
    m_pSal = 0;
    m_2DSourceMem = 0;
    m_3DSourceMem = 0;
    m_ffUpdate = 0;
    m_pfnPlayCallback = 0;
    m_PlayCallbackData = 0;
    m_pfnErrorCallback = 0;
    m_fZAxis = 1.0f;
    m_fDistanceUnits = 1.0f;
    m_fDopplerFactor = 1.0f;
    m_fMacroFxFactor = 1.0f;
    m_fRolloffFactor = 1.0f;
    m_nMaxEnvironments = 1;
    m_uiHFReference = 5000;
    m_fDopplerSpeed = 1.0f / 330.0f;
}
