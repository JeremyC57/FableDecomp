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
