// Behaviour test for 0x00C22080 CPanelFailedAllocationHandler::HandleFailedAllocation: evict the first idle buffer, else the
// first busy one unless it covers the key; detach, release and delete it and return 1, else return 0. The row's own source is compiled in.
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include "../src/compiled/00/c2/CPanelFailedAllocationHandler_OnAllocationFailed_00c22080.cpp"

static int g_log[16]; static int g_n = 0;
static CStreamBuffer* g_idle; static CStreamBuffer* g_busy; static CPanel* g_panel;
static int Id(CStreamBuffer* b) { return b->_pad00[0]; }
bool CStreamBuffer::Covers(long key) { return m_size >= key; }
void CStreamBuffer::Release(CPanel* panel) { if (panel == g_panel) g_log[g_n++] = 100 + Id(this); }
CStreamBuffer::~CStreamBuffer() { g_log[g_n++] = 200 + Id(this); }
void CPanel::DetachBuffer(CStreamBuffer* b) { g_log[g_n++] = Id(b); if (g_idle == b) g_idle = 0; else g_busy = 0; }
#define V(n) void CStreamBufferQueue::n() { std::exit(3); }
V(v00) V(v01) V(v02) V(v03) V(v04) V(v05) V(v06) V(v07) V(v08) V(v09) V(v10)
CStreamBuffer* CStreamBufferQueue::GetFirst() { return this == &g_panel->m_idleBuffers ? g_idle : this == &g_panel->m_busyBuffers ? g_busy : (std::exit(4), (CStreamBuffer*)0); }
int PKCFailedAllocationHandler::HandleFailedAllocation(long) { return 0; }
CPanelFailedAllocationHandler::CPanelFailedAllocationHandler(CSoundEventManager* manager, long key) : m_pManager(manager), m_key(key) { }

static CStreamBuffer* Make(long size, int id) { CStreamBuffer* b = (CStreamBuffer*)::operator new(sizeof(CStreamBuffer)); std::memset(b, 0, sizeof *b); b->m_size = size; b->_pad00[0] = (unsigned char)id; return b; }

int main()
{
    g_panel = new CPanel; g_idle = Make(10, 1); g_busy = Make(50, 2);
    CPanelFailedAllocationHandler h((CSoundEventManager*)g_panel, 40); PKCFailedAllocationHandler* p = &h;   // called through slot 1 of the base, as the pool does
    int ok = 1;
    if (p->HandleFailedAllocation(64) != 1 || g_n != 3 || g_log[0] != 1 || g_log[1] != 101 || g_log[2] != 201) ok = 0;   // idle first
    if (p->HandleFailedAllocation(64) != 0 || g_n != 3) ok = 0;                // busy buffer covers the key: kept
    h.m_key = 60;
    if (p->HandleFailedAllocation(64) != 1 || g_n != 6 || g_log[3] != 2 || g_log[4] != 102 || g_log[5] != 202) ok = 0;   // busy too small: evicted
    if (p->HandleFailedAllocation(64) != 0 || g_n != 6) ok = 0;                // both queues empty
    std::printf(ok ? "00c22080_TEST PASS\n" : "00c22080_TEST FAIL\n");
    return ok ? 0 : 1;
}
