// CTCPhotojournalCapture::CTCPhotojournalCapture(CThing&) and ~CTCPhotojournalCapture() -- enters and leaves the list of components with a global update
// Leaf: ??0CTCPhotojournalCapture@@QAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0055D520 (constructor), 0x0055D590 (destructor) and 0x0055DE40 (deleting destructor, slot 0 of the class table 0x0124C4B4,
// with the destructor expanded; RTTI: CTCPhotojournalCapture : CTCBase). The rows of the other two addresses include this file.
// Names: Ego_r.pdb, FableWin.pdb and Ego_d.pdb. Callees: CTCBase::CTCBase 0x00686800, CTCBase::AddToGlobalTCs 0x00686ED0, CTCBase::RemoveFromGlobalTCs 0x00686DF0,
// ~CTCBase 0x00686830, CWideString::CWideString 0x0099AED0, ~CWideString 0x0099B510, free 0x00BFEA14.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCBASE_ADDTOGLOBALTCS
#define FABLE_RETAIL_CTCPHOTOJOURNALCAPTURE_VTABLE
#include "engine/CTCPhotojournalCapture.h"

CTCPhotojournalCapture::CTCPhotojournalCapture(CThing& thing)
    : CTCBase(thing)
    , FrameCounter(30)
    , FirstRenderFrame(true)
    , ScreenOpen(false)
    , LastRenderTime(0.0)
    , PMannequin(0)
    , WasPlayerGuiOpen(false)
    , TakeScreenshotAfterFrames(-1)
{
    AddToGlobalTCs();
}

CTCPhotojournalCapture::~CTCPhotojournalCapture()
{
    RemoveFromGlobalTCs();
}
