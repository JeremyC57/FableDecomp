// CItemAction::SetTypeBits(unsigned long typeBits) -- rebuilds the action's item as the factory type formed from the new variant/family bits (bits 8..31) and the item's own kind byte: the old item is detached, replaced through the factory, deleted, and the new one attached to the dispatcher
// Leaf: ?SetTypeBits@CEventTriggerRef@@QAEXK@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C1F320, 81 bytes (`ret 4`). Descriptive name (no PDB covers this library): the
//   manifest's "Component_UpdateState" is propagated. Callers: the four type setters 0x00C1F380 / 0x00C1F3C0 /
//   0x00C1F400 / 0x00C1F440 (each changes one byte of the item's current type and calls this when it differs).
//   The {dispatcher, item} layout is chunk 431's CItemAction (constructor 0x00C1EE00, Run 0x00C1F480).
// Callees: the item's GetKind slot 4 (+0x10), Detach slot 7 (+0x1C), the scalar deleting destructor slot 8 (+0x20) and
//   Attach slot 6 (+0x18); CFactory::Create @ 0x00C1EFC0 (`__fastcall(type, source)`, landed).
// Shape: `(typeBits & 0xFFFFFF00) | kind` (`and ecx,0FFFFFF00h ; or edi,ecx`); `delete m_pItem` is the null test plus
//   the slot-8 call with 1; the new item is attached through the register it was stored from.
// The item and its table are those of libpk/CItem.h, the reference that of libpk/CBankProcessor.h.
#define FABLE_RETAIL_BANK_SAMPLE_TRIGGERS_PASS23
#define FABLE_RETAIL_CEVENTTRIGGERREF_TYPESETTERS
#define FABLE_RETAIL_CEVENTTRIGGERREF_TYPEBITS_ONE
#include "libpk/CItem.h"
#include "libpk/CBankProcessor.h"

struct CFactory {
    static CItem* __fastcall Create(unsigned long type, CItem* source);    // 0x00C1EFC0
};

void CEventTriggerRef::SetTypeBits(unsigned long typeBits)
{
    unsigned long type = m_pTrigger->GetKeyType() | (typeBits & 0xFFFFFF00);
    CItemDispatcher*& dispatcher = reinterpret_cast<CItemDispatcher*&>(m_pRegistry);
    m_pTrigger->Detach(dispatcher);
    CItem* item = CFactory::Create(type, m_pTrigger);
    delete m_pTrigger;
    m_pTrigger = item;
    m_pTrigger->Attach(dispatcher);
}
