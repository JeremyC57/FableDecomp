// Behaviour test for CWorld::StopAutoSaveProgress (0x0049E8C0): waits out the minimum time with sleeps and redisplays, stops (twice when a kept display exists), restores the old display,
// releases it and clears the shown flag. Runs the row's own source.
#include <stdio.h>
#include <string.h>
#define Sleep TestSleep                                                  // KERNEL32's import is replaced by the counter below
#include "../src/compiled/00/49/CWorld_StopAutoSaveProgress_0049e8c0.cpp"
#undef Sleep

static int g_destroyCalls = 0, g_deleteCalls = 0;
static void* g_destroyedObject = 0;
static void* g_deletedReference = 0;
static void FABLE_FASTCALL DestroyDisplay(void* object) { ++g_destroyCalls; g_destroyedObject = object; }
static void ResetObservations() { g_destroyCalls = g_deleteCalls = 0; g_destroyedObject = g_deletedReference = 0; }
// Replaces the global operator delete (MSVCR71 ??3@YAXPAX@Z, import thunk 0x00BFE9BC) to observe the count block release.
void __cdecl operator delete(void* allocation) { ++g_deleteCalls; g_deletedReference = allocation; }
#if defined(__cplusplus) && __cplusplus >= 201402L
void __cdecl operator delete(void* allocation, size_t) { ++g_deleteCalls; g_deletedReference = allocation; }
#endif

static char g_text[8]; static int g_textsAlive = 0;
CCharString::CCharString(const char* text, long) { ++g_textsAlive; strcpy(g_text, text); }
CCharString::~CCharString() { --g_textsAlive; }
static int g_sleeps = 0, g_displays = 0, g_stops = 0, g_sets = 0; static double g_now = 0.0;
static CCountedPointer<CAProgressDisplay>* g_restored = 0; static CAProgressDisplay* g_restoredData = 0;
extern "C" void __stdcall TestSleep(unsigned long ms) { ++g_sleeps; if (ms == 100) g_now += ms / 1000.0; }
double __fastcall GFGetTime() { return g_now; }
void __fastcall NProgressDisplay::DisplayProgress(const CCharString&, float progress, bool a, bool b) { if (g_textsAlive == 1 && g_text[0] == 0 && progress == -1.0f && !a && !b) ++g_displays; }
void __fastcall NProgressDisplay::StopProgress(bool stopNow, bool keepScreen) { if (stopNow && !keepScreen) ++g_stops; }
void __fastcall NProgressDisplay::SetProgressDisplay(CCountedPointer<CAProgressDisplay>& d) { ++g_sets; g_restored = &d; g_restoredData = d.Data; }
bool g_bAutoSaveProgressShown = false;
double g_AutoSaveProgressEndTime = 0.25;
CCountedPointer<CAProgressDisplay> GOldAutoSaveProgressDisplay;
struct CWorldAccess : public CWorld { static void Stop(CWorld* world) { (world->*&CWorldAccess::StopAutoSaveProgress)(); } };

int main()
{
    CWorld* world = 0;                                                   // the function never reads this
    CWorldAccess::Stop(world);                                           // not up: nothing happens
    if (g_sleeps != 0 || g_displays != 0 || g_stops != 0 || g_sets != 0) { printf("0049e8c0_TEST FAIL\n"); return 1; }

    static int storage[2] = { 0, 0 };
    CAProgressDisplay* old = reinterpret_cast<CAProgressDisplay*>(storage);
    CCPPointerInfo block(1, DestroyDisplay, old);
    GOldAutoSaveProgressDisplay.Data = old; GOldAutoSaveProgressDisplay.Info = &block;
    g_bAutoSaveProgressShown = true;
    ResetObservations();
    CWorldAccess::Stop(world);
    if (g_sleeps != 3 || g_displays != 3 || g_stops != 2 || g_sets != 1 || g_restored != &GOldAutoSaveProgressDisplay || g_restoredData != old || g_destroyCalls != 1 || g_destroyedObject != old
        || g_deleteCalls != 1 || g_deletedReference != &block || GOldAutoSaveProgressDisplay.Data != 0 || GOldAutoSaveProgressDisplay.Info != 0 || g_bAutoSaveProgressShown || g_textsAlive != 0)
        { printf("0049e8c0_TEST FAIL\n"); return 1; }

    g_bAutoSaveProgressShown = true;                                     // the time has passed and no display was kept: one stop, no sleep
    CWorldAccess::Stop(world);
    if (g_sleeps != 3 || g_stops != 3 || g_sets != 2 || g_destroyCalls != 1 || g_bAutoSaveProgressShown) { printf("0049e8c0_TEST FAIL\n"); return 1; }
    printf("0049e8c0_TEST PASS\n");
    return 0;
}
