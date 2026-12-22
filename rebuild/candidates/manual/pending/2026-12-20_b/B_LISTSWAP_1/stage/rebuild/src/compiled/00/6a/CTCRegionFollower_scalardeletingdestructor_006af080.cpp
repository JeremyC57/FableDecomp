// CTCRegionFollower::`scalar deleting destructor'(unsigned int) -- the implicit destructor (Followers through ~list 0x004B96F0, then ~CTCBase 0x00686830), then free the object on flag bit 0
// Leaf: ?CTCRegionFollower_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006AF080; speed-optimised TU.
// B_LISTSWAP_1 (2026-12-22): the member +0x0C is Followers, list<CIntelligentPointer<CThing> > (Ego_r.pdb CTCRegionFollower). Retail calls 0x004B96F0,
//   which is ~list (was the stand-in DestructMember_004b96f0). FABLE_RETAIL_STLP_LIST_DTOR_OUTOFLINE keeps ~list a call; without it VC7.1 expands
//   it here. CTCBase is the shared header's.
#pragma optimize("t", on)
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#define FABLE_RETAIL_STLP_LIST_DTOR_OUTOFLINE
#include "engine/CTCBase.h"
#include "engine/CIntelligentPointer.h"
#include "stlport/fable_containers.h"

void* __fastcall CTCRegionFollower_CompositeScalarDeletingDestructor(void* follower, int, unsigned int flags)
{
    typedef std::list<CIntelligentPointer<CThing> > TThingPointerList;
    reinterpret_cast<TThingPointerList*>(static_cast<unsigned char*>(follower) + 12)->TThingPointerList::~TThingPointerList();   // Followers
    static_cast<CTCBase*>(follower)->CTCBase::~CTCBase();
    if (flags & 1)
        operator delete(follower);
    return follower;
}
