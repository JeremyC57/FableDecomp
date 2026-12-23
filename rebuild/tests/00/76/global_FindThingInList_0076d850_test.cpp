// Behaviour test for 0076d850 (std::find over a const_iterator): the find front end forwards to the tagged loop and returns the first node holding the thing, or last.
#include <cstdio>

class CThing { public: long m_id; };

struct SThingListNode {
    SThingListNode* m_pNext;
    SThingListNode* m_pPrev;
    CThing*         m_pItem;
};

struct CThingListIterator {
    SThingListNode* m_pNode;
    CThingListIterator() { }

};

struct CIteratorTag { CIteratorTag() { } };

CThingListIterator __find(CThingListIterator first, CThingListIterator last, const CThing* const& value, const CIteratorTag&)
{
    while (first.m_pNode != last.m_pNode && first.m_pNode->m_pItem != value)
        first.m_pNode = first.m_pNode->m_pNext;
    return first;
}

CThingListIterator find(CThingListIterator first, CThingListIterator last, const CThing* const& value)
{
    return __find(first, last, value, CIteratorTag());
}

int main()
{
    CThing a = { 1 }, b = { 2 }, c = { 3 };
    SThingListNode head, n1, n2;
    head.m_pNext = &n1; n1.m_pNext = &n2; n2.m_pNext = &head;
    head.m_pPrev = &n2; n1.m_pPrev = &head; n2.m_pPrev = &n1;
    head.m_pItem = 0; n1.m_pItem = &a; n2.m_pItem = &b;
    CThingListIterator first, last;
    first.m_pNode = &n1; last.m_pNode = &head;
    const CThing* pa = &a; const CThing* pb = &b; const CThing* pc = &c;
    if (find(first, last, pb).m_pNode != &n2 || find(first, last, pa).m_pNode != &n1
        || find(first, last, pc).m_pNode != &head) { std::printf("0076d850_TEST FAIL\n"); return 1; }
    std::printf("0076d850_TEST PASS\n");
    return 0;
}