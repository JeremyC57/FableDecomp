// Behaviour test for 0x00429B02 std::list<long>::erase(iterator): the node leaves the ring, its block is freed, and the iterator to the next node comes back.
// Links with the row's object: the template member is instantiated there, the list below only declares it.
#include <stdlib.h>
#include <stdio.h>

namespace std {
template <class _Tp> class allocator;
template <class _Tp> struct _Nonconst_traits;
struct _List_node_base { _List_node_base* _M_next; _List_node_base* _M_prev; };
template <class _Tp, class _Traits> struct _List_iterator {
    _List_node_base* _M_node;
    _List_iterator(_List_node_base* node) : _M_node(node) { }
    _List_iterator(const _List_iterator& other) : _M_node(other._M_node) { }
};
template <class _Tp, class _Alloc> class list {
public:
    typedef _List_iterator<_Tp, _Nonconst_traits<_Tp> > iterator;
    _List_node_base* _M_node;
    iterator erase(iterator position);                                 // 0x00429B02
};
}
typedef std::list<long, std::allocator<long> > CLongList;
struct SLongNode : std::_List_node_base { long value; };

static SLongNode* Append(std::_List_node_base* head, long value)
{
    SLongNode* node = (SLongNode*)malloc(sizeof(SLongNode));
    node->value = value;
    node->_M_next = head;
    node->_M_prev = head->_M_prev;
    head->_M_prev->_M_next = node;
    head->_M_prev = node;
    return node;
}

int main()
{
    std::_List_node_base head = { &head, &head };
    SLongNode* a = Append(&head, 1);
    SLongNode* b = Append(&head, 2);
    SLongNode* c = Append(&head, 3);
    CLongList longs;
    longs._M_node = &head;

    CLongList::iterator next = longs.erase(CLongList::iterator(b));    // the middle one: the next node comes back
    if (next._M_node != c || a->_M_next != c || c->_M_prev != a) return 1;
    next = longs.erase(CLongList::iterator(c));                        // the last one: the head node comes back
    if (next._M_node != &head || a->_M_next != &head || head._M_prev != a) return 1;
    next = longs.erase(CLongList::iterator(a));                        // the only one: the list is empty
    if (next._M_node != &head || head._M_next != &head || head._M_prev != &head) return 1;
    puts("LINKEDLIST_UNLINK_FREE_PASS");
    return 0;
}
