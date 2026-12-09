// CPersistTraits<std::pair<long,long> >::TransferOut(CPersistContext&, CCharString&, std::pair<long,long>&) -- text persist write of a long pair as "(first,second)"
// Leaf: ?TransferOut@?$CPersistTraits@U?$pair@JJ@std@@@@QAEXAAVCPersistContext@@AAVCCharString@@AAU?$pair@JJ@std@@@Z
// Name (2026-10-31, hand621 NAME_FIXES): Ego_r.pdb 0x00767690 / FableWin.pdb 0x025BD9B0 spell it a non-const member taking a
//   non-const pair reference (was a const member with a const pair pointer). Bytes unchanged.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00755A30, 98 bytes, `__fastcall`, `ret 0Ch`.
// Callees: CCharString::operator+=(const char*) @ 0x0099F100 (x3; literals "(" 0x0122E028, "," 0x0122E024, ")" 0x0122E020),
//   TransferOutLong @ 0x009E2560 (x2, `__fastcall`: context in ecx, output string in edx, &value on the stack).
// Shape: each element goes through its own element-traits object, CPersistTraits<long>::TransferOut, inlined (the
//   out-of-line copy is 0x005CC6C0): the element is copied into the dead context-argument slot whose address goes to
//   TransferOutLong. The long traits' DefaultVal zeroing is dead (the inlined method never reads it) and is dropped.
class CPersistContext;
class CCharString {
public:
    void* PStringData;
    const CCharString& operator+=(const char* text);                       // 0x0099F100
};
// Naming (DEF76): 0x009E2560 ?TransferOut@CPersistTraitsSLONG@@SIXAAVCPersistContext@@AAVCCharString@@ABJ@Z (Ego_r.pdb + FableWin.pdb; static __fastcall: context ecx, out edx,
//   the value pushed by reference). Was the free stand-in `TransferOutLong`; bytes unchanged.
#define FABLE_RETAIL_CPERSISTTRAITS_SLONG_ONLY
#define FABLE_RETAIL_CPERSISTTRAITS_TRANSFEROUT
#include "engine/CPersistTraits.h"
// Literal (NF420, 2026-11-25): made-up data symbol(s) replaced by retail's pooled literal (/GF-merged ??_C@) at each use site:
//   g_textOpenBracket_0122e028 (table ?g_textOpenBracket_0122e028@@3QBDB -> 0x0122E028) -> "("
//   g_textComma_0122e024 (table ?g_textComma_0122e024@@3QBDB -> 0x0122E024) -> ","
//   g_textCloseBracket_0122e020 (table ?g_textCloseBracket_0122e020@@3QBDB -> 0x0122E020) -> ")"

namespace std {
template <class T1, class T2> struct pair {
    T1 first;
    T2 second;
};
}

template <class T> struct CPersistTraits {
    T DefaultVal;
    CPersistTraits() : DefaultVal() { }
    void TransferOut(CPersistContext& context, CCharString& out, const T* value) const;
};

template <> inline void CPersistTraits<long>::TransferOut(CPersistContext& context, CCharString& out, const long* value) const
{
    long copy = *value;
    CPersistTraitsSLONG::TransferOut(context, out, copy);
}

template <class T1, class T2> struct CPersistTraits<std::pair<T1, T2> > {
    std::pair<T1, T2> DefaultVal;
    void TransferOut(CPersistContext& context, CCharString& out, std::pair<T1, T2>& value)
    {
        CPersistTraits<T1> firstTraits;
        CPersistTraits<T2> secondTraits;
        out += "(";
        firstTraits.TransferOut(context, out, &value.first);
        out += ",";
        secondTraits.TransferOut(context, out, &value.second);
        out += ")";
    }
};

template struct CPersistTraits<std::pair<long, long> >;