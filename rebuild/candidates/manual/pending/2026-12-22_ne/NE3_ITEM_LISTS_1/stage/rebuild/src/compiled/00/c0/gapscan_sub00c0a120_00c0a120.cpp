// PKCTRItemAdapter<CItem>::Visit(void* item) -- the list hands over a reference to its entry; the typed visitor gets the item itself
// Leaf: ?Visit@?$PKCTRItemAdapter@UCItem@@@@UAEXPAX@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C0A120, thiscall, tail jump through slot 0 of the visitor at +0x4.
// Identity (descriptive; the template name is invented, libpk has no PDB or RTTI): slot 0 of vtable 0x012B1C88, the adapter that the landed PKCTRList<CItem>::ForEach 0x00C0A0A0 builds; the item type is that of the ForEach.
// Naming (GEN5, 2026-12-22, kit GEN_GDP_A): the self was ?ForwardToMemberVirtual_00c0a120@T@@QAEXPAH@Z (generated, link only).
// Naming (kit NE3_ITEM_LISTS_1, 2026-12-23): the item type was CListItem, a second model of CItem (libpk/CItem.h).
#define FABLE_RETAIL_ITEM_ADAPTERS
#include "libpk/PKCTRList.h"   // the adapter template (descriptive libpk model)

struct CItem;           // the item type: that of the landed PKCTRList<CItem>::ForEach 0x00C0A0A0, which stores the table 0x012B1C88

template <class T> void PKCTRItemAdapter<T>::Visit(void* item)
{
    m_value->Visit(*static_cast<T**>(item));
}

template void PKCTRItemAdapter<CItem>::Visit(void* item);
