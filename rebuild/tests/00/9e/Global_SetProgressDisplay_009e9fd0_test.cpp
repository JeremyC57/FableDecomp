// Behaviour test for NProgressDisplay::SetProgressDisplay (0x009E9FD0): the old display is released once, the new one is shared (one more reference), an empty pointer clears the
// installed one, and a count block without an object is still released by the assignment.
#include <stdio.h>
#define FABLE_RETAIL_CAPROGRESSDISPLAY
#include "engine/CAProgressDisplay.h"
#include "engine/CCountedPointer.h"
namespace NProgressDisplay { CCountedPointer<CAProgressDisplay> PProgressDisplay; void __fastcall SetProgressDisplay(CCountedPointer<CAProgressDisplay>&); }
#ifndef FABLE_TEST_LINK_SUBJECT
#include "../src/compiled/00/9e/Global_SetProgressDisplay_009e9fd0.cpp"
#endif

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

int main()
{
    using NProgressDisplay::PProgressDisplay;
    int oldStorage[2] = { 0, 0 }, incomingStorage[2] = { 0, 0 };
    CAProgressDisplay* oldDisplay = reinterpret_cast<CAProgressDisplay*>(oldStorage);
    CAProgressDisplay* incomingDisplay = reinterpret_cast<CAProgressDisplay*>(incomingStorage);
    CCPPointerInfo oldReference(1, DestroyDisplay, oldDisplay);
    CCPPointerInfo incomingReference(2, DestroyDisplay, incomingDisplay);
    CCountedPointer<CAProgressDisplay> incoming, empty;
    incoming.Data = incomingDisplay; incoming.Info = &incomingReference;

    ResetObservations();
    PProgressDisplay.Data = oldDisplay; PProgressDisplay.Info = &oldReference;
    NProgressDisplay::SetProgressDisplay(incoming);
    if (PProgressDisplay.Data != incomingDisplay || PProgressDisplay.Info != &incomingReference || oldReference.RefCount != 0 || incomingReference.RefCount != 3
        || g_destroyCalls != 1 || g_destroyedObject != oldDisplay || g_deleteCalls != 1 || g_deletedReference != &oldReference) return 1;
    if (incoming.Data != incomingDisplay || incoming.Info != &incomingReference) return 4;
    incoming.Data = 0; incoming.Info = 0;

    ResetObservations();
    incomingReference.RefCount = 1;
    NProgressDisplay::SetProgressDisplay(empty);
    if (PProgressDisplay.Data != 0 || PProgressDisplay.Info != 0 || incomingReference.RefCount != 0
        || g_destroyCalls != 1 || g_destroyedObject != incomingDisplay || g_deleteCalls != 1 || g_deletedReference != &incomingReference) return 2;

    ResetObservations();
    CCPPointerInfo orphanReference(1, DestroyDisplay, oldDisplay);
    PProgressDisplay.Data = 0; PProgressDisplay.Info = &orphanReference;
    NProgressDisplay::SetProgressDisplay(empty);
    if (PProgressDisplay.Data != 0 || PProgressDisplay.Info != 0 || orphanReference.RefCount != 0
        || g_destroyCalls != 1 || g_destroyedObject != oldDisplay || g_deleteCalls != 1 || g_deletedReference != &orphanReference) return 3;

    printf("FABLETLC_SET_PROGRESS_DISPLAY_BEHAVIOR PASS\n");
    return 0;
}
