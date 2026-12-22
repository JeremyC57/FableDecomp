// PKCTRList<CAmbientSource>::GetFirst -- the list forwards to its container implementation at +4 (container slot 11)
// Leaf: ?GetFirst@?$PKCTRList@VCAmbientSource@@@@UAEPAVCAmbientSource@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C37FF0.
// Identity (descriptive; libpk has no PDB or RTTI): slot 11 of the abstract list vtable 0x012B5298 (slots 0..3 _purecall, slot 4 its deleting destructor 0x00C38040). The item type is
//   that of the landed PKCTRList<CAmbientSource>::ForEach 0x00C38070 in slot 10 of the same table. Template, slot map and name evidence: libpk/PKCTRList.h.
// Naming (GEN5, 2026-12-22, kit GEN_LIST_1): the self was ?GetFirst@?$PKCTRList@VCUnprovenListItem_012b5298@@@@UAEPAVCUnprovenListItem_012b5298@@XZ.
#include "libpk/PKCTRList.h"

class CAmbientSource;           // the item type: the landed PKCTRList<CAmbientSource>::ForEach 0x00C38070 in slot 10 of the same table

template <class T> T* PKCTRList<T>::GetFirst()
{
    return static_cast<T*>(m_pImpl->GetFirst());
}

template CAmbientSource* PKCTRList<CAmbientSource>::GetFirst();
