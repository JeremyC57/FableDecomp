// CTCFollowed::`scalar deleting destructor'(unsigned int) -- the implicit destructor (AIFollowers through 0x005142E0, Followers through ~list 0x004B96F0, then ~CTCBase 0x00686830), then free the object on flag bit 0
// Leaf: ?CTCFollowed_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006D58F0; speed-optimised TU.
// B_LISTSWAP_1 (2026-12-22): the member +0x0C is Followers, list<CIntelligentPointer<CThing> > (Ego_r.pdb CTCFollowed). Retail calls 0x004B96F0, which
//   is ~list (was the stand-in DestructSecondMember_004b96f0). FABLE_RETAIL_STLP_LIST_DTOR_OUTOFLINE keeps ~list a call. AIFollowers (+0x10) keeps
//   its stand-in callee: 0x005142E0 is not part of this kit. CTCBase is the shared header's.
#pragma optimize("t", on)
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#define FABLE_RETAIL_STLP_LIST_DTOR_OUTOFLINE
#include "engine/CTCBase.h"
#include "engine/CIntelligentPointer.h"
#include "stlport/fable_containers.h"
extern void __fastcall DestructFirstMember_005142e0(void* member);

void* __fastcall CTCFollowed_CompositeScalarDeletingDestructor(void* followed, int, unsigned int flags)
{
    typedef std::list<CIntelligentPointer<CThing> > TThingPointerList;
    DestructFirstMember_005142e0(static_cast<unsigned char*>(followed) + 16);   // AIFollowers
    reinterpret_cast<TThingPointerList*>(static_cast<unsigned char*>(followed) + 12)->TThingPointerList::~TThingPointerList();   // Followers
    static_cast<CTCBase*>(followed)->CTCBase::~CTCBase();
    if (flags & 1)
        operator delete(followed);
    return followed;
}
