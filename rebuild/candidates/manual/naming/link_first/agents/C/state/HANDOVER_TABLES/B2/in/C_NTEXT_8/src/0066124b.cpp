// std::__copy_aux(_Rb_tree_iterator<long> first, _Rb_tree_iterator<long> last, back_insert_iterator<vector<long> > result, const __false_type&) -- STLport _algobase.h: forwards a set<long> range to std::__copy with an input_iterator_tag and a null distance pointer
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0066124B, 32 bytes, `ret 0Ch` (__fastcall: hidden result in ecx, the unused tag in edx).
// Leaf: ??$__copy_aux@U?$_Rb_tree_iterator@JU?$_Const_traits@J@std@@@std@@V?$back_insert_iterator@V?$vector@JV?$allocator@J@std@@@std@@@2@@std@@YI?AV?$back_insert_iterator@V?$vector@JV?$allocator@J@std@@@std@@@0@U?$_Rb_tree_iterator@JU?$_Const_traits@J@std@@@0@0V10@ABU__false_type@0@@Z
// Callee: 0x006611F7 std::__copy (the loop that pushes each node value into the vector).
// Identity: its only caller 0x00661287 std::copy hands it a one-byte __false_type temporary in edx; that one is called by
//   CTCVillage::OnSerialise 0x0065CE9B with PlayersCrimes, set<long> in Ego_r.pdb.
// Shape: size TU with a frame pointer; the input_iterator_tag temporary is homed in the dead top byte of the last argument slot.
#pragma optimize("s", on)
#pragma optimize("y", off)
namespace std {
struct __false_type { __false_type() { } };
struct input_iterator_tag { input_iterator_tag() { } };
template <class T> class allocator;
template <class T, class A = allocator<T> > class vector;
template <class T> struct _Const_traits { };            // the iterator of a set is its const_iterator (STLport 4.6 stl/_set.h)
template <class T, class Traits> struct _Rb_tree_iterator {
    void* _M_node;
    _Rb_tree_iterator(void* node) : _M_node(node) { }
};
template <class C> class back_insert_iterator { public:
    C* container;
    explicit back_insert_iterator(C& target) : container(&target) { }
};
template <class I, class O, class D> O __fastcall __copy(I first, I last, O result, const input_iterator_tag&, D*);
template <class I, class O> O __fastcall __copy_aux(I first, I last, O result, const __false_type&)
{
    return __copy(first, last, result, input_iterator_tag(), (int*)0);
}
}
template std::back_insert_iterator<std::vector<long> > __fastcall std::__copy_aux(std::_Rb_tree_iterator<long, std::_Const_traits<long> >, std::_Rb_tree_iterator<long, std::_Const_traits<long> >, std::back_insert_iterator<std::vector<long> >, const std::__false_type&);
