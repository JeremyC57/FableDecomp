// CSegmentNameComparator::LessThanKey(const CString& key, const CSegment* b) const -- whether key sorts before item b's name
// Leaf: ?LessThanKey@CSegmentNameComparator@@UBEHABVCString@@PBUCSegment@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C2DFA0, thiscall (this unused), `ret 8`, int result widened from a bool.
// Descriptive. Slot 3 at 012b4788 and 012b47d0 tests strict ordering of a probe against a value. CSegmentFile.h places Name at +8 in the 12-byte segment allocated by 00c2da20. Slot comparisons call CString::Compare at 00c0bce0 on that field.
// Callees: CString::Compare(const char*) const @ 0x00C0BCE0 (bound ?Compare@CString@@QBEHPBD@Z by the landed
//   CNamedSet::Find 0x00C101D0), reached through MFC's inline comparison operators and `operator LPCTSTR`.
// Shape: MFC's `operator==` / `operator<` return bool (`neg ; sbb al,al ; inc al` / `test ; setl cl`), widened to
//   the int result with `movzx`.
class CString {                                 // the libpk MFC-style string: one word
public:
    char* m_pchData;                            // +0x00
    int Compare(const char* lpsz) const;        // 0x00C0BCE0
    operator const char*() const { return m_pchData; }
};

inline bool operator==(const CString& s1, const CString& s2)
{
    return s1.Compare(s2) == 0;
}
inline bool operator<(const CString& s1, const CString& s2)
{
    return s1.Compare(s2) < 0;
}

struct CSegment;
// libpk/CSegmentFile.h places CSegment::Name at +8. The shared CString header
// lacks Compare, so this translation unit keeps the existing CString declaration.
inline const CString& SegmentName(const CSegment* segment)
{
    return *reinterpret_cast<const CString*>(reinterpret_cast<const char*>(segment) + 8);
}

class CSegmentNameComparator {                        // comparator; this unused (vtables 0x012B4788 / 0x012B47D0)
public:
    virtual int Equal(const CSegment* a, const CSegment* b) const;   // slot 0
    virtual int Less(const CSegment* a, const CSegment* b) const;    // slot 1
    virtual int EqualToKey(const CString& key, const CSegment* b) const;          // slot 2
    virtual int LessThanKey(const CString& key, const CSegment* b) const;         // slot 3
};

int CSegmentNameComparator::LessThanKey(const CString& key, const CSegment* b) const
{
    return key < SegmentName(b);
}