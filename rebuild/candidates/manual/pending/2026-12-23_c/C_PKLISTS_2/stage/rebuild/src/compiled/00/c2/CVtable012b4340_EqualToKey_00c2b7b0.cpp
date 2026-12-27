// PKCTRKeyedList<CGridCursor, float, &CGridCursor::GetCellSize>::IsKeyEqual -- whether the grid cursor has the cell size given as the key
// Leaf: ?IsKeyEqual@?$PKCTRKeyedList@UCGridCursor@@M$1?GetCellSize@1@QBEABMXZ@@UBEHPBX0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2B7B0, 35 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 2 of the tables 0x012B4460 (CGridCursorList) and 0x012B4340, the keyed list below it. Classes: libpk/CGridCursorList.h, libpk/PKCTRKeyedList.h.
// Naming (kit C_PKLISTS_2, 2026-12-25): the self was ?EqualToKey@CGridCursorComparator@@UBEHABMPBUCGridCursor@@@Z.
#include "libpk/CGridCursorList.h"

template <class T, class V, const V& (T::*Getter)() const>
int PKCTRKeyedList<T, V, Getter>::IsKeyEqual(const void* key, const void* item) const
{
    return *static_cast<const V*>(key) == (static_cast<const T*>(item)->*Getter)();
}

template int PKCTRKeyedList<CGridCursor, float, &CGridCursor::GetCellSize>::IsKeyEqual(const void* key, const void* item) const;
