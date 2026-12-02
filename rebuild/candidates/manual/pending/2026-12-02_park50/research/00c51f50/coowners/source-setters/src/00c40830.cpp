// Leaf: ?SetParams@CCodaEnvironment@@QAEXABU_CENVIRONMENT@@@Z
#define FABLE_RETAIL_CCODAEAX_DISPATCH
#define FABLE_RETAIL_CCODACONTEXT_PROCESS
#include "engine/CodaEnvironment.h"

void CCodaEnvironment::SetParams(const _CENVIRONMENT& params)
{
    m_Params = params;
    m_ffCommit |= 0xfffff;
    m_ffSourceCommit |= 0x1000000;
}
