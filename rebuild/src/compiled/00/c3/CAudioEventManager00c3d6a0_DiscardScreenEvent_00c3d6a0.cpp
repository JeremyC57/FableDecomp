// CCodaContext::ReleaseEnvironment(CCodaEnvironment* pEnvironment) -- release it, take it from the list, then keep it as a free object or delete it
// Leaf: ?ReleaseEnvironment@CCodaContext@@QAEXPAVCCodaEnvironment@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C3D6A0, 66 bytes, __fastcall `ret 4`.
// Identity: works on the list at +0x58; called by _CODA_EnvironmentRelease@4 0x00C33990 and by the failure path of CreateEnvironment 0x00C3DDE0. GameCODA 2.10 SDK CODAApi.lib defines the symbol with the same calls in the same order.
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CCODACONTEXT_LIFETIME
#define FABLE_RETAIL_CCODAOBJECTLIST_CDTOR
#define FABLE_RETAIL_CCODAENVIRONMENT_LIFETIME
#define FABLE_RETAIL_CCODACONTEXT_ENVIRONMENTS
#define FABLE_RETAIL_CCODAOBJECTLIST_API
#include "engine/CodaEnvironment.h"
#include "engine/CCodaContext.h"

void CCodaContext::ReleaseEnvironment(CCodaEnvironment* pEnvironment)
{
    pEnvironment->Release();
    m_Environments.Remove(pEnvironment);
    if (m_Environments.GetNumFree() >= 0)
        m_Environments.AddFree(pEnvironment);
    else
        delete pEnvironment;
}
