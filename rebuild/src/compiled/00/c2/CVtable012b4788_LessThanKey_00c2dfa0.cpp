// PKCTRKeyedList<CSegment, CString, &CSegment::GetName>::IsKeyLess -- whether the key sorts before the segment's name
// Leaf: ?IsKeyLess@?$PKCTRKeyedList@UCSegment@@VCString@@$1?GetName@1@QBEABV2@XZ@@UBEHPBX0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2DFA0.
// Identity (descriptive; libpk has no PDB or RTTI): slot 3 of the keyed list table 0x012B4788 and of 0x012B47D0, the table of the derived CSegmentList. Class, slot map and evidence: libpk/PKCTRKeyedList.h and libpk/CSegmentFile.h.
// Shape: `operator==` / `operator<` return bool, widened to the int result; the getter is inlined.
// Naming (GEN5, 2026-12-22, kit GEN_LIST_1): the self was ?LessThanKey@CSegmentNameComparator@@UBEHABVCString@@PBUCSegment@@@Z.
#define FABLE_RETAIL_CSEGMENTFILE_PASS23
#define FABLE_RETAIL_CSTRING_COMPARE
#include "libpk/CSegmentFile.h"

inline bool operator==(const CString& s1, const CString& s2)     // MFC's inline operators over CString::Compare
{
    return s1.Compare(s2) == 0;
}
inline bool operator<(const CString& s1, const CString& s2)
{
    return s1.Compare(s2) < 0;
}

template <class T, class V, const V& (T::*Getter)() const>
int PKCTRKeyedList<T, V, Getter>::IsKeyLess(const void* key, const void* item) const
{
    return *static_cast<const V*>(key) < (static_cast<const T*>(item)->*Getter)();
}

template int PKCTRKeyedList<CSegment, CString, &CSegment::GetName>::IsKeyLess(const void* key, const void* item) const;
