// CTCAISummon::CTCAISummon(CThing& parent) -- the base component, no definition yet, the empty list of summoned creatures, the tick of the last summon cleared
// Leaf: ??0CTCAISummon@@QAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DF2D4, 47 bytes, `ret 4`. Name: Ego_r.pdb and FableWin.pdb. Its only caller is the factory 0x004E181D.
// Class table: 0x01241C8C (retail RTTI .?AVCTCAISummon@@).
// Calls: CTCBase::CTCBase(CThing&) 0x00686800, the constructor of the list 0x004B8920.
// Shape: compiled for size; the empty allocator of the list stands in the top byte of the dead argument slot (`lea eax,[ebp+0Bh]`).
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CSUMMONDEF_VIRTUAL_MODEL
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE            // clear 0x004B8050 stays a call in the copies
#define FABLE_RETAIL_STLP_LIST_CTHING_POINTER_DTORS_SPEED_BODY   // the copies of ~list and ~_List_base are speed code, as their homes 0x004B96F0 and 0x004B8940
#define FABLE_RETAIL_VT_CTCAISUMMON
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CTCAISummon.h"
typedef std::allocator<CIntelligentPointer<CThing> > CThingPointerAllocator;
extern template std::_List_base<CIntelligentPointer<CThing>, CThingPointerAllocator>::_List_base(const CThingPointerAllocator&);   // 0x004B8920, called out of line
#pragma optimize("s", on)   // behind the headers: the opt-in above ends in the command-line mode

CTCAISummon::CTCAISummon(CThing& parent)
    : CTCBase(parent), LastSummonTick(0)
{
}
