// std::merge(CAnimSetIterator* first1, CAnimSetIterator* last1, CAnimSetIterator* first2, CAnimSetIterator* last2, CAnimSetIterator* result, CAnimSetItPriorityLessThan comp) -- SGI merge of two sorted runs of list<CAnimSet> const iterators by the anim set's Priority (the second run's iterator goes first only when its priority is strictly lower), then both tails copied with the counted copy loop
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00710310, 114 bytes, `ret 10h` (__fastcall: first1 in ecx, last1 in edx,
// first2, last2, result and the empty comparator's slot on the stack -- the SGI/STLport algorithm TUs are /Gr). No callees.
// Element: a 4-byte list<CAnimSet>::const_iterator (the node pointer); the comparator reads `[node+54h]` = the node's
// value at +8 plus CAnimSet::Priority at +0x4C (Ego_r.pdb's +0x54 sits 8 bytes high: its two vectors are 16 bytes, retail
// 12). Same element/comparator model as the matched insertion sort 0x00711190 (chunk 356).
// Shape: `while (first1 != last1 && first2 != last2) { if (comp(*first2, *first1)) *result = *first2++; else *result =
// *first1++; ++result; } return copy(first2, last2, copy(first1, last1, result));` -- copy() is STLport's counted
// `__copy(first, last, result, random_access_iterator_tag, Distance*)`, both inlined; last2 is re-read from its argument
// slot each iteration (VC7.1 runs out of registers with ebp holding the priority).
// Label: catalogued as Dinkumware `_Merge<_List_const_iterator<_List_val<CAnimSet> >*, ..., CAnimSetItPriorityLessThan>`.
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/0070e2a0/respell/00710310 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Descriptive: STLport specialization from native caller 00711340.
// Leaf: ??$merge@PAU?$_List_iterator@VCAnimSet@@U?$_Const_traits@VCAnimSet@@@std@@@std@@PAU12@PAU12@VCAnimSetItPriorityLessThan@@@std@@YIPAU?$_List_iterator@VCAnimSet@@U?$_Const_traits@VCAnimSet@@@std@@@0@PAU10@0000VCAnimSetItPriorityLessThan@@@Z
// Flags: /O2 /Oy /W3
#include "fable_compiler.h"
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CANIMSETITPRIORITYLESSTHAN
#define FABLE_RETAIL_CANIMSET_SORT_PRIORITY_PASS33
#include "engine/CAnimSetItPriorityLessThan.h"
typedef std::list<CAnimSet>::const_iterator AnimIterator;
inline bool CAnimSetItPriorityLessThan::operator()(const AnimIterator& a,const AnimIterator& b) const {
    return (*a).GetPriority()<(*b).GetPriority();
}
namespace std {

inline AnimIterator* __copy(AnimIterator* first, AnimIterator* last, AnimIterator* result, const random_access_iterator_tag&, int*)
{
    for (int n = last - first; n > 0; --n) {
        *result = *first;
        ++first;
        ++result;
    }
    return result;
}

inline AnimIterator* copy(AnimIterator* first, AnimIterator* last, AnimIterator* result)
{
    return __copy(first, last, result, random_access_iterator_tag(), (int*)0);
}


template<class I1,class I2,class O,class C> O __fastcall merge(I1 first1, I1 last1, I2 first2, I2 last2,
                                   O result, C comp)
{
    while (first1 != last1 && first2 != last2) {
        if (comp(*first2, *first1)) {
            *result = *first2;
            ++first2;
        }
        else {
            *result = *first1;
            ++first1;
        }
        ++result;
    }
    return copy(first2, last2, copy(first1, last1, result));
}
template AnimIterator* __fastcall merge(AnimIterator*,AnimIterator*,AnimIterator*,AnimIterator*,AnimIterator*,CAnimSetItPriorityLessThan);
}
