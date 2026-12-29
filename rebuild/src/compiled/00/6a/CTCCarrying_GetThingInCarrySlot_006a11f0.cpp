// CTCCarrying::GetThingInCarrySlot(long slot) -- the thing held in a carry slot, or null when the slot is absent
// Leaf: ?GetThingInCarrySlot@CTCCarrying@@QBEPAVCThing@@J@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006A11F0, length 59 bytes (+ int3 padding), `ret 4`.
// Callees: CVectorMap<long,CIntelligentPointer<CThing>>::LowerBound(const long&) const @ 0x006A2A10,
//   CBaseIntelligentPointer::GetPItem @ 0x00A01B50.
// Identity: Ego_r.pdb `?GetThingInCarrySlot@CTCCarrying@@QBEPAVCThing@@J@Z`; the catalog's "CThing_Array_FindByID"
//   is a descriptive auto label. Neighbours: the landed HasCarrySlot 0x006A11B0 (same inline Find).
// Layout: CarrySlots (CVectorMap<long, CIntelligentPointer<CThing>>) at +0xc = the retail sorted vector
//   {first +0xc, last +0x10, end +0x14} of 12-byte {slot, pointer} pairs (the landed CTCCarrying models).
// Shape: inline Find -- lower bound, then "not found" when the bound is end() or the key sorts before the
//   element's key -- compared with end() re-read from +0x10; the hit returns GetPItem() of the pointer
//   (`call ; ret 4`), the miss `xor eax,eax`.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCCARRYING_MEMBERS
#define FABLE_RETAIL_CTCCARRYING_CARRYSLOT
#include "fable_compiler.h"
class CThing;
#include "engine/CIntelligentPointer.h"
#include "stlport/fable_containers.h"
#include "engine/CVectorMap.h"
#include "engine/CTCCarrying.h"

CThing* CTCCarrying::GetThingInCarrySlot(long slot) const
{
    CVectorMap<long, CIntelligentPointer<CThing>, CKeyPairCompareLess<long, CIntelligentPointer<CThing> > >::const_iterator it = CarrySlots.Find(slot);
    if (it != CarrySlots.end())
        return (CThing*)it->second.GetPItem();
    return 0;
}
