// Leaf: ??$__copy@U?$_List_iterator@VCHeroMarriageInfo@@U?$_Nonconst_traits@VCHeroMarriageInfo@@@std@@@std@@V?$back_insert_iterator@V?$vector@VCHeroMarriageInfo@@V?$allocator@VCHeroMarriageInfo@@@std@@@std@@@2@H@std@@YI?AV?$back_insert_iterator@V?$vector@VCHeroMarriageInfo@@V?$allocator@VCHeroMarriageInfo@@@std@@@std@@@0@U?$_List_iterator@VCHeroMarriageInfo@@U?$_Nonconst_traits@VCHeroMarriageInfo@@@std@@@0@0V10@ABUinput_iterator_tag@0@PAH@Z
// std::back_insert_iterator<std::vector<CHeroMarriageInfo, std::allocator<CHeroMarriageInfo>>> std::__copy<std::_List_iterator<CHeroMarriageInfo, std::_Nonconst_traits<CHeroMarriageInfo>>, std::back_insert_iterator<std::vector<CHeroMarriageInfo, std::allocator<CHeroMarriageInfo>>>, int>(std::_List_ite
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005810AE, length 44 bytes, `ret 10h`; size-optimised TU.
// Name: the STLport 4.6 form of this body on its real element types (no PDB name set lists this instance).
#include "fable_compiler.h"
#pragma optimize("s", on)

#include "engine/CHeroMarriageInfo.h"            // PDB layout, 0x18 bytes (only passed by reference here)

#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_BACK_INSERTER
#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_OUTOFLINE
#include "stlport/fable_containers.h"

namespace std {
// STLport 4.6 _algobase.h; the list iterator's comparison and step are written out on its node.
template <class I, class O, class D> O __fastcall __copy(I first, I last, O result, const input_iterator_tag&, D*)
{
    for (; first._M_node != last._M_node; first._M_node = first._M_node->_M_next, ++result)
        *result = *first;
    return result;
}
}
typedef std::list<CHeroMarriageInfo>::iterator TIterator;
typedef std::back_insert_iterator<std::vector<CHeroMarriageInfo> > TOut;
template TOut __fastcall std::__copy(TIterator, TIterator, TOut, const std::input_iterator_tag&, int*);
