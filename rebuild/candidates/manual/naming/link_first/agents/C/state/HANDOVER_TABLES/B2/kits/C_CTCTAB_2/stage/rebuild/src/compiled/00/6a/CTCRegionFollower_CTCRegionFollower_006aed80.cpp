// CTCRegionFollower::CTCRegionFollower(CThing& thing) -- the empty list of followers
// Leaf: ??0CTCRegionFollower@@QAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006AED80, 50 bytes, `ret 4`. Name: Ego_r.pdb and FableWin.pdb.
// Class table: 0x0125D234 (retail RTTI .?AVCTCRegionFollower@@).
// Calls: CTCBase::CTCBase(CThing&) 0x00686800, malloc 0x00BFEA0E (the head node of the list).
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTCREGIONFOLLOWER
#define FABLE_RETAIL_CTCREGIONFOLLOWER_FOLLOWERLIST
#define FABLE_RETAIL_VT_CTCREGIONFOLLOWER
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "stlport/fable_containers.h"
#include "engine/CTCRegionFollower.h"

CTCRegionFollower::CTCRegionFollower(CThing& thing)
    : CTCBase(thing)
{
}
