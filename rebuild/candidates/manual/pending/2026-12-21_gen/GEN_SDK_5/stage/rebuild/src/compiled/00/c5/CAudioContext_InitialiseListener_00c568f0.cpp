// CSalOpenAL::InitializeParameters() -- no distance model, the listener at the origin and at rest, the EAX 3.0 room silent and without its own rolloff
// Leaf: ?InitializeParameters@CSalOpenAL@@AAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C568F0.
// Name: GameCODA SDK 2.10 CODAApi.lib SalOpenAL.obj ?InitializeParameters@CSalOpenAL@@AAEXXZ (334 bytes, the same callees, strings and property set).
// Naming (GEN5, 2026-12-22, kit GEN_SDK_5): the self was ?InitialiseListener@CAudioContext@@QAEXXZ.
#define FABLE_RETAIL_CSALOPENAL_LOAD_DLL
#define FABLE_RETAIL_CSALOPENAL_DEVICE_API
#include "engine/CSalOpenAL.h"
#define AL_NONE                                0
#define AL_POSITION                            0x1004
#define AL_VELOCITY                            0x1006
#define DSPROPERTY_EAXLISTENER_ROOM            5
#define DSPROPERTY_EAXLISTENER_ROOMROLLOFFFACTOR 24
#define DSPROPERTY_EAXLISTENER_DEFERRED        0x80000000

void CSalOpenAL::InitializeParameters()
{
    DistanceModel(AL_NONE);
    Listener3f(AL_POSITION, 0.0f, 0.0f, 0.0f);
    Listener3f(AL_VELOCITY, 0.0f, 0.0f, 0.0f);

    long room = -10000;
    EAX3SetGlobal(DSPROPERTY_EAXLISTENER_ROOM | DSPROPERTY_EAXLISTENER_DEFERRED, &room, sizeof(room));
    float roomRolloffFactor = 0.0f;
    EAX3SetGlobal(DSPROPERTY_EAXLISTENER_ROOMROLLOFFFACTOR | DSPROPERTY_EAXLISTENER_DEFERRED, &roomRolloffFactor, sizeof(roomRolloffFactor));
}
