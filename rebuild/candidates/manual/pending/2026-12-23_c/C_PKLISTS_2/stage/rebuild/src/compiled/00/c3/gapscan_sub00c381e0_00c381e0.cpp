// PKCTRKeyedList<CAmbientSource, void*, &CAmbientSource::GetDefinition>::IsLess -- whether the definition of the first ambient source is below that of the second
// Leaf: ?IsLess@?$PKCTRKeyedList@VCAmbientSource@@PAX$1?GetDefinition@1@QBEABQAXXZ@@UBEHPBX0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C381E0, 21 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 1 of the tables 0x012B5328 (CAmbientSourceList) and 0x012B52E0, the keyed list below it. Classes: libpk/CAmbientSourceList.h, libpk/PKCTRKeyedList.h.
// Naming (kit C_PKLISTS_2, 2026-12-25): the self was ?PKCTRList_IsLess_00c381e0@@YGHPAUT@@0@Z.
#include "libpk/CAmbientSourceList.h"

template <class T, class V, const V& (T::*Getter)() const>
int PKCTRKeyedList<T, V, Getter>::IsLess(const void* a, const void* b) const
{
    return (static_cast<const T*>(a)->*Getter)() < (static_cast<const T*>(b)->*Getter)();
}

template int PKCTRKeyedList<CAmbientSource, void*, &CAmbientSource::GetDefinition>::IsLess(const void* a, const void* b) const;
