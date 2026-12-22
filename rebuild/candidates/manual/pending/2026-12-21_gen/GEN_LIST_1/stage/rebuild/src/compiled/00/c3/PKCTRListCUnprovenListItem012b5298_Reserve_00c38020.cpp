// PKCTRList<CAmbientSource>::Reserve -- the list forwards to its container implementation at +4 (container slot 4)
// Leaf: ?Reserve@?$PKCTRList@VCAmbientSource@@@@UAEXJ@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C38020.
// Identity (descriptive; libpk has no PDB or RTTI): slot 14 of the abstract list vtable 0x012B5298 (slots 0..3 _purecall, slot 4 its deleting destructor 0x00C38040). The item type is
//   that of the landed PKCTRList<CAmbientSource>::ForEach 0x00C38070 in slot 10 of the same table. Template, slot map and name evidence: libpk/PKCTRList.h.
// Naming (GEN5, 2026-12-22, kit GEN_LIST_1): the self was ?Reserve@?$PKCTRList@VCUnprovenListItem_012b5298@@@@UAEXJ@Z.
#include "libpk/PKCTRList.h"

class CAmbientSource;           // the item type: the landed PKCTRList<CAmbientSource>::ForEach 0x00C38070 in slot 10 of the same table

template <class T> void PKCTRList<T>::Reserve(long count)
{
    m_pImpl->Reserve(count);
}

template void PKCTRList<CAmbientSource>::Reserve(long);
