// 0x00471BE9 std::list<COpinionTransientOffset>::erase(first, last): the row's function on malloc'd nodes: the range leaves the list, the end is returned
#include "../src/compiled/00/47/CRetailListSListValue18_erase_00471be9.cpp"
#include <stdio.h>
#include <stdlib.h>
struct Node { Node* next; Node* prev; unsigned char value[0x18]; };
int main()
{
    Node head; Node* n[4]; Node* storage = &head; int i; head.next = head.prev = &head;
    for (i = 0; i < 4; ++i) { n[i] = (Node*)malloc(sizeof(Node)); n[i]->prev = head.prev; n[i]->next = &head; head.prev->next = n[i]; head.prev = n[i]; }
    TTransientOffsets& x = *(TTransientOffsets*)(void*)&storage;
    TTransientOffsets::iterator first = x.begin(); ++first; TTransientOffsets::iterator last = first; ++last; ++last;
    TTransientOffsets::iterator r = x.erase(first, last);             // the two middle nodes
    bool ok = (void*)r._M_node == n[3] && head.next == n[0] && n[0]->next == n[3] && n[3]->prev == n[0] && head.prev == n[3];
    r = x.erase(x.end(), x.end());                                    // an empty range
    ok = ok && (void*)r._M_node == &head && head.next == n[0] && head.prev == n[3];
    x.erase(x.begin(), x.end());
    ok = ok && head.next == &head && head.prev == &head;
    printf(ok ? "00471be9_TEST PASS\n" : "00471be9_TEST FAIL\n");
    return ok ? 0 : 1;
}
