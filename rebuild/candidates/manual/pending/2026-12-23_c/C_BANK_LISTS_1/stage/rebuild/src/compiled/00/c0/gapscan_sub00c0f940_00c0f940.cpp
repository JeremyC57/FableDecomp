// PKCTRItemAdapter<CDeferredTrigger>::Visit(void* item) -- the list hands over a reference to its entry; the typed visitor gets the item itself
// Leaf: ?Visit@?$PKCTRItemAdapter@UCDeferredTrigger@@@@UAEXPAX@Z
// Naming (kit C_BANK_LISTS_1, 2026-12-23): the item class was CQueuedEvent; the record holds key, offset and size, and slot 4 of the bank (LHA::CBank::GetDeferredTriggerParams) looks it up.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C0F940, thiscall, tail jump through slot 0 of the visitor at +0x4.
// Identity (descriptive; the template name is invented, libpk has no PDB or RTTI): slot 0 of vtable 0x012B23E8, the adapter that the landed PKCTRList<CDeferredTrigger>::ForEach 0x00C0F8E0 builds; the item type is that of the ForEach.
// Naming (GEN5, 2026-12-22, kit GEN_GDP_A): the self was ?ForwardToMemberVirtual_00c0f940@T@@QAEXPAH@Z (generated, link only).
#define FABLE_RETAIL_ITEM_ADAPTERS
#include "libpk/PKCTRList.h"   // the adapter template (descriptive libpk model)

struct CDeferredTrigger;           // the item type: that of the landed PKCTRList<CDeferredTrigger>::ForEach 0x00C0F8E0, which stores the table 0x012B23E8

template <class T> void PKCTRItemAdapter<T>::Visit(void* item)
{
    m_value->Visit(*static_cast<T**>(item));
}

template void PKCTRItemAdapter<CDeferredTrigger>::Visit(void* item);
