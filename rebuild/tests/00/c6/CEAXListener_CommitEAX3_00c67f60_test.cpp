// Behaviour test for 0x00C67F60 CEAXListener::CommitEAX3 (GameCODA 2.10 EAX4Translation.obj): the row's own unit is included (no pasted
// copy); AddToChangesList 0x00C5FFB0 and CEAXBuffer::CommitEAX3 0x00C65A00 are recording stubs. Each dirty bit queues its field and is
// cleared: 0x2000000 the scaled distance factor (listener update 4), 0x1000000 the whole EAX 3 reverb (which also clears bits 0..23), bit n
// (0..23) reverb property n + 2; 0x4000000 marks every buffer's EAX 3 state dirty (0x400000) and commits it. The result is 0.
#define FABLE_TEST_CEAXLISTENER_ACCESS
#include "../src/compiled/00/c6/CEAXListener_CommitEAX3_00c67f60.cpp"
#include "../tests/00/c6/EAX4TranslationFixture.inc"
static int g_n = 0, g_id[40]; static unsigned long g_prop[40]; static void* g_ptr[40];
void CEAXListener::AddToChangesList(IDENTIFIER id, unsigned long prop, void* p, long) { g_id[g_n] = id; g_prop[g_n] = prop; g_ptr[g_n] = p; ++g_n; }
static int g_bufferCommits = 0;
int CEAXBuffer::CommitEAX3() { ++g_bufferCommits; return 0; }
struct CEAXListenerTestAccess {
    static int Commit(CEAXListener& l) { return l.CommitEAX3(); }
};
int main()
{
    static EaxStorage<CEAXListener> s;
    {   // distance factor
        CEAXListener& l = s.reset(); g_n = 0;
        l.m_dwEAX3Changes = 0x2000000; l.m_Source.eax4Context.flDistanceFactor = 2.0f; l.m_Listener.flDistanceFactor = 1.5f;
        CHECK(CEAXListenerTestAccess::Commit(l) == 0);
        CHECK(g_n == 1 && g_id[0] == LISTENERUPDATE && g_prop[0] == 4 && g_ptr[0] == &l.m_Dest.flDistanceFactor);
        CHECK(l.m_Dest.flDistanceFactor == 3.0f && l.m_dwEAX3Changes == 0);
    }
    {   // whole reverb wins over the single fields
        CEAXListener& l = s.reset(); g_n = 0;
        l.m_dwEAX3Changes = 0x1000000 | 0x00ffffff;
        CHECK(CEAXListenerTestAccess::Commit(l) == 0);
        CHECK(g_n == 1 && g_id[0] == EAX3LISTENER && g_prop[0] == EAXREVERB_ALLPARAMETERS && g_ptr[0] == &l.m_Dest.eax3LP);
        CHECK(l.m_dwEAX3Changes == 0);
    }
    {   // single fields: bit n -> property n + 2, in bit order
        CEAXListener& l = s.reset(); g_n = 0;
        l.m_dwEAX3Changes = 0x00ffffff;
        CHECK(CEAXListenerTestAccess::Commit(l) == 0);
        CHECK(g_n == 24);
        for (int i = 0; i < g_n && i < 24; ++i) CHECK(g_id[i] == EAX3LISTENER && g_prop[i] == (unsigned long)(i + 2));
        CHECK(g_ptr[0] == &l.m_Dest.eax3LP.ulEnvironment && g_ptr[3] == &l.m_Dest.eax3LP.lRoom && g_ptr[23] == &l.m_Dest.eax3LP.ulFlags);
        CHECK(l.m_dwEAX3Changes == 0);
    }
    {   // buffers: each one marked and committed
        static EaxStorage<CEAXBuffer> b0, b1; static EaxStorage<CEAXBufferList> n0, n1;
        CEAXBuffer& x = b0.reset(); CEAXBuffer& y = b1.reset(); CEAXBufferList& a = n0.reset(); CEAXBufferList& c = n1.reset();
        a.lpEAXBuffer = &x; a.lpNext = &c; c.lpEAXBuffer = &y; c.lpNext = 0;
        CEAXListener& l = s.reset(); g_n = 0; g_bufferCommits = 0; l.m_lpBufferList = &a; l.m_dwEAX3Changes = 0x4000000;
        CHECK(CEAXListenerTestAccess::Commit(l) == 0);
        CHECK(g_bufferCommits == 2 && x.m_dwEAX3Changes == 0x400000 && y.m_dwEAX3Changes == 0x400000 && l.m_dwEAX3Changes == 0 && g_n == 0);
    }
    if (g_fails == 0) printf("00c67f60_TEST PASS\n"); else printf("00c67f60_TEST FAIL (%d)\n", g_fails);
    return g_fails != 0;
}
