// Behaviour test for 0x00567FC0, on the row's own source: list<CClanMember>::push_back copies the member into a new node before the sentinel.
#include "../src/compiled/00/56/stdlistCClanMember_pushback_00567fc0.cpp"
#include <stdio.h>

static int g_copies = 0;
CWideString::CWideString(const CWideString& other) { PStringData = other.PStringData; ++g_copies; }      // 0x0099B720

int main()
{
    typedef CTCHeroOnlineScoreboard::CClanMember Member;
    typedef std::_List_node<Member> Node;
    std::_List_node_base head; head._M_next = head._M_prev = &head;
    std::_List_node_base* sentinel = &head;                                    // a list is one pointer to its sentinel
    std::list<Member>& l = *reinterpret_cast<std::list<Member>*>(&sentinel);
    long raw[2][3] = { { 0x11, 10, 0x12 }, { 0x21, 20, 0x22 } };               // Name, MemberID, Description
    l.push_back(*reinterpret_cast<Member*>(raw[0]));
    std::_List_node_base* a = head._M_next;
    l.push_back(*reinterpret_cast<Member*>(raw[1]));
    std::_List_node_base* b = head._M_prev;
    int fails = 0;
    if (a == &head || b == &head || a == b || a->_M_next != b || b->_M_prev != a || a->_M_prev != &head || b->_M_next != &head) fails |= 1;
    if (memcmp(&static_cast<Node*>(a)->_M_data, raw[0], 12) != 0 || memcmp(&static_cast<Node*>(b)->_M_data, raw[1], 12) != 0) fails |= 2;
    if (g_copies != 4) fails |= 4;
    free(a); free(b);
    printf(fails ? "00567fc0_TEST FAIL %d\n" : "00567fc0_TEST PASS\n", fails);
    return fails;
}
