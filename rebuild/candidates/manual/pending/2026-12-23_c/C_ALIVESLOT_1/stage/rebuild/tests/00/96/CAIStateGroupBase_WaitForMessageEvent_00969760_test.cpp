// Behaviour test for 0x00969760, CAIStateGroupBase::AIAction_WaitForMessageCallback with the filter "of this type and aimed at this thing". It links the row's object.
// A group that stops gives 1 before anything is asked. Else the newest message that fits is written to the caller's place (null when there is none): found gives 2.
// Not found: the brain waits a frame, a group that stops now gives 1, repeat "callback" (2) gives 4, repeat "until finished" (1) looks again.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@WaitForMessage@20=??$AIAction_WaitForMessageCallback@V?$CFilter_Bind2@VCMessageEventFilter_IsOfType@@VCMessageEventFilter_IsTargettedAtThing@@@@@CAIStateGroupBase@@IAE?AW4EAIActionReturn@@W4EAIActionRepeat@@ABV?$CFilter_Bind2@VCMessageEventFilter_IsOfType@@VCMessageEventFilter_IsTargettedAtThing@@@@PAPBVCMessageEvent@@@Z")
#pragma comment(linker, "/alternatename:?PeekWorld@CAIStateGroupBase@@IBEABVCWorld@@XZ=@PeekWorld@4")
#pragma comment(linker, "/alternatename:?IsStopping@CAIStateGroupBase@@IBE_NXZ=@IsStopping@4")

extern "C" void Unexpected() { std::printf("FAIL unexpected call\n"); std::exit(2); }
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CMESSAGEEVENTFILTERS
#define FABLE_RETAIL_CMESSAGEEVENTFILTERS_PAYMENT
#define FABLE_RETAIL_CMESSAGEEVENTFILTERS_TARGETTED_CTOR_DECL
#define FABLE_RETAIL_CMESSAGEEVENTMANAGER_FINDRECENT_DECL
#define FABLE_RETAIL_CMESSAGEEVENT
#include "stlport/fable_containers.h"
#include "engine/CMessageEvent.h"
#include "engine/CMessageEventFilters.h"
#include "engine/CMessageEventManager.h"
#include "engine/CFilter_Bind2.h"
typedef CFilter_Bind2<CMessageEventFilter_IsOfType, CMessageEventFilter_IsTargettedAtThing> TPair;
extern "C" int __fastcall WaitForMessage(void* group, int, int repeat, const void* filter, void** message);

static void* g_group[8]; static void* g_brain[8]; static void* g_world[0x80 / 4]; static int g_manager, g_filter[2], g_message; static bool g_bad;
static char g_log[24]; static int g_n, g_looks, g_foundAt, g_stopAt, g_asked;
static void Log(char c) { if (g_n < 23) g_log[g_n++] = c; g_log[g_n] = 0; }
extern "C" bool __fastcall IsStopping(void* group) { Log('?'); if (group != g_group) g_bad = true; return ++g_asked == g_stopAt; }
extern "C" void* __fastcall PeekWorld(void* group) { if (group != g_group) g_bad = true; return g_world; }
static void* FindMessage(const void* manager, const void* filter) { Log('F'); if (manager != &g_manager || filter != g_filter) g_bad = true; return ++g_looks == g_foundAt ? &g_message : 0; }
template <> const CMessageEvent* CMessageEventManager::FindMostRecentMessage(const TPair& filter) const { return (const CMessageEvent*)FindMessage(this, &filter); }
static void __fastcall Wait(void* brain) { Log('W'); if (brain != g_brain) g_bad = true; }
static void Never() { Unexpected(); }
static void* g_brainTable[4] = { (void*)&Never, (void*)&Never, (void*)&Wait, (void*)&Never };

static bool Run(const char* what, int repeat, int foundAt, int stopAt, const char* log, int want, void* place)
{
    void* message[3] = { (void*)0x11111111, (void*)0x22222222, (void*)0x33333333 }; g_n = g_looks = g_asked = 0; g_log[0] = 0; g_foundAt = foundAt; g_stopAt = stopAt;
    int got = WaitForMessage(g_group, 0, repeat, g_filter, message + 1);
    bool good = !g_bad && got == want && std::strcmp(g_log, log) == 0 && message[0] == (void*)0x11111111 && message[1] == place && message[2] == (void*)0x33333333;
    if (!good) std::printf("00969760_TEST FAIL %s (%s, %d)\n", what, g_log, got);
    return good;
}

int main()
{
    g_group[1] = g_brain; g_brain[0] = g_brainTable; g_world[0x60 / 4] = &g_manager;
    if (!Run("stops at once", 1, 1, 1, "?", 1, (void*)0x22222222) || !Run("there", 2, 1, 0, "?F", 2, &g_message) || !Run("one look", 2, 0, 0, "?FW?", 4, 0)
        || !Run("the third look", 1, 3, 0, "?FW?FW?F", 2, &g_message) || !Run("stops while it waits", 1, 0, 3, "?FW?FW?", 1, 0) || !Run("one look, stops", 2, 0, 2, "?FW?", 1, 0)) return 1;
    std::printf("00969760_TEST PASS\n");
    return 0;
}
