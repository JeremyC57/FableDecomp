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
