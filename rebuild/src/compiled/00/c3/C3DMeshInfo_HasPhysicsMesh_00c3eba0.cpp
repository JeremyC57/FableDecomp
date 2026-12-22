// CSalPlatform::HasEAXHardwareSupport() const -- true when a hardware layer exists
// Leaf: ?HasEAXHardwareSupport@CSalPlatform@@QBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C3EBA0.
// Identity: GameCODA 2.10 SDK CODAApi.lib defines the symbol; called by CCodaContext::CreateEAX 0x00C3DF10, as in the SDK.
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CCODACONTEXT_LIFETIME
#define FABLE_RETAIL_CCODAOBJECTLIST_CDTOR
#define FABLE_RETAIL_CSALPLATFORM_REVERB_EAX
#include "engine/CSalPlatform.h"

bool CSalPlatform::HasEAXHardwareSupport() const
{
    return m_pHw != 0;
}
