// PKCTRKeyedList<SDriverRecord, unsigned long, &SDriverRecord::GetNumber>::IsKeyLess -- whether the key is below the driver record's number
// Leaf: ?IsKeyLess@?$PKCTRKeyedList@USDriverRecord@@K$1?GetNumber@1@QBEABKXZ@@UBEHPBX0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C30120, 19 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 3 of the tables 0x012B4B90 (CDriverRecordList) and 0x012B4AB8, the keyed list below it. Classes: libpk/CBankRecordLists.h, libpk/PKCTRKeyedList.h.
// Naming (kit C_PKLISTS_1, 2026-12-25): the self was ?PKCTRList_IsKeyLess_00c30120@@YGHPAUT@@0@Z.
#include "libpk/CBankRecordLists.h"

template <class T, class V, const V& (T::*Getter)() const>
int PKCTRKeyedList<T, V, Getter>::IsKeyLess(const void* key, const void* item) const
{
    return *static_cast<const V*>(key) < (static_cast<const T*>(item)->*Getter)();
}

template int PKCTRKeyedList<SDriverRecord, unsigned long, &SDriverRecord::GetNumber>::IsKeyLess(const void* key, const void* item) const;
