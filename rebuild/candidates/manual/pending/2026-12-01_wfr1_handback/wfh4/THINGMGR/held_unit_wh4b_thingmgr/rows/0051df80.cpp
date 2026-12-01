// CThingManager::AddToRenderList(CThing& thing) -- appends the thing to the intrusive render list unless it is already linked (has a next/prev link or is the head)
// Leaf: ?AddToRenderList@CThingManager@@QAEXAAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0051DF80, length 81 bytes.
// wfh4 (F-WB1-THINGMGR): the parameter is a reference, as Ego_r.pdb (0x00527EA0) / FableWin.pdb (0x01D40160) spell it
//   (?AddToRenderList@CThingManager@@QAEXAAVCThing@@@Z); a name-only retype (R489-3), the bytes are unchanged. The row-local CThingManager
//   stays: engine/CThingManager.h types RenderList as a private `unsigned long[2]`, so it cannot serve this body as it stands.
// No callees. Layout: CThing's render-list links sit at +0x7c (prev) and +0x80 (next); the
// manager's RenderList (ThingLList {head, tail}) at +0x84/+0x88 in retail (PDB +0x9c: the retail
// manager is 0x18 smaller ahead of it -- 0xc base + four 4-byte container words).
// Shape: three early-out tests sharing the `ret 4`; the tail is re-read after the store through
// the old tail (it may alias), next cleared, tail set last.
#include "engine/CThing.h"
struct ThingLList {
    CThing* PHead;
    CThing* PTail;
};
class CThingManager { public:
    unsigned char _pad00[0x84];
    ThingLList    RenderList;                  // +0x84
    void AddToRenderList(CThing& thing);
};

void CThingManager::AddToRenderList(CThing& thing)
{
    if (thing.RenderListNext == 0 && thing.RenderListPrev == 0 && RenderList.PHead != &thing) {
        if (RenderList.PTail != 0)
            RenderList.PTail->RenderListNext = &thing;
        else
            RenderList.PHead = &thing;
        thing.RenderListPrev = RenderList.PTail;
        thing.RenderListNext = 0;
        RenderList.PTail = &thing;
    }
}