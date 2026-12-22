// CSalPlatform::ReleaseReverb(CSalReverb* pReverb) -- release and delete the platform reverb
// Leaf: ?ReleaseReverb@CSalPlatform@@QAEXPAVCSalReverb@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C3E730.
// Identity: GameCODA 2.10 SDK CODAApi.lib defines the symbol; called by CCodaEnvironment::Release 0x00C40800 with the environment's reverb, as in the SDK.
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CCODACONTEXT_LIFETIME
#define FABLE_RETAIL_CCODAOBJECTLIST_CDTOR
#define FABLE_RETAIL_CSALPLATFORM_REVERB_EAX
#include "engine/CSalPlatform.h"
#include "engine/CSalOpenALReverb.h"

void CSalPlatform::ReleaseReverb(CSalReverb*)
{
    m_pReverb->Release();
    if (m_pReverb)
        delete m_pReverb;
    m_pReverb = 0;
}
