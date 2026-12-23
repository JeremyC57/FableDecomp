// Behaviour test of 0x00CAFF70: links with the row's object, the callees are supplied here.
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
void* CBaseList::RemoveI(POSITION pos)
{
    CNode* n = (CNode*)pos;
    if (n->Prev()) n->Prev()->SetNext(n->Next()); else m_pFirst = n->Next();
    if (n->Next()) n->Next()->SetPrev(n->Prev()); else m_pLast = n->Prev();
    --m_Count; return n->GetData();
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
    CCmdQueue* q = Queue(); static Cmd c[4]; static CBaseList::CNode n[3];
    for (int i = 0; i < 3; ++i) { c[i].m_com.m_refs = 1; n[i].SetData(&c[i]); n[i].SetPrev(i == 1 ? &n[0] : 0); n[i].SetNext(i == 0 ? &n[1] : 0); }
    c[2].m_bStream = 1; AT(CBaseList::CNode*, 0x20) = &n[0]; AT(CBaseList::CNode*, 0x24) = &n[1]; AT(CBaseList::CNode*, 0x38) = AT(CBaseList::CNode*, 0x3c) = &n[2];
    CHECK(q->CCmdQueue::Remove(C(c[3])) == (long)0x80040216 && g_advise == 0);                     // VFW_E_NOT_FOUND
    CHECK(q->CCmdQueue::Remove(C(c[1])) == 0 && c[1].m_com.m_refs == 0 && Data(0x20, 0) == &c[0] && Data(0x20, 1) == 0 && Data(0x38, 0) == &c[2]);
    CHECK(q->CCmdQueue::Remove(C(c[2])) == 0 && c[2].m_com.m_refs == 0 && Data(0x38, 0) == 0 && c[0].m_com.m_refs == 1 && g_advise == 2);
    CHECK(Free(&AT(CRITICAL_SECTION, 8)));
    if (g_fail) return 1;
    printf("00caff70_TEST PASS\n");
    return 0;
}
