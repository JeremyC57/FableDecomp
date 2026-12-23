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
//   (`lea ecx,[esp+40h]`), which VC7.1 does only with a same-TU noinline _M_insert_overflow that reads the value and
//   never touches the (unnamed) tag. The hidden result pointer sits in the `push ecx` word across the call.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_BACK_INSERTER
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#include "stlport/fable_containers.h"
#include "engine/CCrimeWaitingForBribe.h"

namespace std {
template <class T> struct _Deque_iterator_base {
    T*  _M_cur;                                             // +0x00
    T*  _M_first;                                           // +0x04
    T*  _M_last;                                            // +0x08
    T** _M_node;                                            // +0x0c
};
template <class T, class Traits> struct _Deque_iterator : public _Deque_iterator_base<T> {
    typedef _Deque_iterator<T, Traits> _Self;
    _Deque_iterator(const _Self& __x) : _Deque_iterator_base<T>(__x) { }
    static unsigned int _S_buffer_size() { return 128 / sizeof(T); }
    int operator-(const _Self& __x) const
    {
        unsigned int __buffer_size = _S_buffer_size();
        return int(__buffer_size) * (_M_node - __x._M_node - 1) + (_M_cur - _M_first) + (__x._M_last - __x._M_cur);
    }
    void _M_set_node(T** __new_node)
    {
        _M_last = (_M_first = *(_M_node = __new_node)) + int(_S_buffer_size());
    }
    _Self& operator++()
    {
        if (++_M_cur == _M_last) {
            _M_set_node(_M_node + 1);
            _M_cur = _M_first;
        }
        return *this;
    }
    T& operator*() const { return *_M_cur; }
};

}

template std::back_insert_iterator<std::vector<CCrimeWaitingForBribe> > __fastcall std::__copy(std::_Deque_iterator<CCrimeWaitingForBribe, std::_Nonconst_traits<CCrimeWaitingForBribe> >, std::_Deque_iterator<CCrimeWaitingForBribe, std::_Nonconst_traits<CCrimeWaitingForBribe> >, std::back_insert_iterator<std::vector<CCrimeWaitingForBribe> >, const std::random_access_iterator_tag&, int*);
