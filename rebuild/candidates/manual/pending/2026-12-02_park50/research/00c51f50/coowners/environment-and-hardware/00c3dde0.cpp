#define FABLE_RETAIL_CCODACONTEXT_PROCESS
#define FABLE_RETAIL_CCODACONTEXT_SETERROR
#define FABLE_RETAIL_CCODACONTEXT_CREATE3D
#define FABLE_RETAIL_CODA_ENVIRONMENT_FACTORY
#include "engine/CCodaContext.h"
#include "engine/CodaEnvironment.h"

CCodaEnvironment* CCodaContext::CreateEnvironment()
{
    CCodaEnvironment* environment = 0;
    if (m_nMaxEnvironments > 0)
        environment = static_cast<CCodaEnvironment*>(m_Environments.GetFree());
    else if (m_nMaxEnvironments == -1)
        environment = new CCodaEnvironment;
    else
        CODA.SetError(-9);
    if (!environment)
        return 0;
    int error = environment->Create();
    if (error) {
        CODA.SetError(error);
        ReleaseEnvironment(environment);
        environment = 0;
    }
    if (m_nMaxEnvironments > 0)
        m_Environments.RemoveFree();
    m_Environments.Add(environment);
    return environment;
}
