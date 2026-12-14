// CCharString::operator<(const CCharString&) const -- cheap strict ordering for sorted containers: by block identity, then by length, then by the text compared one 32-bit word at a time
// Name (naming wave 20, chunk 686): FableWin.pdb ??MCCharString@@QBE_NABV0@@Z -- the CCompareString comparator of the landed chunk-686 sort rows
//   (__introsort_loop 0x00CBDAD0, __unguarded_linear_insert 0x00CBA9B0 ...) and of CVectorMap<CCharString, ...>::LowerBound 0x00CBA1F0 calls it as
//   `a.first < b.first`; it is not CBasicString<char>::operator< 0x00429950 (the lexicographic one). Was the descriptive operator<.
// Retail: Fable.exe (TLC, VC7.1) @ 0x009E6530, 108 bytes (`ret 4`, bool in al).
// Callees: none.
// Shape: the same block (or both unassigned) is "not less"; an unassigned string sorts before any assigned one; a
// shorter string sorts first; equal lengths compare the buffers as unsigned dwords (the word read may run up to
// three bytes past the terminator inside the allocation), the first differing word deciding. VC7.1 strength-
// reduces the indexed loop to a byte counter (edi) plus one advancing pointer with the other buffer addressed
// through their difference (ebx). The order is not lexicographic -- it only needs to be strict and consistent.
// CCharString model as in the landed 0x0099FA50: a 4-byte handle on a packed 17-byte CCharStringData.
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/005ac10e/respell/009e6530 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Flags: /O2 /Oy /W3
// Leaf: ?FastCompare@CCharString@@QBE_NABV1@@Z
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_GETCHAR
#define FABLE_RETAIL_ANIMATION_EVENTS_LOAD_PASS29
#define FABLE_RETAIL_CCHARSTRING_FAST_LESS_THAN_PASS33
#include "fable_string.h"
bool CCharString::FastCompare(const CCharString& other) const
{
    if (PStringData == other.PStringData) return false;
    if (!PStringData) return true;
    if (!other.PStringData) return false;
    return PStringData->Data.FastLessThan(other.PStringData->Data);
}
