// CTCStockItem::OnSerialise(CPersistContext& context, bool) -- transfer the for-sale and stealable flags and the price, then mark the item initialised
// Leaf: ?OnSerialise@CTCStockItem@@MAEXAAVCPersistContext@@_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x007F4ED0, 100 bytes (`ret 8`).
// Identity: CTCStockItem vtable 0x01240C1C slot 1 (rtti-vtables-full: this address in that one slot only), the CTCBase::OnSerialise
// override; Ego_r.pdb / FableWin.pdb ?OnSerialise@CTCStockItem@@MAEXAAVCPersistContext@@_N@Z (protected).
// Callees: CPersistContext::Transfer<bool> @ 0x004045C0 and Transfer<long> @ 0x00410BE0 (manifest "Transfer<signed char>" labels
// are propagated; as the landed CThingTrackNode::SerialiseGameState 0x00837CE0). Names 0x01271DE0 / 0x01271DD4 / 0x01271DCC.
// Shape (HP31, 2026-11-30): the retail polymorphic class (FABLE_RETAIL_CTCSTOCKITEM, CTCBase base) with the HP31 override
// declarations; engine/CTCStockItem.h (Ego_r.pdb): ForSale +0x0c, Stealable +0x0d, Initialised +0x0e, Price +0x10.
// Each default is a temporary bound to the const-ref parameter: the first in the function's `push ecx` word, the next two
// in the dead context argument slot.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCSTOCKITEM
#define FABLE_RETAIL_CTCSTOCKITEM_HP31_DECLS
#include "engine/CTCStockItem.h"

class CPersistContext { public:
    template <class T> void Transfer(const char* name, T& value, const T& defaultValue);   // CPersistContext::Transfer<T> (member template, PDB)
    //   instances here: long 0x00410BE0; bool 0x004045C0
};

void CTCStockItem::OnSerialise(CPersistContext& context, bool)
{
    context.Transfer("ForSale", ForSale, false);
    context.Transfer("Stealable", Stealable, false);
    context.Transfer<long>("Price", Price, 0);
    Initialised = true;
}
