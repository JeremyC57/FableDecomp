// CItemAction::CItemAction(CItemDispatcher* dispatcher, long key) -- binds the action to the dispatcher's item for the key; when there is none, a new keyed item (factory type 0x10101) is created for the key and attached to the dispatcher
// Flags: /EHsc
// Leaf: ??0CEventTriggerRef@@QAE@PAUCItemDispatcher@@J@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C1EE60, 128 bytes (`ret 8`). Built under /EHsc. Descriptive name (no PDB covers
//   this library): the manifest's "CCreatureAction_WriteUnsheatheWeapon" is propagated. The {dispatcher, item} action of
//   chunk 431 (plain constructor 0x00C1EE00, Run 0x00C1F480); caller 0x00C2E567 (an event-trigger driver).
// Callees: the dispatcher's FindItem @ 0x00C10140 (thiscall, key; slot-17 keyed lookup), scalar operator new
//   @ 0x00BFEA1A, the keyed item's constructor @ 0x00C1F720 (landed CVtable_012b3498: key at +4), the new item's Attach
//   slot 6 (+0x18).
// Shape: both members are init-list stores (the dispatcher from the argument register, the lookup result tested as it
//   is stored); EH state 0 covers only the constructor call of the `new`, and the attach runs after state -1.
// The reference is that of libpk/CBankProcessor.h, the items and their dispatcher those of libpk/CItem.h.
#define FABLE_RETAIL_BANK_SAMPLE_TRIGGERS_PASS23
#define FABLE_RETAIL_CEVENTTRIGGERREF_NUMBERCTOR
#define FABLE_RETAIL_CITEMDISPATCHER_FINDITEM
#define FABLE_RETAIL_CITEM_TABLES
#include "libpk/CItem.h"
#include "libpk/CBankProcessor.h"

CEventTriggerRef::CEventTriggerRef(CItemDispatcher* dispatcher, long key)
    : m_pRegistry(reinterpret_cast<CNamedSet*>(dispatcher)), m_pTrigger(dispatcher->FindItem(key))
{
    if (!m_pTrigger) {
        m_pTrigger = new CKeyedItem(key);
        m_pTrigger->Attach(reinterpret_cast<CItemDispatcher*>(m_pRegistry));
    }
}
