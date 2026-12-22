// Behaviour test for the release of the progress display at exit (0x0122A890): the last reference destroys the object and frees the count block, both words are cleared; with a reference
// left the block stays; an empty pointer does nothing.
#include <stdio.h>
#define FABLE_RETAIL_CAPROGRESSDISPLAY
#include "engine/CAProgressDisplay.h"
#include "engine/CCountedPointer.h"
namespace NProgressDisplay { CCountedPointer<CAProgressDisplay> PProgressDisplay;  }
void Release_013caa38();
#ifndef FABLE_TEST_LINK_SUBJECT
#include "../src/compiled/01/22/global_Release013caa38_0122a890.cpp"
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
    int storage[2] = { 0, 0 };
    CAProgressDisplay* display = reinterpret_cast<CAProgressDisplay*>(storage);
    CCPPointerInfo reference(1, DestroyDisplay, display);
    PProgressDisplay.Data = display; PProgressDisplay.Info = &reference;
    Release_013caa38();
    if (g_destroyCalls != 1 || g_destroyedObject != display || g_deleteCalls != 1 || g_deletedReference != &reference || PProgressDisplay.Data || PProgressDisplay.Info) { printf("0122a890_TEST FAIL\n"); return 1; }
    ResetObservations();
    reference.RefCount = 2; PProgressDisplay.Data = display; PProgressDisplay.Info = &reference;
    Release_013caa38();
    if (g_destroyCalls || g_deleteCalls || reference.RefCount != 1 || PProgressDisplay.Data || PProgressDisplay.Info) { printf("0122a890_TEST FAIL\n"); return 1; }
    Release_013caa38();
    if (g_destroyCalls || g_deleteCalls) { printf("0122a890_TEST FAIL\n"); return 1; }
    printf("0122a890_TEST PASS\n");
    return 0;
}
