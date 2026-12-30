// CPersistTraits<std::pair<long,COpinionDeed*> >::TransferOut(CPersistContext&, CCharString&, const std::pair<long,COpinionDeed*>*) -- text persist write of a {long, opinion deed} pair as "(first,second)"
// Leaf: ?TransferOut@?$CPersistTraits@U?$pair@JPAVCOpinionDeed@@@std@@@@QAEXAAVCPersistContext@@AAVCCharString@@AAU?$pair@JPAVCOpinionDeed@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006C78F0, 100 bytes (+12 int3 padding), `__fastcall`, `ret 0Ch`.
// Callees: CCharString::operator+=(const char*) @ 0x0099F100 (x3; literals "(" 0x0122E028, "," 0x0122E024, ")" 0x0122E020),
//   TransferOutLong @ 0x009E2560 (`__fastcall`: context in ecx, output string in edx, &value on the stack),
//   CPersistTraits<COpinionDeed*>::TransferOut @ 0x006C7960 (out of line, on the traits local).
// Identity: the catalog types the pair as <long,long>; the second element goes through the out-of-line
//   CPersistTraits<COpinionDeed*>::TransferOut (manifest label of 0x006C7960), so the pair is <long, COpinionDeed*>.
// Shape: both element-traits objects are declared first. The long traits' TransferOut is inlined (the element copied
//   into the dead context-argument slot for TransferOutLong; its DefaultVal zeroing is dead and dropped); the deed
//   traits' address escapes to the out-of-line call, so its value-initialised DefaultVal (`mov [esp+10h],0`, the
//   `push ecx` frame word) is kept and scheduled after the first argument push.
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
    void TransferOut(CPersistContext& context, CCharString& out, T& value);
};

template <> inline void CPersistTraits<long>::TransferOut(CPersistContext& context, CCharString& out, long& value)
{
    long copy = value;
    CPersistTraitsSLONG::TransferOut(context, out, copy);
}

class COpinionDeed;
template <> void CPersistTraits<COpinionDeed*>::TransferOut(CPersistContext& context, CCharString& out, COpinionDeed*& value);   // 0x006C7960

template <class T1, class T2> struct CPersistTraits<std::pair<T1, T2> > {
    std::pair<T1, T2> DefaultVal;
    void TransferOut(CPersistContext& context, CCharString& out, std::pair<T1, T2>& value)
    {
        CPersistTraits<T1> firstTraits;
        CPersistTraits<T2> secondTraits;
        out += "(";
        firstTraits.TransferOut(context, out, value.first);
        out += ",";
        secondTraits.TransferOut(context, out, value.second);
        out += ")";
    }
};

template struct CPersistTraits<std::pair<long, COpinionDeed*> >;