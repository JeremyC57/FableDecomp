// CCodaContext::CreateEAX() -- create the EAX context for the platform; on an error report it and give the object back
// Leaf: ?CreateEAX@CCodaContext@@QAEPAVCCodaEAX@@XZ
// Flags: /O2 /Oy /W3 /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C3DF10, oracle length 188 bytes. Built under /EHsc.
// Identity: GameCODA 2.10 SDK CODAApi.lib defines the symbol with the same calls in the same order: CodaMalloc, HasEAXHardwareSupport, the constructor, CCodaEAX::Create, CODA_Error.
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CCODACONTEXT_LIFETIME
#define FABLE_RETAIL_CCODAOBJECTLIST_CDTOR
#define FABLE_RETAIL_CSALPLATFORM_REVERB_EAX
#define FABLE_RETAIL_CCODAEAX_LIFETIME
#define FABLE_RETAIL_CCODACONTEXT_ENVIRONMENTS
#include "engine/CCodaContext.h"
#include "engine/CSalPlatform.h"
#include "engine/CCodaEAX.h"

// CODA.m_pfnErrorCallback (0x0143BB58 + 0x7C), still under the name that 0x00C3DCD0 also reads it by; both rows change together (README)
typedef void (__stdcall* PFNREPORT_00c3df10)(long error);
extern PFNREPORT_00c3df10 g_pfnReport_0143bbd4;   // 0x0143BBD4

CCodaEAX* CCodaContext::CreateEAX()
{
    CCodaEAX* pEAX = new CCodaEAX(m_pSal->HasEAXHardwareSupport());
    if (!pEAX)
        return 0;
    m_EAX = pEAX;
    int error = pEAX->Create();
    if (error) {
        if (!CODA_Error) {
            CODA_Error = error;
            if (g_pfnReport_0143bbd4)
                g_pfnReport_0143bbd4(error);
        }
        pEAX->Release();
        delete pEAX;
        pEAX = 0;
    }
    return pEAX;
}
