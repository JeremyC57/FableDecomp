// PKCTRItemAdapter<CSoundAtmosChannel>::Visit(void* item) -- the list hands over a reference to its entry; the typed visitor gets the item itself
// Leaf: ?Visit@?$PKCTRItemAdapter@VCSoundAtmosChannel@@@@UAEXPAX@Z
// Naming (kit C_EVENT_LISTS_1, 2026-12-26): the item class was CEvent; the list holds the channels of an atmosphere or of the system, objects of the table 0x012B53B0 (libpk/CSoundAtmos.h).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C15400, thiscall, tail jump through slot 0 of the visitor at +0x4.
// Identity (descriptive; the template name is invented, libpk has no PDB or RTTI): slot 0 of vtable 0x012B28C8, the adapter that the landed PKCTRList<CSoundAtmosChannel>::ForEach 0x00C153A0 builds; the item type is that of the ForEach.
// Naming (GEN5, 2026-12-22, kit GEN_GDP_B): the self was ?ForwardToMemberVirtual_00c15400@T@@QAEXPAH@Z (generated, link only).
#define FABLE_RETAIL_ITEM_ADAPTERS
#include "libpk/PKCTRList.h"   // the adapter template (descriptive libpk model)

class CSoundAtmosChannel;           // the item type: that of the landed PKCTRList<CSoundAtmosChannel>::ForEach 0x00C153A0, which stores the table 0x012B28C8

template <class T> void PKCTRItemAdapter<T>::Visit(void* item)
{
    m_value->Visit(*static_cast<T**>(item));
}

template void PKCTRItemAdapter<CSoundAtmosChannel>::Visit(void* item);
