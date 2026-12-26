// PKCTRMultiKeyedList<CAmbientEvent, unsigned long, &CAmbientEvent::GetDueTime>::IsEqual -- whether the two are one object
// Leaf: ?IsEqual@?$PKCTRMultiKeyedList@VCAmbientEvent@@K$1?GetDueTime@1@QBEABKXZ@@UBEHPBX0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C45380, 18 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 0 of the tables 0x012B7CA0 (CAmbientEventList) and 0x012B7C10, the keyed list below it. Classes: libpk/CAmbientEventList.h, libpk/PKCTRKeyedList.h.
// Naming (kit R1_LIST_CLASSES, 2026-12-24): the self was ?PKCTRList_IsEqual_00c45380@@YG_NPAX0@Z.
#include "libpk/CAmbientEventList.h"

template <class T, class V, const V& (T::*Getter)() const>
int PKCTRMultiKeyedList<T, V, Getter>::IsEqual(const void* a, const void* b) const
{
    return a == b;
}

template int PKCTRMultiKeyedList<CAmbientEvent, unsigned long, &CAmbientEvent::GetDueTime>::IsEqual(const void* a, const void* b) const;
