// PKCTRList<CGridCursor>::GetCount -- the list forwards to its container implementation at +4 (container slot 10)
// Leaf: ?GetCount@?$PKCTRList@UCGridCursor@@@@UAEJXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2B000.
// Identity (descriptive; libpk has no PDB or RTTI): slot 15 of the abstract list vtable 0x012B4210 (slots 0..3 _purecall, slot 4 its deleting destructor 0x00C2B010). The item type is
//   that of the landed PKCTRList<CGridCursor>::ForEach 0x00C2B180 in slot 10 of the same table. Template, slot map and name evidence: libpk/PKCTRList.h.
// Naming (GEN5, 2026-12-22, kit GEN_LIST_1): the self was ?GetCount@?$PKCTRList@VCUnprovenListItem_012b4210@@@@UAEJXZ.
#include "libpk/PKCTRList.h"

struct CGridCursor;           // the item type: the landed PKCTRList<CGridCursor>::ForEach 0x00C2B180 in slot 10 of the same table

template <class T> long PKCTRList<T>::GetCount()
{
    return m_pImpl->GetCount();
}

template long PKCTRList<CGridCursor>::GetCount();
