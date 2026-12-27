// PKCTRKeyedList<CAmbientSource, void*, &CAmbientSource::GetDefinition>::IsEqual -- whether two of the ambient sources have the same definition
// Leaf: ?IsEqual@?$PKCTRKeyedList@VCAmbientSource@@PAX$1?GetDefinition@1@QBEABQAXXZ@@UBEHPBX0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C381C0, 22 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 0 of the tables 0x012B5328 (CAmbientSourceList) and 0x012B52E0, the keyed list below it. Classes: libpk/CAmbientSourceList.h, libpk/PKCTRKeyedList.h.
// Naming (kit C_PKLISTS_2, 2026-12-25): the self was ?PKCTRList_IsEqual_00c381c0@@YG_NPAUT@@0@Z.
#include "libpk/CAmbientSourceList.h"

template <class T, class V, const V& (T::*Getter)() const>
int PKCTRKeyedList<T, V, Getter>::IsEqual(const void* a, const void* b) const
{
    return (static_cast<const T*>(a)->*Getter)() == (static_cast<const T*>(b)->*Getter)();
}

template int PKCTRKeyedList<CAmbientSource, void*, &CAmbientSource::GetDefinition>::IsEqual(const void* a, const void* b) const;
