// Leaf: ?EAX4Context@CEAXListener@@QAEHKPAXKPAPAU_CHANGES@@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CEAXLISTENER_PRIMARY_FX_SLOT
#define FABLE_RETAIL_CEAXBUFFER_CTOR_PASS23
#include "engine/CEAXListener.h"

int CEAXListener::EAX4Context(unsigned long property, void* value, unsigned long size, _CHANGES** ppEvents)
{
    int result = -3;
    DeleteChangesList();
    switch (property & 0x7fffffff) {
    case 0:
        result = 0;
        break;
    case 1:
        if (value && size >= sizeof(_EAXCONTEXTPROPERTIES))
            result = SetEAX4ContextAll(static_cast<EAXCONTEXTPROPERTIES*>(value));
        break;
    case 2:
        if (value && size >= sizeof(_GUID))
            result = SetEAX4ContextPrimaryFXSlotID(*(const _GUID*)value);
        break;
    case 3:
        if (value && size >= sizeof(float))
            result = SetEAX4ContextDistanceFactor(*(const float*)value);
        break;
    case 4:
        if (value && size >= sizeof(float))
            result = SetEAX4ContextAirAbsorptionHF(*(const float*)value);
        break;
    case 5:
        if (value && size >= sizeof(float))
            result = SetEAX4ContextHFReference(*(const float*)value);
        break;
    case 6:
        if (!value || size < sizeof(long))
            break;
        SetEAX4ErrorCode(-1);
    default:
        result = -3;
        break;
    }
    if (result >= 0 && !(property & 0x80000000)) {
        result = CommitEAX3();
        if (result >= 0)
            *ppEvents = lpChanges;
    }
    return result;
}
