// PKCTRKeyedList<CEventRecord, CString, &CEventRecord::GetName>::IsKeyEqual -- whether the event record has the name given as the key
// Leaf: ?IsKeyEqual@?$PKCTRKeyedList@UCEventRecord@@VCString@@$1?GetName@1@QBEABV2@XZ@@UBEHPBX0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C30250, 28 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 2 of the tables 0x012B4BD8 (CEventRecordList) and 0x012B4B00, the keyed list below it. Classes: libpk/CBankRecordLists.h, libpk/PKCTRKeyedList.h.
// Naming (kit C_PKLISTS_1, 2026-12-25): the self was ?EqualKey@CEventCriteriaComparator@@UAEHPBX0@Z.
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
int PKCTRKeyedList<T, V, Getter>::IsKeyEqual(const void* key, const void* item) const
{
    return *static_cast<const V*>(key) == (static_cast<const T*>(item)->*Getter)();
}

template int PKCTRKeyedList<CEventRecord, CString, &CEventRecord::GetName>::IsKeyEqual(const void* key, const void* item) const;
