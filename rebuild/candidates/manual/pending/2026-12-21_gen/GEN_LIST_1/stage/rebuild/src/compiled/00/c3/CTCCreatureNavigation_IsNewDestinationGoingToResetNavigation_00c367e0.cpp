// PKCTRList<CAmbientEmitter>::Find -- the list forwards to its container implementation at +4 (container slot 7, the list itself as the comparator)
// Leaf: ?Find@?$PKCTRList@VCAmbientEmitter@@@@UAEPAVCAmbientEmitter@@PBV2@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C367E0.
// Identity (descriptive; libpk has no PDB or RTTI): slot 7 of the abstract list vtable 0x012B50F0 (slots 0..3 _purecall, slot 4 its deleting destructor 0x00C36890). The item type is
//   that of the landed PKCTRList<CAmbientEmitter>::ForEach 0x00C368C0 in slot 10 of the same table. Template, slot map and name evidence: libpk/PKCTRList.h.
// Naming (GEN5, 2026-12-22, kit GEN_LIST_1): the self was ?Find_00c367e0@T@@QAE_NPAX@Z.
#include "libpk/PKCTRList.h"

class CAmbientEmitter;           // the item type: the landed PKCTRList<CAmbientEmitter>::ForEach 0x00C368C0 in slot 10 of the same table

template<class T> T* PKCTRList<T>::Find(const T* item)
{
    return static_cast<T*>(m_pImpl->Find(this, item));
}

template CAmbientEmitter* PKCTRList<CAmbientEmitter>::Find(const CAmbientEmitter* item);
