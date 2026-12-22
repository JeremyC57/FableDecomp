// CGameInitialiser::SetupProgressDisplay() -- GFInitialise's loading-screen step: runs the CInitBaseClass Initialise, resets two start-up fields and installs a fresh CProgressDisplay
// Leaf: ?SetupProgressDisplay@CGameInitialiser@@QAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00413120, 128 bytes. Callees: CInitBaseClass::Initialise 0x0099A350, operator new 0x00BFEA1A (0x88 bytes), CProgressDisplay::CProgressDisplay
//   0x00499CE0, CCountedPointer<CAProgressDisplay>::CCountedPointer(T*) 0x00403D20, NProgressDisplay::SetProgressDisplay 0x009E9FD0, operator delete 0x00BFE9BC (the count block; ~CCountedPointer expanded).
// `this` is the global start-up object at 0x013B83D0 (GFInitialise 0x004022B0 calls this with it; GFUninitialise calls CInitBaseClass::Uninitialise on the same object), a CInitBaseClass subclass
//   with a dword at +8 and a byte at +0x20C that this step clears. The class name CGameInitialiser is descriptive. The display and the pointer are the shared classes now (NE3, 2026-12-22, kit NE3_LINK_ROWS_2).
#define FABLE_RETAIL_CINITBASECLASS_INITIALISE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTEXTURE
#define FABLE_RETAIL_CCOUNTEDPOINTER_CALLED_CTOR
#include "engine/CInitBaseClass.h"
#include "engine/CProgressDisplay.h"

namespace NProgressDisplay {
void __fastcall SetProgressDisplay(CCountedPointer<CAProgressDisplay>& display);        // 0x009E9FD0
}

struct CGameInitialiser : CInitBaseClass {
    unsigned long m_startupValue;                 // +8
    unsigned char _pad0c[0x200];
    unsigned char m_startupFlag;                  // +0x20C
    bool SetupProgressDisplay();
};

bool CGameInitialiser::SetupProgressDisplay()
{
    if (Initialise()) {
        m_startupFlag = 0;
        m_startupValue = 0;
        CCountedPointer<CAProgressDisplay> display(new CProgressDisplay);
        NProgressDisplay::SetProgressDisplay(display);
        return true;
    }
    return false;
}
