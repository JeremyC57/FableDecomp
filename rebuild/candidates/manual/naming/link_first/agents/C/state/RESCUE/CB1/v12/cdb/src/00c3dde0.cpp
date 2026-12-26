// CCodaContext::CreateEnvironment() -- take a free environment or allocate one, create its reverb and put it into the list; an error is reported and the object given back
// Leaf: ?CreateEnvironment@CCodaContext@@QAEPAVCCodaEnvironment@@XZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C3DDE0, 291 bytes, thiscall, plain `ret`.
// Identity: works on the list at +0x58 and its limit at +0x78; called by the EAX listener code 0x00C52980. GameCODA 2.10 SDK CODAApi.lib defines the symbol with the same calls in the same order.
#define FABLE_RETAIL_CCODAOBJECTBASE_ARRAY_NEW
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CCODACONTEXT_LIFETIME
#define FABLE_RETAIL_CCODAOBJECTLIST_CDTOR
#define FABLE_RETAIL_CCODAENVIRONMENT_CTOR_DECLARED
#define FABLE_RETAIL_CCODAENVIRONMENT_LIFETIME
#define FABLE_RETAIL_CCODACONTEXT_ENVIRONMENTS
#define FABLE_RETAIL_CCODAOBJECTLIST_API
#define FABLE_RETAIL_CCODAOBJECT_CTOR
#define FABLE_RETAIL_CCODACONTEXT_CREATE3D
#include "engine/CodaEnvironment.h"
#include "engine/CCodaContext.h"

CCodaEnvironment::CCodaEnvironment() : m_pReverb(0) {}   // 0x00C3CEA0

CCodaEnvironment* CCodaContext::CreateEnvironment()
{
    CCodaEnvironment* pEnvironment = 0;
    if (m_nMaxEnvironments > 0) {
        pEnvironment = static_cast<CCodaEnvironment*>(m_Environments.GetFree());
    } else if (m_nMaxEnvironments == -1) {
        pEnvironment = new CCodaEnvironment;
    } else {
        CODA.SetError(-9);
    }
    if (!pEnvironment)
        return 0;
    int error = pEnvironment->Create();
    if (error) {
        CODA.SetError(error);
        ReleaseEnvironment(pEnvironment);
        pEnvironment = 0;
    }
    if (m_nMaxEnvironments > 0)
        m_Environments.RemoveFree();
    m_Environments.Add(pEnvironment);
    return pEnvironment;
}

namespace {   // Fidelity: scaffolding, not retail: CCodaContext::Create, in the same source file of the library, allocates an array of environments, so retail's object has the vector deleting destructor 0x00C3D0F0; the array form stands for it; never called
CCodaEnvironment* MakeArray(unsigned int count) { return new CCodaEnvironment[count]; }
}
