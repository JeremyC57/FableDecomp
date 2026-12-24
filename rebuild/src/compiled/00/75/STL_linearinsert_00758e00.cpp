// std::__linear_insert(pair<EBodyLocation, CWoundMorphs::CEntry>* first, pair<EBodyLocation, CWoundMorphs::CEntry>* last, pair<EBodyLocation, CWoundMorphs::CEntry> val, CKeyPairCompareLess<EBodyLocation, CWoundMorphs::CEntry> comp) -- insertion-sort step over 0x2C-byte records keyed by a signed long: a value smaller than the first element shifts the run up one slot and goes first, anything else goes through the unguarded insert
// Leaf: ??$__linear_insert@PAU?$pair@W4EBodyLocation@@VCEntry@CWoundMorphs@@@std@@U12@V?$CKeyPairCompareLess@W4EBodyLocation@@VCEntry@CWoundMorphs@@@@@std@@YIXPAU?$pair@W4EBodyLocation@@VCEntry@CWoundMorphs@@@0@0U10@V?$CKeyPairCompareLess@W4EBodyLocation@@VCEntry@CWoundMorphs@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00758E00, 77 bytes, `ret 30h` (__fastcall: first in ecx, last in edx, the
// 0x2C-byte value and the empty comparator on the stack).
// Callees: 0x00758C50 std::copy_backward(first, last, result) (__fastcall, out of line, `ret 4`; catalogued as the
// propagated `_Copy_backward<pair<unsigned long,C3DDummyObject>*>`), 0x00758390 std::__unguarded_linear_insert(last,
// val, comp) (__fastcall; catalogued as the propagated `_Copy_impl<CDegradableInfo*>`). Both are referenced only here.
// Identity: no code references this body (an out-of-line COMDAT of an insertion-sort helper, the 0x2C-element sibling of
// 0x00A33800). The 0x2C-byte record with the signed key at +0 is the entry of CWoundMorphs::Morphs,
// pair<EBodyLocation, CWoundMorphs::CEntry>, whose __insertion_sort 0x00758FC0 stands beside it.
// Shape: copy_backward stays a call here (it is out of line in this module); `*first = val` is an 11-dword
// `rep movsd` (implicit operator=); the by-value argument copy in the else arm is memberwise -- the key already
// loaded for the compare (`mov [eax],ecx`) then 10 dwords -- so the record has a user copy constructor.
#include "engine/CWoundMorphs.h"
namespace std {
template <class InIter, class OutIter> OutIter __fastcall copy_backward(InIter first, InIter last, OutIter result);
template <class RandomIter, class T, class Compare>
void __fastcall __unguarded_linear_insert(RandomIter last, T val, Compare comp);
template <class RandomIter, class T, class Compare>
void __fastcall __linear_insert(RandomIter first, RandomIter last, T val, Compare comp)
{
    if (comp(val, *first)) {
        copy_backward(first, last, last + 1);
        *first = val;
    }
    else
        __unguarded_linear_insert(last, val, comp);
}

}
template void __fastcall std::__linear_insert(std::pair<EBodyLocation, CWoundMorphs::CEntry>*, std::pair<EBodyLocation, CWoundMorphs::CEntry>*, std::pair<EBodyLocation, CWoundMorphs::CEntry>, CKeyPairCompareLess<EBodyLocation, CWoundMorphs::CEntry>);
