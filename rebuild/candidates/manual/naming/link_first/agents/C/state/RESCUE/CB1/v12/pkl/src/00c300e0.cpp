// PKCTRKeyedList<SDriverRecord, unsigned long, &SDriverRecord::GetNumber>::IsLess -- whether the number of the first driver record is below that of the second
// Leaf: ?IsLess@?$PKCTRKeyedList@USDriverRecord@@K$1?GetNumber@1@QBEABKXZ@@UBEHPBX0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C300E0, 19 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 1 of the tables 0x012B4B90 (CDriverRecordList) and 0x012B4AB8, the keyed list below it. Classes: libpk/CBankRecordLists.h, libpk/PKCTRKeyedList.h.
// Naming (kit C_PKLISTS_1, 2026-12-25): the self was ?PKCTRList_IsLess_00c300e0@@YGHPAUT@@0@Z.
#include "libpk/CBankRecordLists.h"

template <class T, class V, const V& (T::*Getter)() const>
int PKCTRKeyedList<T, V, Getter>::IsLess(const void* a, const void* b) const
{
    return (static_cast<const T*>(a)->*Getter)() < (static_cast<const T*>(b)->*Getter)();
}

template int PKCTRKeyedList<SDriverRecord, unsigned long, &SDriverRecord::GetNumber>::IsLess(const void* a, const void* b) const;
