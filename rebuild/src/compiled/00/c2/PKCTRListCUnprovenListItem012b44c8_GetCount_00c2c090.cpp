// PKCTRList<CSoundEmitter>::GetCount -- the list forwards to its container implementation at +4 (container slot 10)
// Leaf: ?GetCount@?$PKCTRList@VCSoundEmitter@@@@UAEJXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2C090.
// Identity (descriptive; libpk has no PDB or RTTI): slot 15 of the abstract list vtable 0x012B44C8 (slots 0..3 _purecall, slot 4 its deleting destructor 0x00C2C0A0). The item type is
//   that of the landed PKCTRList<CSoundEmitter>::ForEach 0x00C2C0D0 in slot 10 of the same table. Template, slot map and name evidence: libpk/PKCTRList.h.
// Naming (GEN5, 2026-12-22, kit GEN_LIST_1): the self was ?GetCount@?$PKCTRList@VCUnprovenListItem_012b44c8@@@@UAEJXZ.
#include "libpk/PKCTRList.h"

class CSoundEmitter;           // the item type: the landed PKCTRList<CSoundEmitter>::ForEach 0x00C2C0D0 in slot 10 of the same table

template <class T> long PKCTRList<T>::GetCount()
{
    return m_pImpl->GetCount();
}

template long PKCTRList<CSoundEmitter>::GetCount();
