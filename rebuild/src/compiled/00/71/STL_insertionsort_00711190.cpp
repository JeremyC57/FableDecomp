// std::__insertion_sort(CAnimSetIterator* first, CAnimSetIterator* last, CAnimSetItPriorityLessThan comp) -- STLport insertion sort of a vector of list<CAnimSet> const iterators by the anim set's Priority, everything inlined: a lower priority shifts the run up one slot and goes first, anything else sinks with the unguarded linear insert
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00711190, 153 bytes, `ret 4` (__fastcall: first in ecx, last in edx, the
// comparator slot on the stack -- the SGI/STLport algorithm TUs are /Gr). No callees: __linear_insert, copy_backward /
// __copy_backward (counted loop) and __unguarded_linear_insert are all inlined.
// Element: a 4-byte list<CAnimSet>::const_iterator (the node pointer). The comparator reads `[node+54h]` = the node's
// value at +8 plus CAnimSet::Priority at +0x4C (Ego_r.pdb puts Priority at +0x54, but its two 16-byte vectors are 12
// bytes in retail, GOTCHAS wave 23 -- the PDB offsets after them sit 8 bytes high here).
// Label: catalogued as `_Insertion_sort1<_List_const_iterator<_List_val<CAnimSet> >*, CAnimSetItPriorityLessThan>`
// (Dinkumware name); the code is STLport's `__insertion_sort`.
// Shape: the count of copy_backward is `(i - first) >> 2` from the frame constant `-4 - first` (strength-reduced), the
// moved-down copy indexes `[edi+eax-4]`; the unguarded loop re-reads the value's priority (`mov ebp,[ecx+54h]`) after
// each store because the iterator store may alias. VC7.1 leaves the helpers out of line unless they are __forceinline.
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/0070e2a0/respell/00711190 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Descriptive: STLport specialization from native caller 007114c0.
// Leaf: ??$__insertion_sort@PAU?$_List_iterator@VCAnimSet@@U?$_Const_traits@VCAnimSet@@@std@@@std@@VCAnimSetItPriorityLessThan@@@std@@YIXPAU?$_List_iterator@VCAnimSet@@U?$_Const_traits@VCAnimSet@@@std@@@0@0VCAnimSetItPriorityLessThan@@@Z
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

FABLE_FORCEINLINE AnimIterator* __copy_backward(AnimIterator* first, AnimIterator* last, AnimIterator* result,
                                                const random_access_iterator_tag&, int*)
{
    for (int n = last - first; n > 0; --n)
        *--result = *--last;
    return result;
}

FABLE_FORCEINLINE AnimIterator* copy_backward(AnimIterator* first, AnimIterator* last, AnimIterator* result)
{
    return __copy_backward(first, last, result, random_access_iterator_tag(), (int*)0);
}

FABLE_FORCEINLINE void __unguarded_linear_insert(AnimIterator* last, AnimIterator val, CAnimSetItPriorityLessThan comp)
{
    AnimIterator* next = last;
    --next;
    while (comp(val, *next)) {
        *last = *next;
        last = next;
        --next;
    }
    *last = val;
}

FABLE_FORCEINLINE void __linear_insert(AnimIterator* first, AnimIterator* last, AnimIterator val, CAnimSetItPriorityLessThan comp)
{
    if (comp(val, *first)) {
        copy_backward(first, last, last + 1);
        *first = val;
    }
    else
        __unguarded_linear_insert(last, val, comp);
}


template<class I,class C> void __fastcall __insertion_sort(I first, I last, C comp)
{
    if (first == last)
        return;
    for (I i = first + 1; i != last; ++i)
        __linear_insert(first, i, *i, comp);
}
template void __fastcall __insertion_sort(AnimIterator*,AnimIterator*,CAnimSetItPriorityLessThan);
}
