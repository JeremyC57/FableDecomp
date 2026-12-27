// CTCCarrying::CTCCarrying(CThing& owner) -- thing-component base, the carry-slot vector map emptied, filters/key cleared, the primary-slot list built
// Leaf: ??0CTCCarrying@@QAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004E748A, length 59 bytes. Its only caller is the factory 0x004E7DFC. The class is known by the table that it stores,
// 0x012433F4 (retail RTTI .?AVCTCCarrying@@).
// Callees: CTCBase::CTCBase(CThing&) 0x00686800, the constructor of std::list<CIntelligentPointer<CThing> > 0x004B8920.
// TU: both PDBs mark the destructor as compiler-generated. The compiler writes it (0x004E74F8) and the deleting destructor (0x004E74DC) into this file, beside the class table.
// Shape: compiled for size; the empty allocator of the list stands in the high byte of the dead `owner` slot (`lea eax,[ebp+0Bh]`).
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#define FABLE_RETAIL_STLP_LIST_CTHING_POINTER_DTORS_SPEED_BODY
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#define FABLE_RETAIL_CVECTORMAP_CTOR
#define FABLE_RETAIL_CTCCARRYING_MEMBERS
#define FABLE_RETAIL_VT_CTCCARRYING
#include "engine/ETCInterfaceType.h"
#include "engine/CIntelligentPointer.h"
#include "stlport/fable_containers.h"
#include "engine/CVectorMap.h"
#include "engine/CTCCarrying.h"
typedef std::allocator<CIntelligentPointer<CThing> > CThingPointerAllocator;
extern template std::_List_base<CIntelligentPointer<CThing>, CThingPointerAllocator>::_List_base(const CThingPointerAllocator&);   // 0x004B8920, called out of line
#pragma optimize("s", on)

CTCCarrying::CTCCarrying(CThing& owner)
    : CTCBase(owner), CarrySlots(), BypassFilters(false), Key(0), ThingsInPrimarySlots()
{
}
