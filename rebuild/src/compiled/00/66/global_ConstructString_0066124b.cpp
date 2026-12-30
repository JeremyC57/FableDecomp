// std::__copy_aux(_Rb_tree_iterator<long> first, _Rb_tree_iterator<long> last, back_insert_iterator<vector<long> > result, const __false_type&) -- STLport _algobase.h: forwards a set<long> range to std::__copy with an input_iterator_tag and a null distance pointer
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0066124B, 32 bytes, `ret 0Ch` (__fastcall: hidden result in ecx, the unused tag in edx).
// Leaf: ??$__copy_aux@U?$_Rb_tree_iterator@JU?$_Const_traits@J@std@@@std@@V?$back_insert_iterator@V?$vector@JV?$allocator@J@std@@@std@@@2@@std@@YI?AV?$back_insert_iterator@V?$vector@JV?$allocator@J@std@@@std@@@0@U?$_Rb_tree_iterator@JU?$_Const_traits@J@std@@@0@0V10@ABU__false_type@0@@Z
// Callee: 0x006611F7 std::__copy (the loop that pushes each node value into the vector).
// Identity: its only caller 0x00661287 std::copy hands it a one-byte __false_type temporary in edx; that one is called by
//   CTCVillage::OnSerialise 0x0065CE9B with PlayersCrimes, set<long> in Ego_r.pdb.
// Shape: size TU with a frame pointer; the input_iterator_tag temporary is homed in the dead top byte of the last argument slot.
#define FABLE_RETAIL_STLP_INPUT_TAG_CTOR
#define FABLE_RETAIL_STLP_BACK_INSERTER
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#pragma optimize("s", on)
#pragma optimize("y", off)
typedef std::set<long>::iterator CSetIterator;
typedef std::back_insert_iterator<std::vector<long> > CVectorInserter;
namespace std {
template <class I, class O, class D> O FABLE_FASTCALL __copy(I first, I last, O result, const input_iterator_tag&, D*);
template <class I, class O> O FABLE_FASTCALL __copy_aux(I first, I last, O result, const __false_type&)
{
    return __copy(first, last, result, input_iterator_tag(), (ptrdiff_t*)0);
}
}
template CVectorInserter FABLE_FASTCALL std::__copy_aux(CSetIterator, CSetIterator, CVectorInserter, const std::__false_type&);
