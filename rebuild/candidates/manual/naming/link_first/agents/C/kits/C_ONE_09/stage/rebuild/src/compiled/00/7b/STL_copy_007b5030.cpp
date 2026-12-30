// std::__copy(_Deque_iterator<CCrimeWaitingForBribe> first, _Deque_iterator<CCrimeWaitingForBribe> last, back_insert_iterator<vector<CCrimeWaitingForBribe> > result, const random_access_iterator_tag&, int*) -- STLport random-access copy of a deque range into a vector through a back inserter: n = last - first push_backs walking the deque nodes, returns the inserter
// Leaf: ??$__copy@U?$_Deque_iterator@VCCrimeWaitingForBribe@@U?$_Nonconst_traits@VCCrimeWaitingForBribe@@@std@@@std@@V?$back_insert_iterator@V?$vector@VCCrimeWaitingForBribe@@V?$allocator@VCCrimeWaitingForBribe@@@std@@@std@@@2@H@std@@YI?AV?$back_insert_iterator@V?$vector@VCCrimeWaitingForBribe@@V?$allocator@VCCrimeWaitingForBribe@@@std@@@std@@@0@U?$_Deque_iterator@VCCrimeWaitingForBribe@@U?$_Nonconst_traits@VCCrimeWaitingForBribe@@@std@@@0@0V10@ABUrandom_access_iterator_tag@0@PAH@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x007B5030, 170 bytes (+2 int3), `ret 28h`: /Gr __fastcall returning the 4-byte
//   back_insert_iterator through the hidden pointer in ecx; the tag reference is the first register-eligible argument
//   (edx, unused); first and last (16-byte deque iterators), the inserter and the distance pointer on the stack.
// Callees: vector<CCrimeWaitingForBribe>::_M_insert_overflow(pointer, const T&, const __false_type&, size_type, bool)
//   0x007B4BE0 (the inline vector::push_back's growth path).
// Identity: called by __copy_aux 0x007B51B0 (copy 0x007B52B0 -> __copy_aux -> __copy), the CTCGuard save path copying
//   deque PendingCrimes into a vector<CCrimeWaitingForBribe>. Catalog label "Vector_InsertRange_8byte_Deque" is
//   descriptive.
// Shape: STLport `for (_Distance __n = __last - __first; __n > 0; --__n) { *__result = *__first; ++__first;
//   ++__result; } return __result;` with the deque iterator's `_M_subtract` (16 * (node gap - 1) + the two partial
//   runs), `_M_increment` (cur in esi, last in ebp, node in ebx; `lea ebp,[esi+80h]` after the node step) and the
//   inserter's vector::push_back inline. The inserter's container is copied to edi and the count is spilled into the
//   inserter's dead argument slot; the empty __false_type tag of the growth call is homed on that same live slot
//   (`lea ecx,[esp+40h]`), which VC7.1 does only when it sees the body of _M_insert_overflow (below, the text of its row),
//   which never touches the (unnamed) tag. The hidden result pointer sits in the `push ecx` word across the call.
#define FABLE_RETAIL_STLP_BACK_INSERTER
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_RETAIL_STLP_DEQUE_MSUBTRACT_BODY
#define FABLE_RETAIL_STLP_STACK_SIZE_PUSH
#define FABLE_RETAIL_STLP_STACK_TOP_POP
#include "engine/CCrimeWaitingForBribe.h"
#include "stlport/fable_deque.h"
namespace std {
template back_insert_iterator<vector<CCrimeWaitingForBribe> > __fastcall
__copy<_Deque_iterator<CCrimeWaitingForBribe, _Nonconst_traits<CCrimeWaitingForBribe> >, back_insert_iterator<vector<CCrimeWaitingForBribe> >, int>(
    _Deque_iterator<CCrimeWaitingForBribe, _Nonconst_traits<CCrimeWaitingForBribe> >, _Deque_iterator<CCrimeWaitingForBribe, _Nonconst_traits<CCrimeWaitingForBribe> >,
    back_insert_iterator<vector<CCrimeWaitingForBribe> >, const random_access_iterator_tag&, int*);
}