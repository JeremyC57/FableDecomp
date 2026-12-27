// CTCRegionDisplay::CTCRegionDisplay(CThing&) and ~CTCRegionDisplay() -- enters and leaves the list of components with a global update
// Leaf: ??0CTCRegionDisplay@@QAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006398B0 (constructor), 0x00639900 (destructor) and 0x0063A230 (deleting destructor, slot 0 of the class table 0x0125A0EC,
// with the destructor expanded; RTTI: CTCRegionDisplay : CTCBase). The rows of the other two addresses include this file.
// Names: Ego_r.pdb, FableWin.pdb and Ego_d.pdb. Callees: CTCBase::CTCBase 0x00686800, CTCBase::AddToGlobalTCs 0x00686ED0, CTCBase::RemoveFromGlobalTCs 0x00686DF0,
// ~CTCBase 0x00686830, CWideString::CWideString 0x0099AED0, ~CWideString 0x0099B510.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCBASE_ADDTOGLOBALTCS
#define FABLE_RETAIL_CTCREGIONDISPLAY
#define FABLE_RETAIL_CTCREGIONDISPLAY_VTABLE
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CTCRegionDisplay.h"

CTCRegionDisplay::CTCRegionDisplay(CThing& thing)
    : CTCBase(thing)
    , FrameNameChanged(0)
    , CurrentAlpha(0)
    , LastAlpha(0)
    , DisplayTime(0)
    , TimeOut(true)
    , InfoDisplay(false)
    , UpdateWhilePaused(true)
{
    AddToGlobalTCs();
}

CTCRegionDisplay::~CTCRegionDisplay()
{
    RemoveFromGlobalTCs();
}
