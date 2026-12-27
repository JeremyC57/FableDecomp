// CTCHighlightItem::CTCHighlightItem(CThing& thing) -- no particle emitter, not running, life timer at zero
// Leaf: ??0CTCHighlightItem@@QAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0077C920, 54 bytes.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callees: CTCBase::CTCBase 0x00686800, CBaseIntelligentPointer::CBaseIntelligentPointer 0x00A01B10.
// Class tables: 0x0126AF14, 0x01238C6C.
// Unit: the file also has 0x0077CD30, 0x0077D140, as in Fable.exe.
#define FABLE_RETAIL_CTCHIGHLIGHTITEM
#include "engine/CTCHighlightItem.h"

CTCHighlightItem::CTCHighlightItem(CThing& thing)
    : CTCBase(thing)
{
    Running = false;
    StartRunning = false;
    LifeTimer = 0;
}

CTCHighlightItem::~CTCHighlightItem()
{
    DoStopRunning();
}
