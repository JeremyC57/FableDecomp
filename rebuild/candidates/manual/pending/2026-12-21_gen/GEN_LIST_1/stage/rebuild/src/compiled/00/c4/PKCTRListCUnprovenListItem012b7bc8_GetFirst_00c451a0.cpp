// PKCTRList<CAmbientEvent>::GetFirst -- the list forwards to its container implementation at +4 (container slot 11)
// Leaf: ?GetFirst@?$PKCTRList@VCAmbientEvent@@@@UAEPAVCAmbientEvent@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C451A0.
// Identity (descriptive; libpk has no PDB or RTTI): slot 11 of the abstract list vtable 0x012B7BC8 (slots 0..3 _purecall, slot 4 its deleting destructor 0x00C451F0). The item type is
//   that of the landed PKCTRList<CAmbientEvent>::ForEach 0x00C45220 in slot 10 of the same table. Template, slot map and name evidence: libpk/PKCTRList.h.
// Naming (GEN5, 2026-12-22, kit GEN_LIST_1): the self was ?GetFirst@?$PKCTRList@VCUnprovenListItem_012b7bc8@@@@UAEPAVCUnprovenListItem_012b7bc8@@XZ.
#include "libpk/PKCTRList.h"

class CAmbientEvent;           // the item type: the landed PKCTRList<CAmbientEvent>::ForEach 0x00C45220 in slot 10 of the same table

template <class T> T* PKCTRList<T>::GetFirst()
{
    return static_cast<T*>(m_pImpl->GetFirst());
}

template CAmbientEvent* PKCTRList<CAmbientEvent>::GetFirst();
