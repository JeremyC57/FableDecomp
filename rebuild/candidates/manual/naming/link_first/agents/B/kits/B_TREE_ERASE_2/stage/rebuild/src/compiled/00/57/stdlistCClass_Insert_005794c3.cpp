// std::list<CClass*>::_Insert(iterator where, const_iterator first, const_iterator last, std::input_iterator_tag) -- inserts a copy of every element of [first, last) before where, one node at a time
// Leaf: ??$_Insert@V?$CListIterator@PAVCClass@@@@@?$CList@PAVCClass@@@@QAEXV?$CListIterator@PAVCClass@@@@00Uinput_iterator_tag@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005794C3, 48 bytes, `ret 10h`. Callers: 0x0057979B, 0x00706C53. Callee: the list's
// insert(iterator, const T&) @ 0x0042AB33, called under its landed name std::list<long>::insert (the element is one 4-byte word). Same body as 0x0053CAA0.
// Shape: see 0x0053CAA0 -- `where` built in its slot, the returned iterator in the dead `first` slot. Size TU.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_LIST_INSERT_OUTOFLINE
#include "stlport/fable_containers.h"
class CClass;
template <class T> struct SListNode {             // VC6-era Dinkumware list node
    SListNode* next;                              // +0x00
    SListNode* prev;                              // +0x04
    T value;                                      // +0x08
};
template <class T> class CListIterator {          // list<T>::iterator / const_iterator: one node pointer with a user copy ctor
public:
    SListNode<T>* m_node;
    CListIterator(SListNode<T>* node) : m_node(node) {}
    CListIterator(const CListIterator& o) : m_node(o.m_node) {}
    T& operator*() const { return m_node->value; }
    CListIterator& operator++() { m_node = m_node->next; return *this; }
    bool operator!=(const CListIterator& o) const { return m_node != o.m_node; }
};
template <class T> class CList {
public:
    typedef CListIterator<T> iterator;
    unsigned char m_allocator[4];
    SListNode<T>* m_head;
    unsigned long m_size;
    template <class It> void _Insert(iterator where, It first, It last, std::input_iterator_tag)
    {
        for ( ; first != last; ++first)
            reinterpret_cast<std::list<long>*>(this)->insert(std::list<long>::iterator(reinterpret_cast<std::_List_node<long>*>(where.m_node)), reinterpret_cast<const long&>(*first));   // 0x0042AB33
    }
};
template void CList<CClass*>::_Insert(CListIterator<CClass*>, CListIterator<CClass*>, CListIterator<CClass*>, std::input_iterator_tag);