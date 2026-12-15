// CEAXListener::SetEAX4ContextAirAbsorptionHF(float) -- EAX 4.0 EAXCONTEXT_AIRABSORPTIONHF
// Leaf: ?SetEAX4ContextAirAbsorptionHF@CEAXListener@@AAEHM@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C64630,  -100..0 dB, else last error -2 and -3; on a change store it and, unless the primary slot holds an enabled reverb, copy it to the EAX 3 listener (dirty 0x80000):164 bytes, thiscall `ret 4`.
// Identity: GameCODA 2.10 CODAApi.lib (release and debug) EAX4Translation.obj defines this method under this spelling (one source: the SDK,
//   rebuild/oracles/descriptive_names.tsv `one-source:gamecoda-sdk`); the native caller is the context dispatcher EAX4Context 0x00C683C0.
//   SDK object membership: advisor kit r06 SDK_MEASURE.txt. Class layout: engine/CEAXListener.h (EAXListener.obj debug types).
#define FABLE_RETAIL_CEAXLISTENER_PRIMARY_FX_SLOT
#define FABLE_RETAIL_CEAXBUFFER_CTOR_PASS23
#include "engine/CEAXListener.h"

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
