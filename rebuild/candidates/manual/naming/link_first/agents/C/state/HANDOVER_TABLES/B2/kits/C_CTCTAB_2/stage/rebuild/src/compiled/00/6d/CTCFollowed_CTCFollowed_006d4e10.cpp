// CTCFollowed::CTCFollowed(CThing& thing) -- two empty lists of followers
// Leaf: ??0CTCFollowed@@QAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006D4E10, 74 bytes, `ret 4`. Name: Ego_r.pdb and FableWin.pdb.
// Class table: 0x0125F644 (retail RTTI .?AVCTCFollowed@@).
// Calls: CTCBase::CTCBase(CThing&) 0x00686800, malloc 0x00BFEA0E (the head node of each list).
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_VT_CTCFOLLOWED
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CTCFollowed.h"

CTCFollowed::CTCFollowed(CThing& thing)
    : CTCBase(thing)
    , FrameLastIdleReaction(0)
    , FramesSincePlayerMoved(0)
{
}
