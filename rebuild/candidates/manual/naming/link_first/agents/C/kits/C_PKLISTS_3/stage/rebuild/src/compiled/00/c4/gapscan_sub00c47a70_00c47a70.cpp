// PKCTRMultiKeyedList<CAmbientTrigger, unsigned long, &CAmbientTrigger::GetTime>::IsKeyEqual -- whether the ambient trigger has the due time given as the key
// Leaf: ?IsKeyEqual@?$PKCTRMultiKeyedList@VCAmbientTrigger@@K$1?GetTime@1@QBEABKXZ@@UBEHPBX0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C47A70, 21 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 2 of the tables 0x012B7F88 (CAmbientTriggerList) and 0x012B7EF8, the keyed list below it. Classes: libpk/CAmbientTriggerLists.h, libpk/PKCTRKeyedList.h.
// Naming (kit R1_LIST_CLASSES, 2026-12-24): the self was ?PKCTRList_IsKeyEqual_00c47a70@@YG_NPAUA@@PAUB@@@Z.
#include "libpk/CAmbientTriggerLists.h"

template <class T, class V, const V& (T::*Getter)() const>
int PKCTRMultiKeyedList<T, V, Getter>::IsKeyEqual(const void* key, const void* item) const
{
    return *static_cast<const V*>(key) == (static_cast<const T*>(item)->*Getter)();
}

template int PKCTRMultiKeyedList<CAmbientTrigger, unsigned long, &CAmbientTrigger::GetTime>::IsKeyEqual(const void* key, const void* item) const;
