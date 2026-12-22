// CCodaEnvironment::SetParams(const CENVIRONMENT& params) -- copy all parameters and mark every one of them, and the sources, for a commit
// Leaf: ?SetParams@CCodaEnvironment@@QAEXABU_CENVIRONMENT@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C40830, length 45 bytes.
// Identity: called by the EAX listener code 0x00C52980 between CreateEnvironment and Commit. GameCODA 2.10 SDK CODAApi.lib defines the symbol (45 bytes) with the same reference, m_ffSourceCommit.
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CCODACONTEXT_LIFETIME
#define FABLE_RETAIL_CCODAOBJECTLIST_CDTOR
#define FABLE_RETAIL_CCODAENVIRONMENT_LIFETIME
#include "engine/CodaEnvironment.h"

void CCodaEnvironment::SetParams(const CENVIRONMENT& params)
{
    m_Params = params;
    m_ffCommit |= 0xfffff;
    m_ffSourceCommit |= 0x1000000;
}
