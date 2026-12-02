// Leaf: ?EAXSet@CSalBaseVoice@@UAEHPBU_GUID@@HPAXH@Z
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_CSALSW3D_CALCPARAMS
#define FABLE_RETAIL_CCODAEAX_VOICE_SET_PASS30
#define FABLE_RETAIL_CCODAEAX_SOURCE_BINDERS
#define FABLE_RETAIL_CCODAEAX_SOURCE_PROPERTY
#include "engine/CSalBaseVoice.h"
#include "engine/CCodaContext.h"
#include "engine/CCodaEAX.h"

int CSalBaseVoice::EAXSet(const _GUID* propertySet, int property, void* value, int bytes)
{
    if (IsSoftware())
        return CODA.GetEAX()->SetEAX4Source(property, value, bytes, m_pEAXSource);
    return -9;
}
