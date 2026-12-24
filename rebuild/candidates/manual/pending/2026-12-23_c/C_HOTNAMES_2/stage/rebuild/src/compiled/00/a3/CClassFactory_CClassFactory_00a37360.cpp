// CClassFactory::~CClassFactory() -- store the vtable, destroy ClassList, destroy and free the ClassTypeInfo vector, then ~CBaseClassNonCopyable
// Leaf: ??1CClassFactory@@MAE@XZ
// Retail 0x00A37360, 60 bytes. Stores the CClassFactory vtable 0x0129CF70 (rtti-vtables: CClassFactory
// slot 0 = 0x00A38080); reached from the deleting destructor at 0x00A175A0 and a jump at 0x00523535
// (ICF-shared bodies); the manifest label "CTCInventoryItem::OnDie" is propagated.
// Members die in reverse order (retail layout, as the landed CClassFactory::DeleteAllClasses
// 0x00A37130): ClassList (std::list<CClass*>, a one-word head at +0x18) through its out-of-line
// destructor 0x00A376A0; ClassTypeInfo (vector<CClassTypeInfo>, {first, last, end} at +0x04) inline:
// the `__fastcall` _Destroy_range 0x00A37AF0 (first in ecx, last in edx, the empty allocator temporary
// by const reference -- homed in the high byte of the `push ecx` frame slot, `lea eax,[esp+7]`), then
// `free` 0x00BFEA14 of the block under a null test; finally CBaseClassNonCopyable::~CBaseClassNonCopyable 0x0099A300 (manifest label "CBase") (not a tail jump:
// the frame slot is popped after it).
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL           // 0x00A37AF0
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_DECL                   // 0x00A38150
#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_CCLASSFACTORY_CLASSLIST
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/CClassFactory.h"

// 0x00A373B0 (row of its own, which includes this file)
CClassFactory::CClassFactory(unsigned char maxClassTypeID)
    : MaxClassTypeID(maxClassTypeID)
{
    NoAllocatedClasses = 0;
    ClassTypeInfo.resize(MaxClassTypeID);
}

CClassFactory::~CClassFactory()
{
}
