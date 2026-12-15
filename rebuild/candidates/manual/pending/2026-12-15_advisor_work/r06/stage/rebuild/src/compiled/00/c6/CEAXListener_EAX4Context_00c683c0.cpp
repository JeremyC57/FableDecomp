// CEAXListener::EAX4Context(property, value, size, ppChanges) -- EAX 4.0 context property dispatcher: clear the change list, set the property named by `property & 0x7FFFFFFF` through its size-checked setter, then unless the deferred bit is set commit (CommitEAX3) and hand back the change list
// Leaf: ?EAX4Context@CEAXListener@@QAEHKPAXKPAPAU_CHANGES@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C683C0, 328 bytes incl. the 7-entry jump table at 0x00C684EC; thiscall `ret 10h`.
// Callees: DeleteChangesList 0x00C60410 (EAXListener.obj), SetEAX4ContextAll 0x00C67AE0, SetEAX4ContextPrimaryFXSlotID 0x00C64420,
//   SetEAX4ContextDistanceFactor 0x00C645D0, SetEAX4ContextAirAbsorptionHF 0x00C64630, SetEAX4ContextHFReference 0x00C646E0, CommitEAX3 0x00C67F60.
// Shape: case 6 (EAXCONTEXT_LASTERROR, read-only) sets last error -1 and falls into the default's result -3.
// Identity: GameCODA 2.10 CODAApi.lib (release and debug) EAX4Translation.obj defines this method under this spelling (one source: the SDK,
//   rebuild/oracles/descriptive_names.tsv `one-source:gamecoda-sdk`); the native caller is the context dispatcher EAX4Context 0x00C683C0.
//   SDK object membership: advisor kit r06 SDK_MEASURE.txt. Class layout: engine/CEAXListener.h (EAXListener.obj debug types).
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
