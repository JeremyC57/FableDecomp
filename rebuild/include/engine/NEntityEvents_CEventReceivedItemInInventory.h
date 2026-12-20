#ifndef FABLE_ENGINE_NENTITYEVENTS_CEVENTRECEIVEDITEMININVENTORY_H
#define FABLE_ENGINE_NENTITYEVENTS_CEVENTRECEIVEDITEMININVENTORY_H
// NEntityEvents::CEventReceivedItemInInventory (new shared header, kit LF10_EVTBASE_1): RTTI .?AVCEventReceivedItemInInventory@NEntityEvents@@, vtable 0x01253C8C
// (rebuild/manifest/rtti-vtables-full.tsv: slot 0 the deleting destructor 0x005C0754, slot 1 GetType 0x005BC3E3, slot 2 CEventBase::OnAdd
// 0x0057A4FC, slot 3 0x00810E60 (CEventBase::GetLifeTime), slot 4 CEventBase::IsReadyToDie 0x0057A4FF). Base NEntityEvents::CEventBase. Ego_r.pdb layout (struct_layouts_egor.tsv): 12 bytes, ItemDefIndex +0x08.
// Names (Ego_r.pdb / FableWin.pdb / Ego_d name sets): ??_GCEventReceivedItemInInventory@NEntityEvents@@UAEPAXI@Z, ??1CEventReceivedItemInInventory@NEntityEvents@@UAE@XZ,
// ?GetType@CEventReceivedItemInInventory@NEntityEvents@@UBE?AW4EEventType@2@XZ; ??0CEventReceivedItemInInventory@NEntityEvents@@QAE@J@Z, inline in retail (NInventory::CTCInventoryBase::OnItemAdded 0x005BE028 stores the vtable and ItemDefIndex in place).
// Destructor: implicit, as retail has it. The deleting destructor 0x005C0754 only stores the CEventBase vtable 0x0124F2C4 and frees the
// object (no ~CEventReceivedItemInInventory / ~CEventBase call), so the class declares none and takes CEventBase from the canonical event header with
// FABLE_RETAIL_CEVENTCREATURECHARGING_INLINE_DTOR (the inline empty ~CEventBase, the landed home 0x0057A502). The macro is set here
// only while CEventBase is still undefined; an includer that already has a CEventBase must have taken it from that header with the
// macro. VC7.1 compiles the implicit deleting destructor under the optimise state at this class definition, and the canonical header's
// region ends with optimize("", on): a size-mode includer includes engine/NEntityEvents_CEventCreatureCharging.h first, restates
// its optimize pragmas, then includes this header.
#ifndef FABLE_ENGINE_NENTITYEVENTS_CEVENTBASE_DEFINED
#ifndef FABLE_RETAIL_CEVENTCREATURECHARGING_INLINE_DTOR
#define FABLE_RETAIL_CEVENTCREATURECHARGING_INLINE_DTOR
#endif
#endif
#include "engine/NEntityEvents_CEventCreatureCharging.h"
namespace NEntityEvents {
class CEventReceivedItemInInventory : public CEventBase {
public:
    CEventReceivedItemInInventory(long item_def_index) : ItemDefIndex(item_def_index) { }
    virtual EEventType GetType() const;                                  // slot 1, 0x005BC3E3
private:
    long ItemDefIndex;                                                   // +0x08
};
} // namespace NEntityEvents
#endif // FABLE_ENGINE_NENTITYEVENTS_CEVENTRECEIVEDITEMININVENTORY_H
