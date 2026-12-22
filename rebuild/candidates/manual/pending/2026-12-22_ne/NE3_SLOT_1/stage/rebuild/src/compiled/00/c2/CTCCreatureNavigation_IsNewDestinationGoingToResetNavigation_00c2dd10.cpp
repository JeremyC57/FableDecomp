// PKCTRList<CSegment>::Find -- the list forwards to its container implementation (+4): container slot 7 (+0x1C) Find(comparator, item)
// Leaf: ?Find@?$PKCTRList@UCSegment@@@@UAEPAUCSegment@@PBU2@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2DD10, thiscall, `ret 4`.
// Identity (descriptive; libpk has no PDB or RTTI): slot 7 of the PKCTRList<CSegment> vtable 0x012B4740. The member is the libpk/PKCTRList.h
//   slot-7 forwarder (slot map there); the item type is the one of the landed ForEach 0x00C2DDF0 in slot 10 of the same table. Every list instance has its own
//   byte-identical copy; the table separates them. Was a propagated CTCCreatureNavigation label.
#include "libpk/PKCTRList.h"

struct CSegment;

template<class T> T* PKCTRList<T>::Find(const T* item)
{
    return static_cast<T*>(m_pImpl->Find(this, item));
}

template CSegment* PKCTRList<CSegment>::Find(const CSegment* item);
