// PKCTRMultiKeyedList<CAmbientEvent, unsigned long, &CAmbientEvent::GetDueTime>::IsKeyEqual -- whether the ambient event has the due time given as the key
// Leaf: ?IsKeyEqual@?$PKCTRMultiKeyedList@VCAmbientEvent@@K$1?GetDueTime@1@QBEABKXZ@@UBEHPBX0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C453C0, 21 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 2 of the tables 0x012B7CA0 (CAmbientEventList) and 0x012B7C10, the keyed list below it. Classes: libpk/CAmbientEventList.h, libpk/PKCTRKeyedList.h.
// Naming (kit R1_LIST_CLASSES, 2026-12-24): the self was ?PKCTRList_IsKeyEqual_00c453c0@@YG_NPAUA@@PAUB@@@Z.
#include "libpk/CAmbientEventList.h"

template <class T, class V, const V& (T::*Getter)() const>
int PKCTRMultiKeyedList<T, V, Getter>::IsKeyEqual(const void* key, const void* item) const
{
    return *static_cast<const V*>(key) == (static_cast<const T*>(item)->*Getter)();
}

template int PKCTRMultiKeyedList<CAmbientEvent, unsigned long, &CAmbientEvent::GetDueTime>::IsKeyEqual(const void* key, const void* item) const;
