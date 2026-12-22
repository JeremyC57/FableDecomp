// PKCTRList<CDriverGroup>::GetItemByIndex -- the list forwards to its container implementation at +4 (container slot 9)
// Leaf: ?GetItemByIndex@?$PKCTRList@UCDriverGroup@@@@UAEPAUCDriverGroup@@J@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C0F460.
// Identity (descriptive; libpk has no PDB or RTTI): slot 13 of the abstract list vtable 0x012B2308 (slots 0..3 _purecall, slot 4 its deleting destructor 0x00C0F490). The item type is
//   that of the landed PKCTRList<CDriverGroup>::ForEach 0x00C0FAE0 in slot 10 of the same table. Template, slot map and name evidence: libpk/PKCTRList.h.
// Naming (GEN5, 2026-12-22, kit GEN_LIST_1): the self was ?GetItemByIndex@?$PKCTRList@VCUnprovenListItem_012b2308@@@@UAEPAVCUnprovenListItem_012b2308@@J@Z.
#include "libpk/PKCTRList.h"

struct CDriverGroup;           // the item type: the landed PKCTRList<CDriverGroup>::ForEach 0x00C0FAE0 in slot 10 of the same table

template <class T> T* PKCTRList<T>::GetItemByIndex(long index)
{
    return static_cast<T*>(m_pImpl->GetItemByIndex(index));
}

template CDriverGroup* PKCTRList<CDriverGroup>::GetItemByIndex(long);
