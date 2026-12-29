// std::__copy<_Rb_tree_iterator<long>,back_insert_iterator<vector<long> >,int>(first, last, result, const input_iterator_tag&, int*) -- push every key of a set<long> range onto a vector through a back inserter
// Leaf: ??$__copy@U?$_Rb_tree_iterator@JU?$_Const_traits@J@std@@@std@@V?$back_insert_iterator@V?$vector@JV?$allocator@J@std@@@std@@@2@H@std@@YI?AV?$back_insert_iterator@V?$vector@JV?$allocator@J@std@@@std@@@0@U?$_Rb_tree_iterator@JU?$_Const_traits@J@std@@@0@0V10@ABUinput_iterator_tag@0@PAH@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006611F7, 51 bytes, `__fastcall` (hidden result in ecx, the empty tag reference in
// edx; first, last, the back inserter and the null distance pointer on the stack, `ret 10h`). Only caller: std::copy
// @ 0x0066124B (`push 0`, tag at [ebp+13h]; manifest "ConstructString" is propagated), the CTCVillage serialiser's copy of
// PlayersCrimes (set<long>) into a vector<long> (whose reserve 0x00660684 it called first).
// Callees: vector<long>::push_back(const long&) @ 0x00485FF3 (the inserter's operator=, `mov ecx,ebx`: the container
// pointer is the inserter's only member), _Rb_global<bool>::_M_increment @ 0x004292C0 (cdecl, the set iterator's ++).
// Label correction: the catalog "MemoryAllocator_IterateAllocatedAreas" is descriptive; this is STLport `__copy` for
// input iterators.
// Shape: STLport verbatim `for (; first != last; ++result, ++first) *result = *first; return result;` -- the key
// address is node+0x10, the inserter's container pointer stays in ebx and is stored through the hidden pointer; the
// back_insert_iterator has a user constructor, so it is returned in memory.
// Opt: size TU (`optimize("s", on)`; `jmp` to the loop test).
#define FABLE_RETAIL_STLP_BACK_INSERTER
#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_OUTOFLINE
#define FABLE_RETAIL_STLP_COPY_INPUT_NOINLINE
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#pragma optimize("s", on)
namespace std { template <> _Rb_tree_node_base* __cdecl _Rb_global<bool>::_M_increment(_Rb_tree_node_base* node); }   // 0x004292C0
typedef std::set<long>::iterator CSetIterator;
typedef std::back_insert_iterator<std::vector<long> > CVectorInserter;
template CVectorInserter FABLE_FASTCALL std::__copy(CSetIterator, CSetIterator, CVectorInserter, const std::input_iterator_tag&, ptrdiff_t*);
