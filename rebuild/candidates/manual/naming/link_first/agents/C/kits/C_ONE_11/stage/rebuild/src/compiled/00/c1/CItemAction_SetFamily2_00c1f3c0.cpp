// CItemAction::SetFamily2() -- set byte 2 of the item target's packed type to 2 and apply it when it changed
// Leaf: ?SetFamily2@CEventTriggerRef@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00c1f3c0, 61 bytes, thiscall, plain `ret`.
// Identity (descriptive): bound ?SetFamily2@CItemAction@@QAEXXZ (from the landed CItemAction::Handle 0x00C1F4E0, which calls it at 0x00C1F509); it sets type byte 2 to 2. libpk: no PDB, no RTTI; the names are the landed Handle's descriptive ones.
// Callees: the item's GetTarget (slot 5, +0x14) and the target's packed-type getter (slot 0), CItemAction::SetTypeBits
//   0x00C1F320 (thiscall, the new type).
// Shape (family L124): the type is fetched twice (once to build the new value, once to compare); VC7.1 folds the
//   byte replacement `(type & 0xff00ffff) | 0x20000` into `and` with the value's bits kept, then `or`.
// The item and its table are those of libpk/CItem.h, the reference that of libpk/CBankProcessor.h.
#define FABLE_RETAIL_BANK_SAMPLE_TRIGGERS_PASS23
#define FABLE_RETAIL_CEVENTTRIGGERREF_TYPESETTERS
#define FABLE_RETAIL_CEVENTTRIGGERREF_TYPEBITS_ONE
#include "libpk/CItem.h"
#include "libpk/CBankProcessor.h"

void CEventTriggerRef::SetFamily2()
{
    unsigned long type = (m_pTrigger->GetTable()->GetType() & 0xff00ffff) | 0x20000;
    if (m_pTrigger->GetTable()->GetType() != type)
        SetTypeBits(type);
}
