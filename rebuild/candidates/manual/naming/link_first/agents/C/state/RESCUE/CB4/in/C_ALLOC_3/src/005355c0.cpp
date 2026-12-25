// std::list<CCountedPointer<NUISystem::CAction> >::insert(iterator pos, const CCountedPointer<NUISystem::CAction>& x) -- STLport list insert: malloc a 16-byte node, placement copy-construct the counted pointer into it (bumping the shared reference count), link it in front of `pos` and return an iterator to it
// Leaf: ?insert@?$list@V?$CCountedPointer@VCAction@NUISystem@@@@V?$allocator@V?$CCountedPointer@VCAction@NUISystem@@@@@std@@@std@@QAE?AU?$_List_iterator@V?$CCountedPointer@VCAction@NUISystem@@@@U?$_Nonconst_traits@V?$CCountedPointer@VCAction@NUISystem@@@@@std@@@2@U32@ABV?$CCountedPointer@VCAction@NUISystem@@@@@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005355C0, 67 bytes, `ret 0Ch` (__fastcall with `this` unused: the hidden
// iterator result, the by-value iterator and the element reference on the stack). Callee: malloc @ 0x00BFEA0E.
// A byte-identical twin sits at 0x00AEC6F0 (another TU). Call sites: 0x00540D8B (push_back @ 0x00540D70, `insert(end(), x)` on the list
// at this+0x15C) and 0x00540DBB.
// Shape: STLport 4.x `_Node* tmp = _M_create_node(x); n = pos._M_node; p = n->_M_prev; tmp->_M_next = n; tmp->_M_prev =
// p; p->_M_next = tmp; n->_M_prev = tmp; return iterator(tmp);` -- the node allocator is the static malloc allocator (no
// out-of-memory check), the element is built with placement new (the null test on &tmp->_M_data), and the iterator has
// user constructors, so it is returned through the hidden pointer (eax = the result address).
// Types (Ego_r.pdb): CCountedPointer<T> (8 bytes) = T* Data +0, CCPPointerInfo* Info +4; CCPPointerInfo.RefCount at +0.
// Element type: Fable.exe has two calls of this address, 0x00540D8B (CEditBox::AddActionOnEnter) and 0x00540DBB (CEditBox::AddActionOnEscape); both
// pass a list of CCountedPointer<NUISystem::CAction> (engine/NUISystem_CEditBox.h, Ego_r.pdb). The catalog's label named another element.
extern "C" void* __cdecl malloc(unsigned int size);

inline void* operator new(unsigned int, void* p) { return p; }

namespace NUISystem { class CAction; }

#include "engine/CCountedPointer.h"


namespace std {
struct _List_node_base {
    _List_node_base* _M_next;                    // +0x00
    _List_node_base* _M_prev;                    // +0x04
};

template <class T>
struct _List_node : _List_node_base {
    T _M_data;                                   // +0x08
};

template <class T> struct _Nonconst_traits;
template <class T, class _Traits>
struct _List_iterator {
    _List_node_base* _M_node;
    _List_iterator(_List_node_base* x) : _M_node(x) { }
    _List_iterator(const _List_iterator& x) : _M_node(x._M_node) { }
};

template <class T> class allocator;
template <class T, class _Alloc = allocator<T> >
class list {
public:
    typedef _List_node<T>     _Node;
    typedef _List_iterator<T, _Nonconst_traits<T> > iterator;

    _List_node_base* _M_node;                    // the sentinel node

    _Node* _M_create_node(const T& x)
    {
        _Node* p = (_Node*)malloc(sizeof(_Node));
        new (&p->_M_data) T(x);
        return p;
    }

    iterator insert(iterator pos, const T& x);
};

template <class T, class _Alloc>
typename list<T, _Alloc>::iterator list<T, _Alloc>::insert(iterator pos, const T& x)
{
    _Node* tmp = _M_create_node(x);
    _List_node_base* n = pos._M_node;
    _List_node_base* p = n->_M_prev;
    tmp->_M_next = n;
    tmp->_M_prev = p;
    p->_M_next = tmp;
    n->_M_prev = tmp;
    return tmp;
}

template class list<CCountedPointer<NUISystem::CAction> >;
}
