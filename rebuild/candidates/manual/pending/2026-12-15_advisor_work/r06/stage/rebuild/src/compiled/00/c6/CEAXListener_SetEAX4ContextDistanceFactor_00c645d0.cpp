// CEAXListener::SetEAX4ContextDistanceFactor(float) -- EAX 4.0 EAXCONTEXT_DISTANCEFACTOR: FLT_MIN..FLT_MAX, else last error -2 and -3; on a change store it (dirty 0x2000000)
// Leaf: ?SetEAX4ContextDistanceFactor@CEAXListener@@AAEHM@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C645D0, 96 bytes, thiscall `ret 4`.
// Identity: GameCODA 2.10 CODAApi.lib (release and debug) EAX4Translation.obj defines this method under this spelling (one source: the SDK,
//   rebuild/oracles/descriptive_names.tsv `one-source:gamecoda-sdk`); the native caller is the context dispatcher EAX4Context 0x00C683C0.
//   SDK object membership: advisor kit r06 SDK_MEASURE.txt. Class layout: engine/CEAXListener.h (EAXListener.obj debug types).
// Option S unit (one retail object = one TU): this file is the owner of 0x00C645D0 and 0x00C67AE0, both members of GameCODA 2.10's
//   EAX4Translation.obj (SDK_MEASURE.txt). The bodies follow in retail address order; the thin row 0x00C67AE0 includes this file. With the
//   distance setter in the same TU, VC7.1 knows it keeps ecx and SetEAX4ContextAll does not reload it before SetEAX4ContextAirAbsorptionHF,
//   as retail (288 bytes; a separate TU adds a two-byte `mov ecx` reload, 290 bytes).
#define FABLE_RETAIL_CEAXLISTENER_PRIMARY_FX_SLOT
#define FABLE_RETAIL_CEAXBUFFER_CTOR_PASS23
#include "engine/CEAXListener.h"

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
