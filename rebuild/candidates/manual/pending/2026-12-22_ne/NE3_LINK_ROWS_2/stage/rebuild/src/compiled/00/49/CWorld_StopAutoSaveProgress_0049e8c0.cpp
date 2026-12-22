// CWorld::StopAutoSaveProgress() -- if the auto-save progress display is up, keeps it on screen (100 ms sleeps, re-displaying with no text) until its minimum display time has passed, stops it,
//   puts the earlier display back (stopping that one too if there is one), releases the kept pointer and clears the shown flag
// Leaf: ?StopAutoSaveProgress@CWorld@@IAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0049E8C0, 212 bytes, plain `ret` (`this` is never read). PDB name ?StopAutoSaveProgress@CWorld@@IAEXXZ.
// Callees: GFGetTime 0x009E1BC0 (`__fastcall`, double), KERNEL32 Sleep (import 0x0143FE1C, loaded once into esi), CCharString(const char*, long) 0x0099EBF0 / ~CCharString 0x0099EAE0,
//   DisplayProgress 0x009E9F40, StopProgress 0x009E9F20, SetProgressDisplay 0x009E9FD0 (all `__fastcall`), operator delete 0x00BFE9BC (the count block).
// Data: the shown flag 0x013B89C1, the minimum end time 0x013B89C8 (double), GOldAutoSaveProgressDisplay 0x013B89E0 (defined by its initializer 0x0121A420). The pointer class is now the shared one (NE3, 2026-12-22, kit NE3_LINK_ROWS_2).
// Shape: `while (GFGetTime() < end)` is rotated (test before the loop and at the bottom); the empty text is an implicit conversion temporary; Reset(0) clears the count block before the object.
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_SAVEGAMESTATEINTERNAL
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CAPROGRESSDISPLAY
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#include "engine/CWorld.h"
#include "engine/CAProgressDisplay.h"
#include "engine/CCountedPointer.h"

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);      // KERNEL32 (0x0143FE1C)
double __fastcall GFGetTime();                                                          // 0x009E1BC0
namespace NProgressDisplay {
void __fastcall DisplayProgress(const CCharString&, float, bool, bool);                 // 0x009E9F40
void __fastcall StopProgress(bool stopNow, bool keepScreen);                            // 0x009E9F20
void __fastcall SetProgressDisplay(CCountedPointer<CAProgressDisplay>& display);        // 0x009E9FD0
}
extern bool g_bAutoSaveProgressShown;                                                   // 0x013B89C1
extern double g_AutoSaveProgressEndTime;                                                // 0x013B89C8
extern CCountedPointer<CAProgressDisplay> GOldAutoSaveProgressDisplay;                  // 0x013B89E0

void CWorld::StopAutoSaveProgress()
{
    if (g_bAutoSaveProgressShown) {
        while (GFGetTime() < g_AutoSaveProgressEndTime) {
            Sleep(100);
            NProgressDisplay::DisplayProgress("", -1.0f, false, false);
        }
        NProgressDisplay::StopProgress(true, false);
        NProgressDisplay::SetProgressDisplay(GOldAutoSaveProgressDisplay);
        if (GOldAutoSaveProgressDisplay.Data)
            NProgressDisplay::StopProgress(true, false);
        GOldAutoSaveProgressDisplay.Reset(0);
        g_bAutoSaveProgressShown = false;
    }
}
