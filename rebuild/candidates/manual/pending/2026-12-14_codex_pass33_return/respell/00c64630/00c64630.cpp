// Leaf: ?SetEAX4ContextAirAbsorptionHF@CEAXListener@@AAEHM@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CEAXLISTENER_PRIMARY_FX_SLOT
#define FABLE_RETAIL_CEAXBUFFER_CTOR_PASS23
#include "engine/CEAXListener.h"
#include <string.h>


extern "C" inline int IsEqualGUID(const GUID& a, const GUID& b)
{
    return !memcmp(&a, &b, sizeof(GUID));
}

int CEAXListener::SetEAX4ContextAirAbsorptionHF(float value)
{
    if (value < -100.0f || value > 0.0f)
    {
        SetEAX4ErrorCode(-2);
        return -3;
    }
    if (value != m_Source.eax4Context.flAirAbsorptionHF)
    {
        m_Source.eax4Context.flAirAbsorptionHF = value;
        if (m_ListenerSlotID == ~0ul
            || !IsEqualGUID(m_Source.eax4FXSlot[m_ListenerSlotID].guidLoadEffect, EAX_REVERB_EFFECT)
            || !(m_Source.eax4FXSlot[m_ListenerSlotID].ulFlags & 1))
        {
            m_Dest.eax3LP.flAirAbsorptionHF = value;
            m_dwEAX3Changes |= 0x80000;
        }
    }
    return 0;
}
