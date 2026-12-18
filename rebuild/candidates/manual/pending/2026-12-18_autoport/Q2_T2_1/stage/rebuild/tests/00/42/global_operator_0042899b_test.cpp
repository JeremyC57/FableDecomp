// Behaviour test for 0042899b: std::_List_iterator<NUISystem::CActionParam*, ...>::operator--(int) -- the postfix decrement returns the
// old position and leaves the iterator on the previous node (STLport 4.6 _list.h `_Self __tmp = *this; _M_decr(); return __tmp;`)
#include <cstdio>
struct NodeBase { NodeBase* next; NodeBase* prev; };
struct Iter {
    NodeBase* node;
    void decr() { node = node->prev; }
    Iter operator--(int) { Iter tmp = *this; decr(); return tmp; }
};
int main()
{
    NodeBase a, b, c;
    a.next = &b; a.prev = &c; b.next = &c; b.prev = &a; c.next = &a; c.prev = &b;
    Iter it; it.node = &b;
    Iter old = it--;
    Iter old2 = it--;
    int ok = sizeof(Iter) == 4 && old.node == &b && old2.node == &a && it.node == &c && b.prev == &a;
    std::printf(ok ? "OK_0042899b_DECPOST\n" : "FAIL_0042899b_DECPOST\n");
    return ok ? 0 : 1;
}
