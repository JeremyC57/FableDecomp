// Behaviour test for the atexit destructor (0x0122A890) of NProgressDisplay::PProgressDisplay: the last reference destroys the object and frees the count block, both words are cleared; with a reference left the block stays; an empty pointer does nothing.
// The row's own source is included, so the compiler generates the initializer and the atexit destructor of the variable here too. CExitCheck is constructed before the variable, so its destructor
// runs after the variable's atexit destructor and sees what that did.
#include <stdio.h>
#define FABLE_RETAIL_CAPROGRESSDISPLAY
#include "engine/CAProgressDisplay.h"
#include "engine/CCountedPointer.h"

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
static int g_storage[2] = { 0, 0 };
static CCPPointerInfo* g_lastReference = 0;
static bool g_mainPassed = false;
struct CExitCheck { ~CExitCheck(); };
static CExitCheck g_exitCheck;
#include "../src/compiled/01/22/staticinit_gCStatic0122a8900122a890_012241b0.cpp"

CExitCheck::~CExitCheck()
{
    bool ok = g_mainPassed && g_destroyCalls == 1 && g_destroyedObject == g_storage && g_deleteCalls == 1 && g_deletedReference == g_lastReference
        && g_lastReference->RefCount == 0 && NProgressDisplay::PProgressDisplay.Data == 0 && NProgressDisplay::PProgressDisplay.Info == 0;
    printf(ok ? "0122a890_TEST PASS\n" : "0122a890_TEST FAIL\n");
}

int main()
{
    CCountedPointer<CAProgressDisplay>& pointer = NProgressDisplay::PProgressDisplay;
    if (pointer.Data != 0 || pointer.Info != 0 || g_destroyCalls != 0 || g_deleteCalls != 0) return 1;
    CAProgressDisplay* display = reinterpret_cast<CAProgressDisplay*>(g_storage);

    pointer.~CCountedPointer<CAProgressDisplay>();                       // an empty pointer
    if (g_destroyCalls != 0 || g_deleteCalls != 0) return 2;

    static CCPPointerInfo shared(2, DestroyDisplay, display);            // a reference is left
    pointer.Data = display; pointer.Info = &shared;
    pointer.~CCountedPointer<CAProgressDisplay>();
    if (g_destroyCalls != 0 || g_deleteCalls != 0 || shared.RefCount != 1 || pointer.Data != 0 || pointer.Info != 0) return 3;

    static CCPPointerInfo last(1, DestroyDisplay, display);              // the last reference: left to the atexit destructor, checked by CExitCheck
    ResetObservations();
    pointer.Data = display; pointer.Info = &last; g_lastReference = &last;
    g_mainPassed = true;
    return 0;
}
