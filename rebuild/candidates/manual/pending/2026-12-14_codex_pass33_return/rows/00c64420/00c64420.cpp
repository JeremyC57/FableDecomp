// Flags: /O2 /Oy /W3
// Leaf: ?SetEAX4ContextPrimaryFXSlotID@CEAXListener@@AAEHU_GUID@@@Z
#define FABLE_RETAIL_CEAXLISTENER_PRIMARY_FX_SLOT
#define FABLE_RETAIL_CEAXBUFFER_CTOR_PASS23
#include "engine/CEAXListener.h"
#include <string.h>

extern "C" inline int IsEqualGUID(const GUID& a, const GUID& b)
{
    return !memcmp(&a, &b, sizeof(GUID));
}

int CEAXListener::SetEAX4ContextPrimaryFXSlotID(GUID guidPrimaryFXSlotID)
{
    unsigned long ulSlotID;
    if (IsEqualGUID(guidPrimaryFXSlotID, EAXPROPERTYID_EAX40_FXSlot0))
        ulSlotID = 0;
    else if (IsEqualGUID(guidPrimaryFXSlotID, EAXPROPERTYID_EAX40_FXSlot1))
        ulSlotID = 1;
    else if (IsEqualGUID(guidPrimaryFXSlotID, EAXPROPERTYID_EAX40_FXSlot2))
        ulSlotID = 2;
    else if (IsEqualGUID(guidPrimaryFXSlotID, EAXPROPERTYID_EAX40_FXSlot3))
        ulSlotID = 3;
    else if (IsEqualGUID(guidPrimaryFXSlotID, EAX_NULL_GUID))
        ulSlotID = ~0ul;
    else {
        SetEAX4ErrorCode(-2);
        return -3;
    }

    if (!IsEqualGUID(m_Source.eax4Context.guidPrimaryFXSlotID, guidPrimaryFXSlotID)) {
        m_Source.eax4Context.guidPrimaryFXSlotID = guidPrimaryFXSlotID;
        m_ListenerSlotID = ulSlotID;
        m_dwEAX3Changes |= 0x04000000;
        if (m_ListenerSlotID == ~0ul ||
            !IsEqualGUID(m_Source.eax4FXSlot[m_ListenerSlotID].guidLoadEffect, EAX_REVERB_EFFECT)) {
            m_Dest.eax3LP.lRoom = -10000;
            m_Dest.eax3LP.flAirAbsorptionHF = m_Source.eax4Context.flAirAbsorptionHF;
            m_Dest.eax3LP.flHFReference = m_Source.eax4Context.flHFReference;
            m_dwEAX3Changes |= 0x00180008;
        } else if (m_Source.eax4FXSlot[m_ListenerSlotID].ulFlags & 1) {
            memcpy(&m_Dest.eax3LP, &m_Source.eax4LPSlot[m_ListenerSlotID], sizeof(m_Dest.eax3LP));
            m_Dest.eax3LP.lRoom += m_Source.eax4FXSlot[m_ListenerSlotID].lVolume;
            if (m_Dest.eax3LP.lRoom < -10000)
                m_Dest.eax3LP.lRoom = -10000;
            m_dwEAX3Changes |= 0x01000000;
        } else {
            m_Dest.eax3LP.lRoom = -10000;
            m_Dest.eax3LP.flAirAbsorptionHF = m_Source.eax4Context.flAirAbsorptionHF;
            m_Dest.eax3LP.flHFReference = m_Source.eax4Context.flHFReference;
            m_dwEAX3Changes |= 0x00180008;
        }
    }
    return 0;
}
