// Leaf: ??0CSoundSystem@@QAE@PAUCSoundSystemSetup@@PAUCSteeringWorldEntry@@@Z
// Flags: /O2 /Oy /W3 /EHsc
// Descriptive: libpk sound system. Slot and lifetime evidence in 00C16580.
#define FABLE_RETAIL_SOUND_SYSTEM_OWNER_PASS33
#include "libpk/CSoundSystem.h"
void __fastcall SetSteeringWorld(void* world);                 // 0x00C1BEB0
void __fastcall SetSteeringOption(int option, bool on);        // 0x00C1BE20
void __fastcall SetSteeringMode(int mode, int value, int on);  // 0x00C1BE00
void __stdcall SetSteeringTimeStep(float step);                // 0x00C1BD80
void __stdcall SetSteeringRange(int lo, int hi);               // 0x00C1B9A0
void __fastcall NullAssertHook(const char* message);        // 0x00C089E0 (empty: `ret`)
extern PKCCriticalSection g_lock_0143bb14;                                 // 0x0143BB14
extern void (__fastcall* g_pfnAssertHook)(const char* message);   // 0x0143BB2C
extern bool g_SteeringActive;                                  // 0x0143BAF8

CSoundSystem::CSoundSystem(CSoundSystemSetup* record, CSteeringWorldEntry* entry)
    : Params(0), EventManager(0), Loader(0), Player(0), Atmos(0), Triggers(0), CustomDrivers(0),
      LimitA(record->LimitA), LimitB(record->LimitB), P78(0), DebugSystem(0), Capacity(0x1000)
{
    SetSteeringWorld(record->World);
    PKCProtectionInstance timer(&g_lock_0143bb14);
    g_pfnAssertHook = NullAssertHook;
    SetSteeringOption(0, true);
    SetSteeringOption(1, true);
    SetSteeringMode(2, 8, 1);
    g_SteeringActive = true;
    SetSteeringTimeStep(record->TimeStep);
    SetSteeringRange(record->RangeMin, record->RangeMax);
    if (record->AgentCount)
        Loader = new CSBAgents(record->AgentCount);
    else
        Loader = new CSBDefaultAgents(1);
    Params = new CAudioParamBlock(this);
    EventManager = new CSoundEventManager(this, record->A4, record->A0, record->A8, 100.0f, 100.0f, entry);
    Triggers = new CVtable_012b2f98(this);
    CustomDrivers = new CVtable012b2ab0(this);
}
