// CTCShopKeeper::EmptyCustomerList() -- clears the three slots of PreviousCustomers (+0x1c) by copying a null temporary into each
// Leaf: ?EmptyCustomerList@CTCShopKeeper@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00798E10, length 89 bytes (+7 int3 padding).
// Callees: CBaseIntelligentPointer::CBaseIntelligentPointer @ 0x00A01B10, GetPItem @ 0x00A01B50, SetPItem @ 0x00A01B90,
// ~CBaseIntelligentPointer @ 0x00A01C10; the temporary's vtable is the CIntelligentPointer<CThingCreatureBase> copy 0x0123E7D8.
// Shape: one temporary per iteration (constructed, SetPItem(0), copied into the slot, destroyed); the slot index is
// strength-reduced to a byte offset. VC7.1 aligns this frame (`and esp,-8`) by itself.
// Retail std::vector (12 bytes: first/last/end) with an iterator OBJECT: `*(begin() + n)` is not folded into a plain
// `first[n]`, which gives retail's `mov eax,[first] ; lea ecx,[off+eax]` element address.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CTCSHOPKEEPER_ACQUIRE
#define FABLE_RETAIL_CTCSHOPKEEPER_REPRESSED_PASS33
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CIntelligentPointer.h"
#define FABLE_SIZE_DELETING_DTOR_ITEM CThingCreatureBase
#include "engine/CIntelligentPointer_SizeDeletingDtor.h"   // the deleting destructor 0x004D6915 is size-mode code
#include "engine/CTCShopKeeper.h"

void CTCShopKeeper::EmptyCustomerList()
{
    for (long i = 0; i < 3; ++i)
        PreviousCustomers[i] = 0;
}
