// std::__unguarded_partition(pair<CCharString, CTCBase::CRegisteredTCInfo>* first, pair* last, pair pivot, CKeyPairCompareLess comp) -- STLport quicksort partition step over the thing-component registry (ordered by name): advance first past smaller names, retreat last past larger ones, swap the out-of-place pair, return the split point; the by-value pivot is destroyed here
// Leaf: ??$__unguarded_partition@PAU?$pair@VCCharString@@VCRegisteredTCInfo@CTCBase@@@std@@U12@V?$CKeyPairCompareLess@VCCharString@@VCRegisteredTCInfo@CTCBase@@@@@std@@YIPAU?$pair@VCCharString@@VCRegisteredTCInfo@CTCBase@@@0@PAU10@0U10@V?$CKeyPairCompareLess@VCCharString@@VCRegisteredTCInfo@CTCBase@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004DFCEA, 113 bytes, `ret 14h` (size-optimised TU: unaligned entry).
// Caller: 0x004E828F (the introsort loop of CVectorMap<CCharString, CTCBase::CRegisteredTCInfo, ..>::Sort, Ego_r.pdb).
// Callees: CBasicString<char>::operator< 0x00429950 (behind the inlined CCharString::operator< block-pointer tests),
//   iter_swap 0x004DA6FC (`__fastcall`, out of line in this /Os TU), ~CCharString 0x0099EAE0 (x2: the pivot's
//   second.Name at +0xc, then its key).
// /Gr algorithm TU (link-time __fastcall): first in ecx, last in edx, the 16-byte pivot and the empty comparator on the
//   stack (16 + 4 = 0x14). CTCBase::CRegisteredTCInfo (Ego_r.pdb, 12 bytes): AllocFunc +0, DriverType +4, Name +8.
// Recipe: fable_string.h with the visible body of CBasicString<char>::operator< (0x00429950, speed code), never expanded. VC7.1 then knows the
//   compare writes no memory, keeps pivot.first's block pointer in esi across the scans (re-read only after iter_swap) and drops the ebp frame
//   that a compare without a body forces (110 bytes instead of 113).
// Inline-budget: FABLE_RETAIL_CCHARSTRING_FORCEINLINE_LESS (shared header) and FABLE_FORCEINLINE on the comparator -- both compares expanded in this
//   size unit as at retail; without the first OWN is 84 bytes.
#include "fable_compiler.h"
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_LESS_INLINE        // CCharString::operator< expanded over the string data
#define FABLE_RETAIL_CCHARSTRING_FORCEINLINE_LESS
#define FABLE_RETAIL_CBASICSTRING_LESS_BODY         // CBasicString<char>::operator< = the body of its home 0x00429950
#define FABLE_RETAIL_MENU_BASICSTRING_SPEED_OWNER_PASS29   // 0x00429950 is speed code in this size unit
#include "fable_string.h"
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif

class CThing;
class CTCBase {
public:
    class CRegisteredTCInfo {
    public:
        CTCBase* (__cdecl* AllocFunc)(CThing*);
        unsigned long DriverType;
        CCharString   Name;
    };
};

namespace std {
template <class _T1, class _T2> struct pair {
    _T1 first;
    _T2 second;
    pair(const _T1& __a, const _T2& __b) : first(__a), second(__b) { }
    pair(const pair& __p) : first(__p.first), second(__p.second) { }
};
template <class T1> void __fastcall swap(T1 &, T1 &);
template <class _RandomAccessIter, class _Tp, class _Compare>
_RandomAccessIter __fastcall __unguarded_partition(_RandomAccessIter __first, _RandomAccessIter __last, _Tp __pivot, _Compare __comp)
{
    for (;;) {
        while (__comp(*__first, __pivot))
            ++__first;
        --__last;
        while (__comp(__pivot, *__last))
            --__last;
        if (!(__first < __last))
            return __first;
        std::swap< std::pair<CCharString,CTCBase::CRegisteredTCInfo> >(*(std::pair<CCharString,CTCBase::CRegisteredTCInfo>*)__first, *(std::pair<CCharString,CTCBase::CRegisteredTCInfo>*)__last);
        ++__first;
    }
}
}

template <class K, class V> class CKeyPairCompareLess {
public:
    FABLE_FORCEINLINE bool operator()(const std::pair<K, V>& a, const std::pair<K, V>& b) const { return a.first < b.first; }
};
typedef std::pair<CCharString, CTCBase::CRegisteredTCInfo> TEntry;
template TEntry* __fastcall std::__unguarded_partition(TEntry*, TEntry*, TEntry, CKeyPairCompareLess<CCharString, CTCBase::CRegisteredTCInfo>);