// Leaf: ??1CSoundSystem@@UAE@XZ
// Flags: /O2 /Oy /W3 /EHsc
// Descriptive: libpk sound system. Slot and lifetime evidence in 00C16580.
#define FABLE_RETAIL_SOUND_SYSTEM_OWNER_PASS33
#include "libpk/CSoundSystem.h"
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
extern bool g_SteeringActive;

CSoundSystem::~CSoundSystem()
{
    FrameUpdate();
    WaitForSprite();
    if (CustomDrivers) {
        delete CustomDrivers;
        CustomDrivers = 0;
    }
    ProcessAll();
    Sleep(200);
    ReleaseDevice();
    if (Player) {
        delete Player;
        Player = 0;
    }
    delete Triggers;
    Triggers = 0;
    if (EventManager)
        delete EventManager;
    EventManager = 0;
    if (Params)
        delete Params;
    Params = 0;
    if (Loader)
        delete Loader;
    Loader = 0;
    g_SteeringActive = 0;
}
