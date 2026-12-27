// CTCTargetingAI::CTCTargetingAI(CThing& thing) -- the base component, two empty creature pointers, the empty list of things that are not attacked
// Leaf: ??0CTCTargetingAI@@QAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DDA37, 72 bytes, `ret 4`. Name: Ego_r.pdb and FableWin.pdb.
// Class table: 0x012411FC (retail RTTI .?AVCTCTargetingAI@@).
// Calls: CTCTargetingBase::CTCTargetingBase(CThing&) 0x007F58E0, CBaseIntelligentPointer::CBaseIntelligentPointer() 0x00A01B10 (twice), the constructor of the list 0x004B8920.
// Shape: compiled for size; the empty allocator of the list stands in the top byte of the dead argument slot (`lea eax,[ebp+0Bh]`).
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE            // clear 0x004B8050 stays a call in the copies
#define FABLE_RETAIL_STLP_LIST_CTHING_POINTER_DTORS_SPEED_BODY   // the copies of ~list and ~_List_base are speed code, as their homes 0x004B96F0 and 0x004B8940
#define FABLE_RETAIL_UPDATE_NEAREST_INTERESTING
#define FABLE_RETAIL_CTCTARGETINGBASE_IMPLICIT_DTOR
#define FABLE_RETAIL_CTCTARGETINGAI_ATTACK
#define FABLE_RETAIL_CTCTARGETINGAI_IMPLICIT_DTOR
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CTCTargetingAI.h"
typedef std::allocator<CIntelligentPointer<CThing> > CThingPointerAllocator;
extern template std::_List_base<CIntelligentPointer<CThing>, CThingPointerAllocator>::_List_base(const CThingPointerAllocator&);   // 0x004B8920, called out of line
#pragma optimize("s", on)   // behind the headers: the opt-in above ends in the command-line mode

CTCTargetingAI::CTCTargetingAI(CThing& thing)
    : CTCTargetingBase(thing)
{
}
