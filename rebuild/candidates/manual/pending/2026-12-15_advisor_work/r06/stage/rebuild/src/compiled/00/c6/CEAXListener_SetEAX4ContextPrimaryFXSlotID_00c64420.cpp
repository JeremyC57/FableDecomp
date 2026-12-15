// CEAXListener::SetEAX4ContextPrimaryFXSlotID(GUID) -- EAX 4.0 EAXCONTEXT_PRIMARYFXSLOTID: map the GUID to FX slot 0..3 or none (EAX_NULL_GUID), else last error -2 and -3; on a change store it and re-derive the EAX 3 listener reverb from the new primary slot
// Leaf: ?SetEAX4ContextPrimaryFXSlotID@CEAXListener@@AAEHU_GUID@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C64420, 426 bytes, thiscall `ret 10h` (the GUID by value).
// Identity: GameCODA 2.10 CODAApi.lib (release and debug) EAX4Translation.obj defines this method under this spelling (one source: the SDK,
//   rebuild/oracles/descriptive_names.tsv `one-source:gamecoda-sdk`); the native caller is the context dispatcher EAX4Context 0x00C683C0.
//   SDK object membership: advisor kit r06 SDK_MEASURE.txt. Class layout: engine/CEAXListener.h (EAXListener.obj debug types).
#define FABLE_RETAIL_CEAXLISTENER_PRIMARY_FX_SLOT
#define FABLE_RETAIL_CEAXBUFFER_CTOR_PASS23
#include "engine/CEAXListener.h"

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
