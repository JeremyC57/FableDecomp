// CTCParticleAttachmentTracker::`scalar deleting destructor'(unsigned int) -- the implicit destructor (AttachedParticles, then ~CTCBase 0x00686830), then free the object on flag bit 0
// Leaf: ?CTCParticleAttachmentTracker_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E1261; size-optimised TU.
// B_LISTSWAP_1 (2026-12-22): the member +0x0C is AttachedParticles, list<CIntelligentPointer<CThing> > (Ego_r.pdb CTCParticleAttachmentTracker). This
//   size-mode TU expands ~list and calls ~_List_base 0x004B8940 (was the stand-in DestructMember_004b8940); CTCBase is the shared header's.
#pragma optimize("s", on)
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE            // clear 0x004B8050 stays a call in the copies
#define FABLE_RETAIL_STLP_LIST_CTHING_POINTER_DTORS_SPEED_BODY   // speed-mode copies of ~list and ~_List_base, as in their homes (0x004B96F0, 0x004B8940)
#include "engine/CTCBase.h"
#include "engine/CIntelligentPointer.h"
#include "stlport/fable_containers.h"
#pragma optimize("s", on)   // the opt-in above ends in the command-line mode; this row and its end-of-TU copies are size-mode

void* __fastcall CTCParticleAttachmentTracker_CompositeScalarDeletingDestructor(void* tracker, int, unsigned int flags)
{
    typedef std::list<CIntelligentPointer<CThing> > TThingPointerList;
    reinterpret_cast<TThingPointerList*>(static_cast<unsigned char*>(tracker) + 12)->TThingPointerList::~TThingPointerList();   // AttachedParticles
    static_cast<CTCBase*>(tracker)->CTCBase::~CTCBase();
    if (flags & 1)
        operator delete(tracker);
    return tracker;
}
