// CTCParticleAttachmentTracker::CTCParticleAttachmentTracker(CThing& thing) -- the empty list of attached particles
// Leaf: ??0CTCParticleAttachmentTracker@@QAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DED6F, 39 bytes, `ret 4`. Name: Ego_r.pdb and FableWin.pdb.
// Class table: 0x01241AB4 (retail RTTI .?AVCTCParticleAttachmentTracker@@).
// Calls: CTCBase::CTCBase(CThing&) 0x00686800, the constructor of the list 0x004B8920.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE            // clear 0x004B8050 stays a call in the copies
#define FABLE_RETAIL_STLP_LIST_CTHING_POINTER_DTORS_SPEED_BODY   // the copies of ~list and ~_List_base are speed code, as their homes 0x004B96F0 and 0x004B8940
#define FABLE_RETAIL_VT_CTCPARTICLEATTACHMENTTRACKER
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CTCParticleAttachmentTracker.h"
typedef std::allocator<CIntelligentPointer<CThing> > CThingPointerAllocator;
extern template std::_List_base<CIntelligentPointer<CThing>, CThingPointerAllocator>::_List_base(const CThingPointerAllocator&);   // 0x004B8920, called out of line
#pragma optimize("s", on)   // behind the headers: the opt-in above ends in the command-line mode

CTCParticleAttachmentTracker::CTCParticleAttachmentTracker(CThing& thing)
    : CTCBase(thing)
{
}
