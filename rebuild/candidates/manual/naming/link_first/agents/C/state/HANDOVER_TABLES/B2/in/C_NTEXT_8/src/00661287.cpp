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
#pragma optimize("y", off)
#pragma optimize("s", on)

namespace std {

struct __false_type { __false_type() { } };

struct _Rb_tree_node_base;
template <class T> struct _Const_traits { };            // the iterator of a set is its const_iterator (STLport 4.6 stl/_set.h)
template <class T, class Traits> struct _Rb_tree_iterator {           // one node pointer
    _Rb_tree_node_base* _M_node;
    _Rb_tree_iterator() { }
    _Rb_tree_iterator(_Rb_tree_node_base* x) : _M_node(x) { }
};

template <class T> class allocator;
template <class T, class A = allocator<T> > class vector { public:
    T* _M_start;
    T* _M_finish;
    T* _M_end_of_storage;
};

template <class C> class back_insert_iterator { public:
    C* container;
    explicit back_insert_iterator(C& x) : container(&x) { }
};

template <class I, class O> O __fastcall __copy_aux(I first, I last, O result, const __false_type& tag);   // 0x0066124B

template <class I, class O> O __fastcall copy(I first, I last, O result)
{
    return __copy_aux(first, last, result, __false_type());
}

}
template std::back_insert_iterator<std::vector<long> > __fastcall std::copy(std::_Rb_tree_iterator<long, std::_Const_traits<long> >, std::_Rb_tree_iterator<long, std::_Const_traits<long> >, std::back_insert_iterator<std::vector<long> >);
