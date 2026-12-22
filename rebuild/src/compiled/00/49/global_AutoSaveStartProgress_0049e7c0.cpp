// CWorld::StartAutoSaveProgress() -- unless it is already up, keeps the installed progress display in GOldAutoSaveProgressDisplay, installs a fresh CProgressDisplay and starts it
// Leaf: ?StartAutoSaveProgress@CWorld@@IAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0049E7C0; `this` is never read.
// Identity: Ego_r.pdb and FableWin.pdb ?StartAutoSaveProgress@CWorld@@IAEXXZ; called by CWorld::SaveGameStateInternal 0x0049F4C0 before the save, as StopAutoSaveProgress 0x0049E8C0 is after it.
//   Was a global AutoSave_StartProgress on local pointer classes (NE3, 2026-12-22, kit NE3_LINK_ROWS_2).
// Callees: GetProgressDisplay 0x009EA060, CProgressDisplay::CProgressDisplay 0x00499CE0, CCountedPointer(T*) 0x00403D20, SetProgressDisplay 0x009E9FD0, StartProgress 0x009E9EF0.
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_SAVEGAMESTATEINTERNAL
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTEXTURE
#define FABLE_RETAIL_CCOUNTEDPOINTER_CALLED_CTOR
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#include "engine/CWorld.h"
#include "engine/CProgressDisplay.h"

namespace NProgressDisplay {
CCountedPointer<CAProgressDisplay> __fastcall GetProgressDisplay();                     // 0x009EA060
void __fastcall SetProgressDisplay(CCountedPointer<CAProgressDisplay>& display);        // 0x009E9FD0
void __fastcall StartProgress(bool, bool, bool, bool, bool, bool);                      // 0x009E9EF0
}
extern bool g_bAutoSaveProgressShown;                                                   // 0x013B89C1
extern CCountedPointer<CAProgressDisplay> GOldAutoSaveProgressDisplay;                  // 0x013B89E0

void CWorld::StartAutoSaveProgress()
{
    if (!g_bAutoSaveProgressShown) {
        GOldAutoSaveProgressDisplay = NProgressDisplay::GetProgressDisplay();
        CCountedPointer<CAProgressDisplay> display(new CProgressDisplay);
        NProgressDisplay::SetProgressDisplay(display);
        g_bAutoSaveProgressShown = true;
        NProgressDisplay::StartProgress(true, true, true, false, false, false);
    }
}
