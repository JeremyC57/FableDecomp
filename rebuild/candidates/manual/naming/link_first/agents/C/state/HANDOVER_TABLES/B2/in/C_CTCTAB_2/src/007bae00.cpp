// CTCTrespasser::CTCTrespasser(CThing& thing) -- no deeds, no occupants
// Leaf: ??0CTCTrespasser@@QAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x007BAE00, 98 bytes, `ret 4`. Name: Ego_r.pdb and FableWin.pdb.
// Class table: 0x0126DE14 (retail RTTI .?AVCTCTrespasser@@).
// Calls: CTCBase::CTCBase(CThing&) 0x00686800, CBaseIntelligentPointer::CBaseIntelligentPointer 0x00A01B10, malloc 0x00BFEA0E.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTCTRESPASSER
#define FABLE_RETAIL_CTCTRESPASSER_FRAMEUPDATE
#define FABLE_RETAIL_VT_CTCTRESPASSER
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CTCTrespasser.h"

CTCTrespasser::CTCTrespasser(CThing& thing)
    : CTCBase(thing)
{
    for (long i = 0; i < 3; ++i)
        DeedHandles[i] = -1;
    InsideBuildingNotTrespassingDeedHandle = -1;
    OccupantsKnowOfDeedHandleIndex = -1;
    CurrentDeedHandleIndex = 0;
    FrameSomeoneWasInformedOfLastDeed = 0;
    FramePlayerLeft = 0;
    AttachedOpinionSource = false;
}
