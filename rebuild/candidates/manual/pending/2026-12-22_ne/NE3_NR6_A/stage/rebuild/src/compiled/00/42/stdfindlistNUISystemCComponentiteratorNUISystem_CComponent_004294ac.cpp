// std::__find<list<NUISystem::CActionParam*>::iterator, NUISystem::CActionParam*>(first, last, val, input_iterator_tag) -- STLport 4.6 _algo.c, input form
// Leaf: ??$__find@U?$_List_iterator@PAVCActionParam@NUISystem@@U?$_Nonconst_traits@PAVCActionParam@NUISystem@@@std@@@std@@PAVCActionParam@NUISystem@@@std@@YI?AU?$_List_iterator@PAVCActionParam@NUISystem@@U?$_Nonconst_traits@PAVCActionParam@NUISystem@@@std@@@0@U10@0ABQAVCActionParam@NUISystem@@ABUinput_iterator_tag@0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004294AC; size-optimised TU.
// Name: called only by std::find 0x0042A2EC, whose only caller is CManager::RemoveUIActionParam 0x0041D1C8 (list<CActionParam*> UIActionParams).
#pragma optimize("s", on)
namespace NUISystem { class CActionParam; }
namespace std {
struct input_iterator_tag {};
template <class T> struct _Nonconst_traits {};
struct _List_node_base {
    _List_node_base* _M_next;
    _List_node_base* _M_prev;
};
template <class T> struct _List_node : _List_node_base {
    T _M_data;
};
struct _List_iterator_base {
    _List_node_base* _M_node;
    _List_iterator_base(_List_node_base* x) : _M_node(x) {}
    void _M_incr() { _M_node = _M_node->_M_next; }
    bool operator==(const _List_iterator_base& y) const { return _M_node == y._M_node; }
    bool operator!=(const _List_iterator_base& y) const { return _M_node != y._M_node; }
};
template <class T, class Traits> struct _List_iterator : _List_iterator_base {
    typedef _List_iterator<T, _Nonconst_traits<T> > iterator;
    _List_iterator(_List_node_base* x) : _List_iterator_base(x) {}
    _List_iterator(const iterator& x) : _List_iterator_base(x._M_node) {}
    T& operator*() const { return ((_List_node<T>*)_M_node)->_M_data; }
    _List_iterator& operator++() { _M_incr(); return *this; }
};
template <class InputIter, class T>
InputIter __fastcall __find(InputIter first, InputIter last, const T& val, const input_iterator_tag&)
{
    while (first != last && !(*first == val))
        ++first;
    return first;
}
typedef _List_iterator<NUISystem::CActionParam*, _Nonconst_traits<NUISystem::CActionParam*> > _ListIter;
template _ListIter __fastcall __find(_ListIter, _ListIter, NUISystem::CActionParam* const&,
                                              const input_iterator_tag&);
}