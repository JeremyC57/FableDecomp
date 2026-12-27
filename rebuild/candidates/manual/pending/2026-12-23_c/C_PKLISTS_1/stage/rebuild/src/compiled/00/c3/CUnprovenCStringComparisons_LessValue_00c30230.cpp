// PKCTRKeyedList<CEventRecord, CString, &CEventRecord::GetName>::IsLess -- whether the name of the first event record is below that of the second
// Leaf: ?IsLess@?$PKCTRKeyedList@UCEventRecord@@VCString@@$1?GetName@1@QBEABV2@XZ@@UBEHPBX0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C30230, 27 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 1 of the tables 0x012B4BD8 (CEventRecordList) and 0x012B4B00, the keyed list below it. Classes: libpk/CBankRecordLists.h, libpk/PKCTRKeyedList.h.
// Naming (kit C_PKLISTS_1, 2026-12-25): the self was ?LessValue@CEventCriteriaComparator@@UAEHPBX0@Z.
#define FABLE_RETAIL_CSTRING_COMPARE
#include "libpk/CBankRecordLists.h"

inline bool operator==(const CString& s1, const CString& s2)     // MFC's inline operators over CString::Compare
{
    return s1.Compare(s2) == 0;
}
inline bool operator<(const CString& s1, const CString& s2)
{
    return s1.Compare(s2) < 0;
}

template <class T, class V, const V& (T::*Getter)() const>
int PKCTRKeyedList<T, V, Getter>::IsLess(const void* a, const void* b) const
{
    return (static_cast<const T*>(a)->*Getter)() < (static_cast<const T*>(b)->*Getter)();
}

template int PKCTRKeyedList<CEventRecord, CString, &CEventRecord::GetName>::IsLess(const void* a, const void* b) const;
