// PKCTRList<CDriverGroup>::GetFirst -- the list forwards to its container implementation at +4 (container slot 11)
// Leaf: ?GetFirst@?$PKCTRList@UCDriverGroup@@@@UAEPAUCDriverGroup@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C0F440.
// Identity (descriptive; libpk has no PDB or RTTI): slot 11 of the abstract list vtable 0x012B2308 (slots 0..3 _purecall, slot 4 its deleting destructor 0x00C0F490). The item type is
//   that of the landed PKCTRList<CDriverGroup>::ForEach 0x00C0FAE0 in slot 10 of the same table. Template, slot map and name evidence: libpk/PKCTRList.h.
// Naming (GEN5, 2026-12-22, kit GEN_LIST_1): the self was ?GetFirst_00c0f440@CVtable_012b2308@@UAEPAXXZ.
#include "libpk/PKCTRList.h"

struct CDriverGroup;           // the item type: the landed PKCTRList<CDriverGroup>::ForEach 0x00C0FAE0 in slot 10 of the same table

template <class T> T* PKCTRList<T>::GetFirst()
{
    return static_cast<T*>(m_pImpl->GetFirst());
}

template CDriverGroup* PKCTRList<CDriverGroup>::GetFirst();
