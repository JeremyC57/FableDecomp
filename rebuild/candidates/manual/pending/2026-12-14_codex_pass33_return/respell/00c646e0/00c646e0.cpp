// Leaf: ?SetEAX4ContextHFReference@CEAXListener@@AAEHM@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CEAXLISTENER_PRIMARY_FX_SLOT
#define FABLE_RETAIL_CEAXBUFFER_CTOR_PASS23
#include "engine/CEAXListener.h"
#include <string.h>


extern "C" inline int IsEqualGUID(const GUID& a, const GUID& b)
{
    return !memcmp(&a, &b, sizeof(GUID));
}

int CEAXListener::SetEAX4ContextHFReference(float value)
{
    if (value < 1000.0f || value > 20000.0f)
    {
        SetEAX4ErrorCode(-2);
        return -3;
    }
    if (value != m_Source.eax4Context.flHFReference)
    {
        m_Source.eax4Context.flHFReference = value;
        if (m_ListenerSlotID == ~0ul
            || !IsEqualGUID(m_Source.eax4FXSlot[m_ListenerSlotID].guidLoadEffect, EAX_REVERB_EFFECT)
            || !(m_Source.eax4FXSlot[m_ListenerSlotID].ulFlags & 1))
        {
            m_Dest.eax3LP.flHFReference = value;
            m_dwEAX3Changes |= 0x100000;
        }
    }
    return 0;
}
