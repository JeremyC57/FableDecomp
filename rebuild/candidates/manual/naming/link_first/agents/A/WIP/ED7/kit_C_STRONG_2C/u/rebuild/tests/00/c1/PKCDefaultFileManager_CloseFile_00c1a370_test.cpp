// Behaviour test of 0x00C1A370, run on the object of the unit: under the lock: unknown file traces line 65; one reference less, on the last one the file leaves the map, its handle is closed and its record freed; a count of zero traces line 68 and breaks.
#define ROW "00c1a370"
#define PASS "00c1a370_TEST PASS"
#include "../tests/00/c1/PKCDefaultFileManagerFixture.h"
static unsigned long Pick(int n, bool known) { Node* o[64]; Walk(g_map.Root, 0, o, 0); unsigned long k = known ? o[Random(n)]->Key : NewKey(); return k; } static Node* At(unsigned long key) { Node* n = g_map.Root; while (n != g_nil && n->Key != key) n = key < n->Key ? n->Left : n->Right; return n; }
static void* g_closed; static int __stdcall Shut(void* h) { g_closed = h; Step('h'); return 1; }
static void Test()
{
    Import("CloseHandle", Shut); int gone = 0, zero = 0; g_watch = true;
    for (int run = 0; run < 600; ++run) {
        int n = run % 30; bool known = n && run % 4; Tree(n); unsigned long key = Pick(n, known); Node* f = At(key); SOpenFile* file = known ? f->Value : 0; unsigned long refs = known ? file->m_refCount = Random(3) : 9; void* handle = known ? file->m_hFile : 0; bool hook = run % 7 != 0; g_pfnAssertHook = hook ? Sink : 0; g_closed = 0;
        Quiet(); Dirty(&g_m)->CloseFile(key); 
        CHECK(g_lastLock == &g_m.m_lock && !g_locks && !g_texts); Sound(refs == 1 ? n - 1 : n);
        if (!known) { CHECK(SAID(65, "something has gone wrong here") && !g_breaks && g_hooks == (hook ? 1 : 0)); ORDER(hook ? "LHU" : "LU"); continue; }
        if (refs == 1) { ++gone; CHECK(!Has(g_map.Root, key) && g_closed == handle && g_deleted == file && file->m_refCount == 0 && g_map.LastFound == 0); ORDER("LdhdU"); continue; }
        CHECK(file->m_refCount == refs - 1 && Has(g_map.Root, key) && !g_closed); if (refs) ORDER("LU"); else { ++zero; CHECK(SAID(68, "Reference count for file out of sync") && g_breaks == 1 && g_hooks == (hook ? 1 : 0)); ORDER(hook ? "LHBU" : "LBU"); }
    }
    CHECK(gone > 100 && zero > 100); unsigned long key; SWEEP((Tree(9), key = Pick(9, true), At(key)->Value->m_refCount = 0), Dirty(&g_m)->CloseFile(key), !g_locks && !g_texts, 9); LATE((Tree(9), key = Pick(9, true), At(key)->Value->m_refCount = 0), Dirty(&g_m)->CloseFile(key), !g_locks && !g_texts, 2);
    SWEEP(Tree(3), Dirty(&g_m)->CloseFile(1), !g_locks && !g_texts, 7); LATE(Tree(3), Dirty(&g_m)->CloseFile(1), !g_locks && !g_texts, 2);
}
