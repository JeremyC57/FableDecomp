// CTCThingOwner::CTCThingOwner(CThing& thing) -- the empty list of owned things
// Leaf: ??0CTCThingOwner@@QAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DDAED, 43 bytes, `ret 4`. Name: Ego_r.pdb and FableWin.pdb.
// Class table: 0x012412A4 (retail RTTI .?AVCTCThingOwner@@).
// Calls: CTCBase::CTCBase(CThing&) 0x00686800, the constructor of the list 0x004B8920.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE            // clear 0x004B8050 stays a call in the copies
#define FABLE_RETAIL_STLP_LIST_CTHING_POINTER_DTORS_SPEED_BODY   // the copies of ~list and ~_List_base are speed code, as their homes 0x004B96F0 and 0x004B8940
#define FABLE_RETAIL_CTCTHINGOWNER_CTOR_PASS23
#define FABLE_RETAIL_VT_CTCTHINGOWNER
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CTCThingOwner.h"
typedef std::allocator<CIntelligentPointer<CThing> > CThingPointerAllocator;
extern template std::_List_base<CIntelligentPointer<CThing>, CThingPointerAllocator>::_List_base(const CThingPointerAllocator&);   // 0x004B8920, called out of line
#pragma optimize("s", on)   // behind the headers: the opt-in above ends in the command-line mode

CTCThingOwner::CTCThingOwner(CThing& thing)
    : CTCBase(thing)
    , CallOnDie(false)
{
}
