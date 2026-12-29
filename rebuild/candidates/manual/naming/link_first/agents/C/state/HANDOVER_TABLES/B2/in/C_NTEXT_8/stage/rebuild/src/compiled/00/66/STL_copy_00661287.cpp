// std::copy(_Rb_tree_iterator<long> first, _Rb_tree_iterator<long> last, back_insert_iterator<vector<long> > result) -- STLport copy of a set<long> range into a vector through a back inserter: forwards to __copy_aux with a __false_type tag and returns the advanced inserter
// Leaf: ??$copy@U?$_Rb_tree_iterator@JU?$_Const_traits@J@std@@@std@@V?$back_insert_iterator@V?$vector@JV?$allocator@J@std@@@std@@@2@@std@@YI?AV?$back_insert_iterator@V?$vector@JV?$allocator@J@std@@@std@@@0@U?$_Rb_tree_iterator@JU?$_Const_traits@J@std@@@0@0V10@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00661287, 30 bytes, `ret 0Ch` (__fastcall: hidden result in ecx).
// Callee: 0x0066124B std::__copy_aux(first, last, result, const __false_type&) (__fastcall: hidden result in ecx, tag
// in edx, `ret 0Ch`; landed), which in turn calls __copy(..., const input_iterator_tag&,
// (ptrdiff_t*)0) @ 0x006611F7 -- that loop pushes each node value (+0x10) through vector::push_back 0x00485FF3 and
// steps with _Rb_tree_increment 0x004292C0.
// Identity: the only caller (0x0065CEE9, CTCVillage
// persistence) reserves a local vector<long>, calls this with (tree->leftmost, tree header, &vector) into a
// result slot, and hands the vector to CPersistContext::TransferVector<long> 0x005815D6; the member is
// PlayersCrimes, set<long> in Ego_r.pdb.
// Shape: the empty tag argument is a 1-byte temporary VC homes in a dead argument slot (`lea edx,[ebp+13h]`, the top
// byte of the `result` slot), so the tag class has a user constructor (value-initialisation would store a zero byte);
// the iterators are one-word classes pushed by value (implicit copy); the inserter has STLport's user constructor, which
// makes the by-value result go through the hidden pointer (an aggregate would come back in eax); the hidden result
// pointer is parked in esi and returned in eax.
// EBP frame kept as in the rest of this module (optimize("y", off)).
#define FABLE_RETAIL_STLP_BACK_INSERTER
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#pragma optimize("y", off)
#pragma optimize("s", on)
typedef std::set<long>::iterator CSetIterator;
typedef std::back_insert_iterator<std::vector<long> > CVectorInserter;
namespace std {
template <class I, class O> O FABLE_FASTCALL __copy_aux(I first, I last, O result, const __false_type&);   // 0x0066124B
template <class I, class O> O FABLE_FASTCALL copy(I first, I last, O result)
{
    return __copy_aux(first, last, result, __false_type());
}
}
template CVectorInserter FABLE_FASTCALL std::copy(CSetIterator, CSetIterator, CVectorInserter);
