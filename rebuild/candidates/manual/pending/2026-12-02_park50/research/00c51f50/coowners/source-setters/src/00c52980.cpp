// Leaf: ?SetEAXParams@CCodaEAX@@QAEHPBU_GUID@@HPAXH@Z
#define FABLE_RETAIL_CCODAEAX_DISPATCH
#define FABLE_RETAIL_CCODACONTEXT_PROCESS
#define FABLE_RETAIL_CCODAEAX_SOURCE_BINDERS
#define FABLE_RETAIL_CCODAEAX_SOURCE_PROPERTY
#define FABLE_RETAIL_CODA_ENVIRONMENT_FACTORY
#define FABLE_RETAIL_CCODACONTEXT_CREATE3D
#define FABLE_RETAIL_EAX_HARDWARE_DISPATCH
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#include "engine/CCodaEAX.h"
#include "engine/CCodaContext.h"
#include "engine/CSalPlatform.h"
#include "engine/CEAXListener.h"

int CCodaEAX::SetEAXParams(const GUID* set, int id, void* data, int size)
{
    int result = 0;
    switch (m_iMode) {
    case EAX_SW: {
        if (!m_pEnvFX) {
            m_pEnvFX = CODA.CreateEnvironment();
            m_pEnvFX->SetParams(m_EnvState);
            m_pEnvFX->Commit();
        }
        _CHANGES* changes = 0;
        result = m_pEAXListener->EAX4FXSlot(0, id, data, size, &changes);
        ProcessChanges(changes, 0);
        break;
    }
    case EAX_HW:
        result = CODA.GetSal().EAXSet(set, id, data, size);
        break;
    }
    return result;
}
