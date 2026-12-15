// 00c52840 CCodaEAX::Create
// Leaf: ?Create@CCodaEAX@@QAEHXZ
// GameCODA 2.10 CodaEAX.obj (SDK symbol, Codex pass 30): the software-EAX context resets its environment state to the default
// reverb (CENVIRONMENT, 27 dwords built on the stack, then copied to m_EnvState +0x08), creates the translation listener
// (CreateEAXListener 0x00C4E2F0) and, when that succeeds, mutes the FX slot 0 room (EAXREVERB_ROOM, -10000 mB) through the
// listener (0x00C68F90; landed spelling kept, no SDK / PDB record of its own yet) and processes the change list for the
// listener (ProcessChanges 0x00C51A20 with no source). Returns the CreateEAXListener error, else 0.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C52840, 311 bytes; caller 0x00C3DF10.
#define FABLE_RETAIL_CCODAEAX_SOURCE_BINDERS
#define FABLE_RETAIL_CCODAEAX_SOURCE_PROPERTY
#include "engine/CCodaEAX.h"
#include "engine/CEAXListener.h"

int CCodaEAX::Create()
{
    CENVIRONMENT env;
    env.vReflectionsPan.x = 0.0f;
    env.vReflectionsPan.y = 0.0f;
    env.vReflectionsPan.z = 0.0f;
    env.vReverbPan.x = 0.0f;
    env.vReverbPan.y = 0.0f;
    env.vReverbPan.z = 0.0f;
    env.iLevel = -1000;
    env.iLevelHF = -100;
    env.iLevelLF = 0;
    env.fDecayTime = 1.49f;
    env.fDecayHFRatio = 0.83f;
    env.fDecayLFRatio = 1.0f;
    env.iReflections = -2602;
    env.fReflectionsDelay = 0.007f;
    env.iReverb = 200;
    env.fReverbDelay = 0.011f;
    env.fSize = 7.5f;
    env.fDiffusion = 1.0f;
    env.fDensity = 1.0f;
    env.fEchoTime = 0.25f;
    env.fEchoDepth = 0.0f;
    env.fModulationTime = 0.25f;
    env.fModulationDepth = 0.0f;
    env.uiHFReference = 5000;
    env.uiLFReference = 250;
    env.fRolloff = 0.0f;
    env.iAirAbsorptionHF = -5;
    m_EnvState = env;

    int Error = CreateEAXListener();
    if (Error == 0) {
        _CHANGES* lpChanges = 0;
        long lRoom = -10000;
        m_pEAXListener->EAX4FXSlot(0, EAXREVERB_ROOM, &lRoom, sizeof(long), &lpChanges);   // 0x00C68F90 (GameCODA 2.10 name; naming kit n07)
        ProcessChanges(lpChanges, 0);
        return 0;
    }
    return Error;
}
