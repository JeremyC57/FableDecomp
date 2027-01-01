// Behaviour test of 0x00C1A070, run on the object of the unit: under the lock: unknown file false and nothing stored; known file: the size of its handle is stored, 0xFFFFFFFF is stored too and answered with false.
#define ROW "00c1a070"
#define PASS "00c1a070_TEST PASS"
#include "../tests/00/c1/PKCDefaultFileManagerFixture.h"
static unsigned long Pick(int n, bool known) { Node* o[64]; Walk(g_map.Root, 0, o, 0); unsigned long k = known ? o[Random(n)]->Key : NewKey(); return k; } static Node* At(unsigned long key) { Node* n = g_map.Root; while (n != g_nil && n->Key != key) n = key < n->Key ? n->Left : n->Right; return n; }
static void* g_file_; static unsigned long g_size_; static unsigned long __stdcall Size(void* h, unsigned long* high) { CHECK(h == g_file_ && !high && g_locks == 1); Step('g'); return g_size_; }
static void Test()
{
    Import("GetFileSize", Size); int seen = 0;
    for (int run = 0; run < 300; ++run) {
        int n = run % 20; bool known = n && run % 3; Tree(n); unsigned long key = Pick(n, known), size = 77; g_file_ = known ? At(key)->Value->m_hFile : 0; g_size_ = run % 4 == 1 ? 0xffffffff : run * 1000003u; Take(0);
        bool ok = Dirty(&g_m)->GetFileSize(key, &size); CHECK(ok == (known && g_size_ != 0xffffffff)); CHECK(size == (known ? g_size_ : 77)); CHECK(g_lastLock == &g_m.m_lock && !g_locks); ORDER(known ? "LgU" : "LU"); seen += known;
        if (known) { CHECK(g_map.LastFound == At(key)); g_map.LastFound = ((Shot*)g_shots[0])->map.LastFound; } Take(1); CHECK(Same(0, 1));
    }
    CHECK(seen > 100); unsigned long s; Tree(3); SWEEP(Quiet(), Dirty(&g_m)->GetFileSize(1, &s), !g_locks, 1);
}
