// CCodaEnvironment::Release() -- give the reverb back to the platform and mark the sources for a commit
// Leaf: ?Release@CCodaEnvironment@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C40800, length 48 bytes.
// Identity: called by ~CCodaEnvironment 0x00C3CEC0 and CCodaContext::ReleaseEnvironment 0x00C3D6A0. The SDK 2.10 has ?Release@CCodaEnvironment@@ with the same three references: CODA, ReleaseReverb, m_ffSourceCommit (virtual there; no slot of the retail vtable 0x012B5A84 holds this function).
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CCODACONTEXT_LIFETIME
#define FABLE_RETAIL_CCODAOBJECTLIST_CDTOR
#define FABLE_RETAIL_CCODAENVIRONMENT_LIFETIME
#define FABLE_RETAIL_CSALPLATFORM_REVERB_EAX
#include "engine/CodaEnvironment.h"
#include "engine/CCodaContext.h"
#include "engine/CSalPlatform.h"

void CCodaEnvironment::Release()
{
    if (m_pReverb) {
        CODA.GetSal().ReleaseReverb(m_pReverb);
        m_pReverb = 0;
    }
    m_ffSourceCommit |= 0x1000000;
}
