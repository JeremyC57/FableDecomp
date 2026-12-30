// std::deque<C2DVector>::erase(iterator first, iterator last) -- STLport deque range erase: the whole deque is a clear(); otherwise shift the shorter side over the gap (copy_backward the front part up, or copy the back part down), destroy the vacated elements, free their node buffers and move the start or finish; returns start + elems_before
// Leaf: ?erase@?$deque@VC2DVector@@V?$allocator@VC2DVector@@@std@@@std@@QAE?AU?$_Deque_iterator@VC2DVector@@U?$_Nonconst_traits@VC2DVector@@@std@@@2@U32@0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A0F040, 663 bytes, thiscall `ret 24h` (hidden result pointer, first, last; the
//   16-byte iterators by value). Single caller 0x00A0FCE8 (the deque's resize). The catalog label
//   "RenderList_ProcessIteration" is a guess: the landed deque<C2DVector> model 0x00A0F350 already names this address
//   deque::erase(first, last).
// Callees: clear() @ 0x00A0EAA0 -> 0x00A0EA90 (landed), copy_backward(first, last, result) @ 0x00A0EF90 (landed,
//   /Gr `__fastcall`, hidden result in ecx), copy(first, last, result) @ 0x00A0EB40 (landed), the iterator's
//   operator+(int) const @ 0x00A0E980 and operator-(int) const @ 0x00A0EA30 (landed; out of line in this function),
//   _Destroy(first, last) @ 0x0048D490 (landed, COMDAT from another TU), _Deque_base::_M_destroy_nodes(nstart, nfinish)
//   @ 0x0048C820 (shared COMDAT; protected _Deque_base member in STLport 4.6, sweep3 RENAMES).
// Model: the shared stlport/fable_deque.h; its switch FABLE_RETAIL_STLP_DEQUE_ERASE_BODY has the body of erase.
// Shape: STLport 4.6 `erase(first, last)` verbatim (copy / copy_backward have their STLport bodies here, equal to retail: with
//   declarations only VC7.1 gives their unused results and new_start / new_finish a fresh 16-byte frame slot instead
//   of retail's dead `last` argument slot): the full-range test compares _M_cur only (operator==), n and
//   elems_before are the inline _M_subtract, `(size() - n) / 2` is a signed division. The iterator's operator+ /
//   operator- are plain bodies here (retail calls them out of line from this function, while the smaller
//   _M_fill_insert 0x00A0FAA0 inlines them).
// Flags: /Gr
#include "rebuild_abi.h"
#define FABLE_STLPORT_DEQUE_PUSH_BACK
#define FABLE_RETAIL_STLP_DEQUE_CLEAR
#define FABLE_RETAIL_STLP_STACK_SIZE_PUSH
#define FABLE_RETAIL_STLP_STACK_TOP_POP
#define FABLE_RETAIL_STLP_DEQUE_MSUBTRACT_BODY
#define FABLE_RETAIL_STLP_DEQUE_ERASE_BODY
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD       // __copy_backward 0x00A0E850
#define FABLE_RETAIL_STLP_DEQUE_COPY_BACKWARD_BODIES
#include "engine/C2DVector.h"
#include "stlport/fable_deque.h"

namespace std {
// STLport 4.6 __copy_aux @ 0x00A0E790 and copy @ 0x00A0EB40 for iterators that are no pointers; __copy 0x00A0E460 is the shared header's.
template <class _InputIter, class _OutputIter>
_OutputIter __fastcall __copy_aux(_InputIter __first, _InputIter __last, _OutputIter __result, const __false_type&)
{
    return __copy(__first, __last, __result, random_access_iterator_tag(), (int*)0);
}
template <class _InputIter, class _OutputIter>
_OutputIter __fastcall copy(_InputIter __first, _InputIter __last, _OutputIter __result)
{
    return __copy_aux(__first, __last, __result, __false_type());
}
}

template std::deque<C2DVector>::iterator std::deque<C2DVector>::erase(std::deque<C2DVector>::iterator, std::deque<C2DVector>::iterator);
