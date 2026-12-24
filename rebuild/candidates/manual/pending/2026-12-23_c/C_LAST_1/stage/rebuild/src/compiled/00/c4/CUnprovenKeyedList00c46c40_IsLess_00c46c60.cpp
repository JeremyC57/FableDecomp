// PKCTRKeyedList<SRegionNode, SRegionLookupKey, &SRegionNode::GetKey>::IsLess -- whether the key of the first region node comes before the key of the second
// Leaf: ?IsLess@?$PKCTRKeyedList@USRegionNode@@USRegionLookupKey@@$1?GetKey@1@QBEABU2@XZ@@UBEHPBX0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C46C60, 25 bytes, thiscall, `ret 8`.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 1 of the tables 0x012B7DB0 and 0x012B7DF8, whose slots 8 and 10 to 15 are the landed members of PKCTRList<SRegionNode>.
//   Slots 0 to 3 of a keyed list are its comparators (libpk/PKCTRKeyedList.h); the key is at +0x4 of the item and is compared by operator< 0x00C466C0, which takes two SRegionLookupKey.
#include "libpk/PKCTRKeyedList.h"
#include "libpk/SRegionLookupKey.h"

template <class T, class V, const V& (T::*Getter)() const>
int PKCTRKeyedList<T, V, Getter>::IsLess(const void* a, const void* b) const
{
    return (static_cast<const T*>(a)->*Getter)() < (static_cast<const T*>(b)->*Getter)();
}

template int PKCTRKeyedList<SRegionNode, SRegionLookupKey, &SRegionNode::GetKey>::IsLess(const void* a, const void* b) const;
