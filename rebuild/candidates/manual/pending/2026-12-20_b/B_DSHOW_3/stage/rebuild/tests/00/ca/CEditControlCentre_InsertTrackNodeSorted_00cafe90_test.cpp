// Behaviour test of 0x00CAFE90: links with the row's object, the callees are supplied here.
#include <stdio.h>
#include <string.h>
#define FABLE_RETAIL_CBASELIST_POSITIONS
#include "engine/CCmdQueue.h"
static int g_fail = 0;
#define CHECK(c) do { if (!(c)) { g_fail = 1; printf("check failed: line %d\n", __LINE__); } } while (0)
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(CRITICAL_SECTION* section);
static bool Free(void* section) { return ((long*)section)[2] == 0 && ((long*)section)[3] == 0; }   // RecursionCount, OwningThread
static int g_advise = 0;
void CCmdQueue::SetTimeAdvise() { ++g_advise; }
static __int64 g_mem[14];                       // the queue's storage: m_Lock +0x08, m_dwAdvise +0x54, m_pClock +0x60, m_bRunning +0x64, m_StreamTimeOffset +0x68
#define AT(type, offset) (*(type*)((char*)g_mem + (offset)))
static CCmdQueue* Queue() { memset(g_mem, 0, sizeof(g_mem)); InitializeCriticalSection(&AT(CRITICAL_SECTION, 8)); return (CCmdQueue*)g_mem; }
// the list members the row calls, over the shared model
void* CBaseList::GetI(POSITION p) const { return p ? ((CNode*)p)->GetData() : 0; }
void* CBaseList::GetNextI(POSITION& rp) const { CNode* n = (CNode*)rp; rp = (POSITION)n->Next(); return n->GetData(); }
static CBaseList::CNode g_node[8]; static int g_nodes = 0;
POSITION CBaseList::AddTailI(void* pObj)
{
    CNode* n = &g_node[g_nodes++]; n->SetData(pObj); n->SetNext(0); n->SetPrev(m_pLast);
    if (m_pLast) m_pLast->SetNext(n); else m_pFirst = n;
    m_pLast = n; ++m_Count; return (POSITION)n;
}
POSITION CBaseList::AddBeforeI(POSITION pos, void* pObj)
{
    CNode* at = (CNode*)pos; CNode* n = &g_node[g_nodes++]; n->SetData(pObj); n->SetNext(at); n->SetPrev(at->Prev());
    if (at->Prev()) at->Prev()->SetNext(n); else m_pFirst = n;
    at->SetPrev(n); ++m_Count; return (POSITION)n;
}
struct Cmd {                                    // CDeferredCommand: IDeferredCommand's vtable at +0x0C, m_time +0x18, m_bStream +0x30
    struct Com {
        virtual long __stdcall QueryInterface() { return 0; } virtual unsigned long __stdcall AddRef() { return ++m_refs; } virtual unsigned long __stdcall Release() { return --m_refs; }
        int m_refs;
    };
    int m_pad[3]; Com m_com; int m_pad2; REFERENCE_TIME m_time; int m_pad3[4]; int m_bStream; int m_pad4[7];
};
static CDeferredCommand* C(Cmd& c) { return (CDeferredCommand*)&c; }
static void* Data(int list, int n) { CBaseList::CNode* p = AT(CBaseList::CNode*, list); while (p && n--) p = p->Next(); return p ? p->GetData() : 0; }
int main()
{
    CCmdQueue* q = Queue(); static Cmd c[5]; static const int t[5] = { 5, 1, 5, 9, 4 };
    CHECK((char*)&c[0].m_time - (char*)&c[0] == 0x18 && (char*)&c[0].m_bStream - (char*)&c[0] == 0x30);
    for (int i = 0; i < 5; ++i) c[i].m_time = t[i];
    c[4].m_bStream = 1;
    for (int k = 0; k < 5; ++k) CHECK(q->CCmdQueue::Insert(C(c[k])) == 0 && c[k].m_com.m_refs == 1);
    CHECK(Data(0x20, 0) == &c[1] && Data(0x20, 1) == &c[0] && Data(0x20, 2) == &c[2] && Data(0x20, 3) == &c[3] && Data(0x20, 4) == 0);   // by time, equal times in order
    CHECK(Data(0x38, 0) == &c[4] && Data(0x38, 1) == 0 && g_advise == 5);
    CHECK(Free(&AT(CRITICAL_SECTION, 8)));
    if (g_fail) return 1;
    printf("00cafe90_TEST PASS\n");
    return 0;
}
