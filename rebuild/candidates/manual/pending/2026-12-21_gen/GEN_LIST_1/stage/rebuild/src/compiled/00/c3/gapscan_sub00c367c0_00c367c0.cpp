// PKCTRList<CAmbientEmitter>::MorphToArray -- the list forwards to its container implementation at +4 (container slot 2, the list itself as the comparator)
// Leaf: ?MorphToArray@?$PKCTRList@VCAmbientEmitter@@@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C367C0.
// Identity (descriptive; libpk has no PDB or RTTI): slot 5 of the abstract list vtable 0x012B50F0 (slots 0..3 _purecall, slot 4 its deleting destructor 0x00C36890). The item type is
//   that of the landed PKCTRList<CAmbientEmitter>::ForEach 0x00C368C0 in slot 10 of the same table. Template, slot map and name evidence: libpk/PKCTRList.h.
// Naming (GEN5, 2026-12-22, kit GEN_LIST_1): the self was ?MorphToArray_00c367c0@T@@QAEXXZ.
#include "libpk/PKCTRList.h"

class CAmbientEmitter;           // the item type: the landed PKCTRList<CAmbientEmitter>::ForEach 0x00C368C0 in slot 10 of the same table

template<class T> void PKCTRList<T>::MorphToArray()
{
    m_pImpl->MorphToArray(this);
}

template void PKCTRList<CAmbientEmitter>::MorphToArray();
