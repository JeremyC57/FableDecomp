// 0x00471B73 std::list<COpinionTransientOffset>::operator=: the row's function on real nodes. The element copies are its own; the range erase and the range insert are recorded.
#include "../src/compiled/00/47/CRetailList00471b73_operator_00471b73.cpp"
#include <stdio.h>
#include <string.h>
struct Node { Node* next; Node* prev; unsigned char value[0x18]; };
static int g_erase, g_insert; static void *g_first, *g_last, *g_pos;
template<> TTransientOffsets::iterator TTransientOffsets::erase(TTransientOffsets::iterator first, TTransientOffsets::iterator last)
{ ++g_erase; g_first = first._M_node; g_last = last._M_node; return last; }
template<> template<> void TTransientOffsets::insert<TTransientOffsets::const_iterator>(TTransientOffsets::iterator pos, TTransientOffsets::const_iterator first, TTransientOffsets::const_iterator last)
{ ++g_insert; g_pos = pos._M_node; g_first = (void*)first._M_node; g_last = (void*)last._M_node; }
static void Link(Node* head, Node* n, int count, int seed)
{
    head->next = head->prev = head;
    for (int i = 0; i < count; ++i) { memset(n[i].value, seed + i, 0x18); n[i].prev = head->prev; n[i].next = head; head->prev->next = &n[i]; head->prev = &n[i]; }
}
int main()
{
    static Node ha, hb, a[4], b[4]; Node* sa = &ha; Node* sb = &hb;
    TTransientOffsets& x = *(TTransientOffsets*)(void*)&sa; const TTransientOffsets& y = *(const TTransientOffsets*)(const void*)&sb;
    Link(&ha, a, 3, 1); Link(&hb, b, 2, 0x40);                        // the target is longer: two copies, the third node is erased
    bool ok = &(x = y) == &x && memcmp(a[0].value, b[0].value, 0x18) == 0 && memcmp(a[1].value, b[1].value, 0x18) == 0 && a[2].value[0] == 3
        && g_erase == 1 && g_insert == 0 && g_first == &a[2] && g_last == &ha;
    Link(&ha, a, 1, 1); Link(&hb, b, 3, 0x50); g_erase = 0;           // the target is shorter: one copy, the rest is inserted before the end
    x = y;
    ok = ok && memcmp(a[0].value, b[0].value, 0x18) == 0 && g_erase == 0 && g_insert == 1 && g_pos == &ha && g_first == &b[1] && g_last == &hb;
    g_insert = 0; x = x;                                              // itself: nothing
    ok = ok && g_erase == 0 && g_insert == 0;
    printf(ok ? "00471b73_TEST PASS\n" : "00471b73_TEST FAIL\n");
    return ok ? 0 : 1;
}
