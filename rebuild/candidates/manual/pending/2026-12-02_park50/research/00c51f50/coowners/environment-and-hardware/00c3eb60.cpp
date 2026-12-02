#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_EAX_HARDWARE_DISPATCH
#include "engine/CSalPlatform.h"
#include "engine/CSalHw.h"

int CSalPlatform::EAXSet(const _GUID* set, int property, void* data, int size)
{
    if (m_pHw)
        return m_pHw->EAXSet(set, property, data, size);
    return -9;
}
