// Behaviour test for 0x00CB1900 CBaseList::RemoveHeadI (the shared engine/CBaseList.h): it hands the first node (m_pFirst) to
// CBaseList::RemoveI and returns RemoveI's result. RemoveI 0x00CB13F0 is stubbed here; the row object defines only RemoveHeadI.
// The list is never constructed (its constructors are other rows): a probe class reaches the protected members on raw storage.
#include <cstdio>
#include "engine/CBaseList.h"

static POSITION g_seen = 0;
static CBaseList* g_seenThis = 0;
static int g_calls = 0;
static int g_object = 0;

void* CBaseList::RemoveI(POSITION pos)
{
    ++g_calls; g_seen = pos; g_seenThis = this;
    return pos ? (void*)&g_object : 0;
}

struct ListProbe : CBaseList {
    void* Run(CNode* first) { m_pFirst = first; return RemoveHeadI(); }
};

int main()
{
    static unsigned long storage[sizeof(CBaseList) / sizeof(unsigned long)];
    ListProbe* list = (ListProbe*)storage;
    int fail = 0;
    CBaseList::CNode* node = (CBaseList::CNode*)&g_object;
    if (list->Run(node) != &g_object || g_seen != (POSITION)node || g_seenThis != list || g_calls != 1) fail = 1;
    if (list->Run(0) != 0 || g_seen != 0 || g_calls != 2) fail = 1;
    // PERSISTTRAITS_DTOR_OK is the row's catalog pass pattern (kept from the landed test).
    std::printf(fail ? "00cb1900_TEST FAIL\n" : "00cb1900_TEST PASS\nPERSISTTRAITS_DTOR_OK\n");
    return fail;
}
