// PKCTRKeyedList<SSampleHeader, unsigned long, &SSampleHeader::GetNumber>::IsKeyEqual -- whether the sample record has the number given as the key
// Leaf: ?IsKeyEqual@?$PKCTRKeyedList@USSampleHeader@@K$1?GetNumber@1@QBEABKXZ@@UBEHPBX0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2FFB0, 20 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 2 of the tables 0x012B4B48 (CSampleHeaderList) and 0x012B4A70, the keyed list below it. Classes: libpk/CBankRecordLists.h, libpk/PKCTRKeyedList.h.
// Naming (kit C_PKLISTS_2, 2026-12-25): the self was ?PKCTRList_IsKeyEqual_00c2ffb0@@YG_NPAUT@@0@Z.
#include "libpk/CBankRecordLists.h"

template <class T, class V, const V& (T::*Getter)() const>
int PKCTRKeyedList<T, V, Getter>::IsKeyEqual(const void* key, const void* item) const
{
    return *static_cast<const V*>(key) == (static_cast<const T*>(item)->*Getter)();
}

template int PKCTRKeyedList<SSampleHeader, unsigned long, &SSampleHeader::GetNumber>::IsKeyEqual(const void* key, const void* item) const;
