// Leaf: ??$__copy@U?$_List_iterator@VCHeroMarriageInfo@@U?$_Nonconst_traits@VCHeroMarriageInfo@@@std@@@std@@V?$back_insert_iterator@V?$vector@VCHeroMarriageInfo@@V?$allocator@VCHeroMarriageInfo@@@std@@@std@@@2@H@std@@YI?AV?$back_insert_iterator@V?$vector@VCHeroMarriageInfo@@V?$allocator@VCHeroMarriageInfo@@@std@@@std@@@0@U?$_List_iterator@VCHeroMarriageInfo@@U?$_Nonconst_traits@VCHeroMarriageInfo@@@std@@@0@0V10@ABUinput_iterator_tag@0@PAH@Z
// std::back_insert_iterator<std::vector<CHeroMarriageInfo, std::allocator<CHeroMarriageInfo>>> std::__copy<std::_List_iterator<CHeroMarriageInfo, std::_Nonconst_traits<CHeroMarriageInfo>>, std::back_insert_iterator<std::vector<CHeroMarriageInfo, std::allocator<CHeroMarriageInfo>>>, int>(std::_List_ite
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005810AE, length 44 bytes, `ret 10h`; size-optimised TU.
// Name: the STLport 4.6 form of this body on its real element types (no PDB name set lists this instance).
#include "fable_compiler.h"
#pragma optimize("s", on)

#include "engine/CHeroMarriageInfo.h"            // PDB layout, 0x18 bytes (only passed by reference here)

namespace std {
struct input_iterator_tag { input_iterator_tag() { } };
struct _List_node_base { _List_node_base* _M_next; _List_node_base* _M_prev; };
template <class T> struct _List_node : public _List_node_base { T _M_data; };                  // +0x08
template <class T> struct _Nonconst_traits;
template <class T, class Traits> struct _List_iterator {
    _List_node_base* _M_node;
    FABLE_FORCEINLINE _List_iterator(const _List_iterator& o) : _M_node(o._M_node) { }
    FABLE_FORCEINLINE T& operator*() const { return ((_List_node<T>*)_M_node)->_M_data; }
    FABLE_FORCEINLINE _List_iterator& operator++() { _M_node = _M_node->_M_next; return *this; }
    FABLE_FORCEINLINE bool operator!=(const _List_iterator& o) const { return _M_node != o._M_node; }
};
template <class T> class allocator;
template <class T, class A = allocator<T> > class vector {
public:
    T* _M_start;
    T* _M_finish;
    T* _M_end_of_storage;
    void push_back(const T& x);                  // 0x00580500
};
template <class C> class back_insert_iterator {
protected:
    C* container;
public:
    explicit back_insert_iterator(C& x) : container(&x) { }
    FABLE_FORCEINLINE back_insert_iterator& operator=(const CHeroMarriageInfo& value) { container->push_back(value); return *this; }
    FABLE_FORCEINLINE back_insert_iterator& operator*() { return *this; }
    FABLE_FORCEINLINE back_insert_iterator& operator++() { return *this; }
};
template <class I, class O, class D> O __fastcall __copy(I first, I last, O result, const input_iterator_tag&, D*)
{
    for (; first != last; ++first, ++result)
        *result = *first;
    return result;
}
typedef _List_iterator<CHeroMarriageInfo, _Nonconst_traits<CHeroMarriageInfo> > TIterator;
typedef back_insert_iterator<vector<CHeroMarriageInfo> > TOut;
template TOut __fastcall __copy(TIterator, TIterator, TOut, const input_iterator_tag&, int*);
}
