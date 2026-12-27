// PKCTRMultiKeyedList<CAmbientTrigger, unsigned long, &CAmbientTrigger::GetTime>::IsEqual -- whether the two are one object
// Leaf: ?IsEqual@?$PKCTRMultiKeyedList@VCAmbientTrigger@@K$1?GetTime@1@QBEABKXZ@@UBEHPBX0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C47A30, 18 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 0 of the tables 0x012B7F88 (CAmbientTriggerList) and 0x012B7EF8, the keyed list below it. Classes: libpk/CAmbientTriggerLists.h, libpk/PKCTRKeyedList.h.
// Naming (kit R1_LIST_CLASSES, 2026-12-24): the self was ?PKCTRList_IsEqual_00c47a30@@YG_NPAX0@Z.
#include "libpk/CAmbientTriggerLists.h"

template <class T, class V, const V& (T::*Getter)() const>
int PKCTRMultiKeyedList<T, V, Getter>::IsEqual(const void* a, const void* b) const
{
    return a == b;
}

template int PKCTRMultiKeyedList<CAmbientTrigger, unsigned long, &CAmbientTrigger::GetTime>::IsEqual(const void* a, const void* b) const;
