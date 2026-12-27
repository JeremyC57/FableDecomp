// PKCTRMultiKeyedList<CAmbientEvent, unsigned long, &CAmbientEvent::GetDueTime>::IsLess -- the order of two of the ambient events: by due time, then by their own addresses
// Leaf: ?IsLess@?$PKCTRMultiKeyedList@VCAmbientEvent@@K$1?GetDueTime@1@QBEABKXZ@@UBEHPBX0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C453A0, 29 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 1 of the tables 0x012B7CA0 (CAmbientEventList) and 0x012B7C10, the keyed list below it. Classes: libpk/CAmbientEventList.h, libpk/PKCTRKeyedList.h.
// Naming (kit R1_LIST_CLASSES, 2026-12-24): the self was ?IsLess@CAmbientEventList@@UBEHPBX0@Z.
#include "libpk/CAmbientEventList.h"

template <class T, class V, const V& (T::*Getter)() const>
int PKCTRMultiKeyedList<T, V, Getter>::IsLess(const void* a, const void* b) const
{
    const T* x = static_cast<const T*>(a);
    const T* y = static_cast<const T*>(b);
    if ((x->*Getter)() == (y->*Getter)())
        return x < y;
    return (x->*Getter)() < (y->*Getter)();
}

template int PKCTRMultiKeyedList<CAmbientEvent, unsigned long, &CAmbientEvent::GetDueTime>::IsLess(const void* a, const void* b) const;
