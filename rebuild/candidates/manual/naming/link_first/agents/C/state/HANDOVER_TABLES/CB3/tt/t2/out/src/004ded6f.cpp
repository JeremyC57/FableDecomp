// CTCParticleAttachmentTracker::CTCParticleAttachmentTracker(CThing& thing) -- the empty list of attached particles
// Leaf: ??0CTCParticleAttachmentTracker@@QAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DED6F, 0 bytes, `ret 4`. Name: Ego_r.pdb and FableWin.pdb.
// Class table: 0x01241AB4 (retail RTTI .?AVCTCParticleAttachmentTracker@@).
// Calls: CTCBase::CTCBase(CThing&) 0x00686800, the constructor of the list 0x004B8920.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_VT_CTCPARTICLEATTACHMENTTRACKER
#pragma optimize("s", on)
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CTCParticleAttachmentTracker.h"
typedef std::allocator<CIntelligentPointer<CThing> > CThingPointerAllocator;
extern template std::_List_base<CIntelligentPointer<CThing>, CThingPointerAllocator>::_List_base(const CThingPointerAllocator&);   // 0x004B8920, called out of line
extern template std::_List_base<CIntelligentPointer<CThing>, CThingPointerAllocator>::~_List_base();                              // 0x004B8940, called out of line

CTCParticleAttachmentTracker::CTCParticleAttachmentTracker(CThing& thing)
    : CTCBase(thing)
{
}
