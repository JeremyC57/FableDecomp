// CTCCarrying::IsCarrySlotFree(long slot) -- true when the carry slot exists and holds no thing
// Leaf: ?IsCarrySlotFree@CTCCarrying@@QBE_NJ@Z
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006A1230, length 64 bytes, `ret 4`.
// Callees: CVectorMap<long,CIntelligentPointer<CThing>>::LowerBound(const long&) const @ 0x006A2A10,
//   CBaseIntelligentPointer::GetPItem @ 0x00A01B50.
// Identity: Ego_r.pdb `?IsCarrySlotFree@CTCCarrying@@QBE_NJ@Z`; the catalog's "InventoryFindItemByIDLowerBound"
//   is a descriptive auto label. Neighbours: the landed HasCarrySlot 0x006A11B0 (same inline Find).
// Layout: CarrySlots (CVectorMap<long, CIntelligentPointer<CThing>>) at +0xc = the retail sorted vector
//   {first +0xc, last +0x10, end +0x14} of 12-byte {slot, pointer} pairs (the landed CTCCarrying models).
// Shape: inline Find (as GetThingInCarrySlot 0x006A11F0) compared with end(); a missing slot returns
//   `xor al,al`, a present one `GetPItem() == 0` as `neg ; sbb ; inc` (a bool built from the pointer test).
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCCARRYING_MEMBERS
#define FABLE_RETAIL_CTCCARRYING_SLOTFREE
#include "fable_compiler.h"
class CThing;
#include "engine/CIntelligentPointer.h"
#include "stlport/fable_containers.h"
#include "engine/CVectorMap.h"
#include "engine/CTCCarrying.h"

bool CTCCarrying::IsCarrySlotFree(long slot) const
{
    CVectorMap<long, CIntelligentPointer<CThing>, CKeyPairCompareLess<long, CIntelligentPointer<CThing> > >::const_iterator it = CarrySlots.Find(slot);
    if (it == CarrySlots.end())
        return false;
    return it->second.GetPItem() == 0;
}
