// PKCTRKeyedList<CGridCursor, float, &CGridCursor::GetCellSize>::IsLess -- whether the cell size of the first grid cursor is below that of the second
// Leaf: ?IsLess@?$PKCTRKeyedList@UCGridCursor@@M$1?GetCellSize@1@QBEABMXZ@@UBEHPBX0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2B780, 34 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 1 of the tables 0x012B4460 (CGridCursorList) and 0x012B4340, the keyed list below it. Classes: libpk/CGridCursorList.h, libpk/PKCTRKeyedList.h.
// Naming (kit C_PKLISTS_2, 2026-12-25): the self was ?Less@CGridCursorComparator@@UBEHPBUCGridCursor@@0@Z.
#include "libpk/CGridCursorList.h"

template <class T, class V, const V& (T::*Getter)() const>
int PKCTRKeyedList<T, V, Getter>::IsLess(const void* a, const void* b) const
{
    return (static_cast<const T*>(a)->*Getter)() < (static_cast<const T*>(b)->*Getter)();
}

template int PKCTRKeyedList<CGridCursor, float, &CGridCursor::GetCellSize>::IsLess(const void* a, const void* b) const;
