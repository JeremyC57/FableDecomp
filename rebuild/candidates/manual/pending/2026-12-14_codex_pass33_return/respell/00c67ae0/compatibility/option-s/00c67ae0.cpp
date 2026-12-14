// Leaf: ?SetEAX4ContextAll@CEAXListener@@AAEHPAU_EAXCONTEXTPROPERTIES@@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CEAXLISTENER_PRIMARY_FX_SLOT
#define FABLE_RETAIL_CEAXBUFFER_CTOR_PASS23
#include "engine/CEAXListener.h"
#include <string.h>

extern "C" inline int IsEqualGUID(const GUID& a, const GUID& b)
{
    return !memcmp(&a, &b, sizeof(GUID));
}

// Joint owner for 00C645D0. Do not link a second setter object.
int CEAXListener::SetEAX4ContextDistanceFactor(float value)
{
    if (value < 1.175494351e-38f || value > 3.402823466e+38f)
    {
        SetEAX4ErrorCode(-2);
        return -3;
    }
    if (value != m_Source.eax4Context.flDistanceFactor)
    {
        m_Source.eax4Context.flDistanceFactor = value;
        m_dwEAX3Changes |= 0x2000000;
    }
    return 0;
}
int CEAXListener::SetEAX4ContextAll(EAXCONTEXTPROPERTIES* value)
{
    if (value->flAirAbsorptionHF < -100.0f || value->flAirAbsorptionHF > 0.0f
        || value->flHFReference < 1000.0f || value->flHFReference > 20000.0f
        || !(IsEqualGUID(value->guidPrimaryFXSlotID, EAXPROPERTYID_EAX40_FXSlot0)
             || IsEqualGUID(value->guidPrimaryFXSlotID, EAXPROPERTYID_EAX40_FXSlot1)
             || IsEqualGUID(value->guidPrimaryFXSlotID, EAXPROPERTYID_EAX40_FXSlot2)
             || IsEqualGUID(value->guidPrimaryFXSlotID, EAXPROPERTYID_EAX40_FXSlot3)
             || IsEqualGUID(value->guidPrimaryFXSlotID, EAX_NULL_GUID)))
    {
        SetEAX4ErrorCode(-2);
        return -3;
    }
    int result = SetEAX4ContextPrimaryFXSlotID(value->guidPrimaryFXSlotID);
    if (result < 0)
        return result;
    result = SetEAX4ContextDistanceFactor(value->flDistanceFactor);
    if (result < 0)
        return result;
    result = SetEAX4ContextAirAbsorptionHF(value->flAirAbsorptionHF);
    if (result < 0)
        return result;
    return SetEAX4ContextHFReference(value->flHFReference);
}
