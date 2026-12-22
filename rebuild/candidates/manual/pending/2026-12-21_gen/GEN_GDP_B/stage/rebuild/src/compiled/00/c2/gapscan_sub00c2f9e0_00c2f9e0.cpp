// PKCTRItemAdapter<SSampleHeader>::Visit(void* item) -- the list hands over a reference to its entry; the typed visitor gets the item itself
// Leaf: ?Visit@?$PKCTRItemAdapter@USSampleHeader@@@@UAEXPAX@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2F9E0, thiscall, tail jump through slot 0 of the visitor at +0x4.
// Identity (descriptive; the template name is invented, libpk has no PDB or RTTI): slot 0 of vtable 0x012B4A58, the adapter that the landed PKCTRList<SSampleHeader>::ForEach 0x00C2F980 builds; the item type is that of the ForEach.
// Naming (GEN5, 2026-12-22, kit GEN_GDP_B): the self was ?ForwardToMemberVirtual_00c2f9e0@T@@QAEXPAH@Z (generated, link only).
#define FABLE_RETAIL_ITEM_ADAPTERS
#include "libpk/PKCTRList.h"   // the adapter template (descriptive libpk model)

struct SSampleHeader;           // the item type: that of the landed PKCTRList<SSampleHeader>::ForEach 0x00C2F980, which stores the table 0x012B4A58

template <class T> void PKCTRItemAdapter<T>::Visit(void* item)
{
    m_value->Visit(*static_cast<T**>(item));
}

template void PKCTRItemAdapter<SSampleHeader>::Visit(void* item);
