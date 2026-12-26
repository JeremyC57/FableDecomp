// NEntityEvents::CEventReceivedMoney::CEventReceivedMoney(CThing& giver, long amount) -- the event base (type 0), this class's vtable, the intelligent pointer at +8 set to the giver, the amount at +0x10
// Leaf: ??0CEventReceivedMoney@NEntityEvents@@QAE@AAVCThing@@J@Z
// Naming (NF541, 2026-11-30): Ego_r.pdb / FableWin.pdb; the giver is a CThing reference (was void*, forwarded to the intelligent pointer
//   only; R489-3). No engine header declares the class (NF533-1). Was ??0CEventReceivedMoney@NEntityEvents@@QAE@PAXJ@Z.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0084AE00, length 59 bytes.
// Callees: CBaseIntelligentPointer::CBaseIntelligentPointer @ 0x00A01B10 and SetPItem @ 0x00A01B90 (on +8; the CIntelligentPointer vtable 0x01238C6C stored between
// them). Vtable 0x01274210 = NEntityEvents::CEventReceivedMoney (rtti-vtables.tsv). Shape: the base's type word precedes the vtable; `ret 8`.
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#include "engine/CBaseObject.h"
#include "engine/CThing.h"
class CBaseObjectPointer;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/NEntityEvents_CEventReceivedMoney.h"

NEntityEvents::CEventReceivedMoney::CEventReceivedMoney(CThing& giver, long amount)
    : ThingGivingItem(&giver), Amount(amount)
{
}
