// Behaviour test for 0x00C22100 CSoundEventSet::AllocateHandle: install a stack failure handler around the pool allocation, restore the default one, return the handle or -1.
// The row's own source is compiled in.
#include <cstdio>
#include <cstring>
#include "../src/compiled/00/c2/CSoundEventSet_AllocateHandle_00c22100.cpp"

static int g_dummy; static CSoundEventManager* const g_manager = (CSoundEventManager*)&g_dummy;   // only its address is used
static int g_handlerCalls = 0; static long g_free = 100, g_next = 5, g_seenKey = 0; static CSoundEventManager* g_seenManager = 0; static int g_defaultDuringCall = 0;
int PKCFailedAllocationHandler::HandleFailedAllocation(long) { return 0; }
int CPanelFailedAllocationHandler::HandleFailedAllocation(long) { ++g_handlerCalls; g_seenKey = m_key; g_seenManager = m_pManager; return 0; }
CPanelFailedAllocationHandler::CPanelFailedAllocationHandler(CSoundEventManager* manager, long key) : m_pManager(manager), m_key(key) { }
long PKCHandleBasedMemoryPool::Allocate(long* handle, long size)         // stand-in for 0x00C28C20
{
    if (FailureHandler == &DefaultFailureHandler) ++g_defaultDuringCall;
    if (size > g_free) { FailureHandler->HandleFailedAllocation(size); return 0; }
    g_free -= size; *handle = g_next++; return 1;
}
inline void* operator new(size_t, void* p, int) { return p; }

int main()
{
    static long raw[(sizeof(CSoundEventSet) + 3) / 4]; CSoundEventSet* set = (CSoundEventSet*)raw;   // the pool's own constructor is another row
    PKCHandleBasedMemoryPool& pool = set->m_pool; new (&pool.DefaultFailureHandler, 0) PKCFailedAllocationHandler; pool.FailureHandler = &pool.DefaultFailureHandler;
    int ok = (char*)&pool.FailureHandler - (char*)&pool == 0x38;
    if (set->AllocateHandle(g_manager, 60, 7) != 5 || pool.FailureHandler != &pool.DefaultFailureHandler) ok = 0;
    if (set->AllocateHandle(g_manager, 60, 9) != -1 || g_handlerCalls != 1 || g_seenKey != 9 || g_seenManager != g_manager) ok = 0;
    if (pool.FailureHandler != &pool.DefaultFailureHandler) ok = 0;
    if (set->AllocateHandle(g_manager, 40, 1) != 6 || g_defaultDuringCall != 0) ok = 0;
    std::printf(ok ? "00c22100_TEST PASS\n" : "00c22100_TEST FAIL\n");
    return ok ? 0 : 1;
}
