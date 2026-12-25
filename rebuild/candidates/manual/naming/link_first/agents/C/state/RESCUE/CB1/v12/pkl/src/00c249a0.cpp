// PKCTRItemAdapter<CCodaPlayback>::Visit(void* item) -- the list hands over a reference to its entry; the typed visitor gets the item itself
// Leaf: ?Visit@?$PKCTRItemAdapter@UCCodaPlayback@@@@UAEXPAX@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C249A0, thiscall, tail jump through slot 0 of the visitor at +0x4.
// Identity (descriptive; the template name is invented, libpk has no PDB or RTTI): slot 0 of vtable 0x012B3BA0, the adapter that the landed PKCTRList<CCodaPlayback>::ForEach 0x00C24940 builds; the item type is that of the ForEach.
// Naming (GEN5, 2026-12-22, kit GEN_GDP_B): the self was ?ForwardToMemberVirtual_00c249a0@T@@QAEXPAH@Z (generated, link only).
// Naming (kit C_PKLISTS_1, 2026-12-25): the self had the item type CSoundEventEntry, a stand-in for CCodaPlayback, the type that the ForEach 0x00C24940 takes with this kit.
#define FABLE_RETAIL_ITEM_ADAPTERS
#include "libpk/PKCTRList.h"   // the adapter template (descriptive libpk model)

struct CCodaPlayback;           // the item type: that of the landed PKCTRList<CCodaPlayback>::ForEach 0x00C24940, which stores the table 0x012B3BA0

template <class T> void PKCTRItemAdapter<T>::Visit(void* item)
{
    m_value->Visit(*static_cast<T**>(item));
}

template void PKCTRItemAdapter<CCodaPlayback>::Visit(void* item);
