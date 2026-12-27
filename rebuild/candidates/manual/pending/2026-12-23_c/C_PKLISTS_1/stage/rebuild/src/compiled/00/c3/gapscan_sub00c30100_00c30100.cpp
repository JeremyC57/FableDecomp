// PKCTRKeyedList<SDriverRecord, unsigned long, &SDriverRecord::GetNumber>::IsKeyEqual -- whether the driver record has the number given as the key
// Leaf: ?IsKeyEqual@?$PKCTRKeyedList@USDriverRecord@@K$1?GetNumber@1@QBEABKXZ@@UBEHPBX0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C30100, 20 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 2 of the tables 0x012B4B90 (CDriverRecordList) and 0x012B4AB8, the keyed list below it. Classes: libpk/CBankRecordLists.h, libpk/PKCTRKeyedList.h.
// Naming (kit C_PKLISTS_1, 2026-12-25): the self was ?PKCTRList_IsKeyEqual_00c30100@@YG_NPAUT@@0@Z.
#include "libpk/CBankRecordLists.h"

template <class T, class V, const V& (T::*Getter)() const>
int PKCTRKeyedList<T, V, Getter>::IsKeyEqual(const void* key, const void* item) const
{
    return *static_cast<const V*>(key) == (static_cast<const T*>(item)->*Getter)();
}

template int PKCTRKeyedList<SDriverRecord, unsigned long, &SDriverRecord::GetNumber>::IsKeyEqual(const void* key, const void* item) const;
