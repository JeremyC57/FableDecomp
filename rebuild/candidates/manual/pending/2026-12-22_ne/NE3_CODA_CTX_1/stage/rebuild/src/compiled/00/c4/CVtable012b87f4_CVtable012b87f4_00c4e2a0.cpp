// CCodaEAX::CCodaEAX(bool bHardwareEAX) -- no environment source and no sources yet; the mode is hardware or software
// Leaf: ??0CCodaEAX@@QAE@_N@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C4E2A0, length 48 bytes.
// Identity: stores the vtable 0x012B87F4; called by CCodaContext::CreateEAX 0x00C3DF10. GameCODA 2.10 SDK CODAApi.lib defines the symbol.
#define FABLE_RETAIL_CCODAOBJECTBASE_INLINE_DTOR
#define FABLE_RETAIL_CCODAEAX_LIFETIME
#include "engine/CCodaEAX.h"

CCodaEAX::CCodaEAX(bool bHardwareEAX)
    : m_pEnvFX(0), m_iMode(bHardwareEAX ? EAX_HW : EAX_SW), m_pSources(0)
{
}
