// PKCTRItemAdapter<CStreamSoundBank>::Visit(void* item) -- the list hands over a reference to its entry; the typed visitor gets the item itself
// Leaf: ?Visit@?$PKCTRItemAdapter@VCStreamSoundBank@@@@UAEXPAX@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C0A410, thiscall, tail jump through slot 0 of the visitor at +0x4.
// Identity (descriptive; the template name is invented, libpk has no PDB or RTTI): slot 0 of vtable 0x012B1D44, the adapter that the landed PKCTRList<CStreamSoundBank>::ForEach 0x00C0A3B0 builds; the item type is that of the ForEach.
// Naming (GEN5, 2026-12-22, kit GEN_GDP_A): the self was ?ForwardToMemberVirtual_00c0a410@T@@QAEXPAH@Z (generated, link only).
#define FABLE_RETAIL_ITEM_ADAPTERS
#include "libpk/PKCTRList.h"   // the adapter template (descriptive libpk model)

class CStreamSoundBank;           // the item type: that of the landed PKCTRList<CStreamSoundBank>::ForEach 0x00C0A3B0, which stores the table 0x012B1D44

template <class T> void PKCTRItemAdapter<T>::Visit(void* item)
{
    m_value->Visit(*static_cast<T**>(item));
}

template void PKCTRItemAdapter<CStreamSoundBank>::Visit(void* item);
