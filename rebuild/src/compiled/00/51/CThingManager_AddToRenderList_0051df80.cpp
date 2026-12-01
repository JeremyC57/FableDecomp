// CThingManager::AddToRenderList(CThing& thing) -- appends the thing to the intrusive render list unless it is already linked (has a next/prev link or is the head)
// Leaf: ?AddToRenderList@CThingManager@@QAEXAAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0051DF80, length 81 bytes.
// wfh5 (F-WB1-THINGMGR): the parameter is a reference, as Ego_r.pdb (0x00527EA0) / FableWin.pdb (0x01D40160) spell it
//   (?AddToRenderList@CThingManager@@QAEXAAVCThing@@@Z); a name-only retype (R489-3), the bytes are unchanged. The class is the engine
//   header's: engine/CThingManager.h under FABLE_RETAIL_CTHINGMANAGER_ADDTORENDERLIST declares the member and types RenderList as
//   engine/ThingLList.h's ThingLList { Head, Tail } (the Ego_r.pdb field names).
// No callees. Layout: CThing's render-list links sit at +0x7c (prev) and +0x80 (next); the
// manager's RenderList (ThingLList {head, tail}) at +0x84/+0x88 in retail (PDB +0x9c: the retail
// manager is 0x18 smaller ahead of it -- 0xc base + four 4-byte container words).
// Shape: three early-out tests sharing the `ret 4`; the tail is re-read after the store through
// the old tail (it may alias), next cleared, tail set last.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTHING_MANAGERACCESS
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_CTHINGMANAGER
#define FABLE_RETAIL_CTHINGMANAGER_ADDTORENDERLIST
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingManager.h"

void CThingManager::AddToRenderList(CThing& thing)
{
    if (thing.RenderListNext == 0 && thing.RenderListPrev == 0 && RenderList.Head != &thing) {
        if (RenderList.Tail != 0)
            RenderList.Tail->RenderListNext = &thing;
        else
            RenderList.Head = &thing;
        thing.RenderListPrev = RenderList.Tail;
        thing.RenderListNext = 0;
        RenderList.Tail = &thing;
    }
}
