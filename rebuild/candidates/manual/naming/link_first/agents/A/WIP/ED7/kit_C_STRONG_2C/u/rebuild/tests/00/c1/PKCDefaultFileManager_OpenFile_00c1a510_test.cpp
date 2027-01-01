// Behaviour test of 0x00C1A510, run on the object of the unit: under the lock: a missing file and a refused handle are traced and answered with false; else handle and count 1 stand in a new record in the map under the next key; no memory and a taken key are only traced.
#define ROW "00c1a510"
#define PASS "00c1a510_TEST PASS"
#include "../tests/00/c1/PKCDefaultFileManagerFixture.h"
static const unsigned short g_name[] = { 'a', 0 }; static unsigned long g_attributes; static void* g_handle; static char g_want[200];
static unsigned long __stdcall Attributes(const unsigned short* n) { CHECK(n == g_name && g_locks == 1); Step('a'); return g_attributes; } static unsigned long __stdcall Error() { return 5; }
static void* __stdcall Create(const unsigned short* n, unsigned long access, unsigned long share, void* sec, unsigned long how, unsigned long flags, void* tmpl) { CHECK(n == g_name && access == 0x80000000 && share == 3 && !sec && how == 4 && !flags && !tmpl && g_locks == 1); Step('o'); return g_handle; }
static void Win() { Import("GetFileAttributesW", Attributes); Import("GetLastError", Error); Import("CreateFileW", Create); g_attributes = 0x20; g_handle = (void*)0x99; g_watch = true; }
static bool Faults(unsigned long* key) { __try { Dirty(&g_m)->OpenFile(g_name, key); } __except (1) { return true; } return false; }
static void Test()
{
    Win(); unsigned long key = 7;
    Tree(5); g_m.m_nextKey = 6; g_attributes = 0xffffffff; Quiet(); CHECK(!Dirty(&g_m)->OpenFile(g_name, &key) && key == 7 && g_m.m_nextKey == 6 && !g_breaks); sprintf(g_want, ".\\PKCDefaultFileManager.cpp(101) : GetFileAttributes for file '[%lx]' failed: 5u\n", (unsigned long)g_name); CHECK(!strcmp(g_line, g_want)); ORDER("LaHU"); Sound(5); g_attributes = 0x20;
    g_handle = (void*)-1; CHECK(!Dirty(&g_m)->OpenFile(g_name, &key) && key == 7 && g_m.m_nextKey == 6 && !g_breaks); sprintf(g_want, ".\\PKCDefaultFileManager.cpp(116) : CreateFile '[%lx]' failed: 5u\n", (unsigned long)g_name); CHECK(!strcmp(g_line, g_want)); ORDER("LaoHU"); g_handle = (void*)0x99; CHECK(g_lastLock == &g_m.m_lock);
    for (int run = 0; run < 200; ++run) {
        int n = run % 20; Tree(n); unsigned long next = NewKey(); g_m.m_nextKey = next; Quiet(); g_map.LastFound = g_nil; CHECK(Dirty(&g_m)->OpenFile(g_name, &key) && key == next && g_m.m_nextKey == next + 1 && !g_hooks); ORDER("LaonnU"); Sound(n + 1); SOpenFile* f = 0; CHECK(g_map.LastFound == 0);
        for (Node* w = g_map.Root; w != g_nil; w = next < w->Key ? w->Left : w->Right) if (w->Key == next) { f = w->Value; break; } CHECK(f && f->m_hFile == (void*)0x99 && f->m_refCount == 1 && f == (SOpenFile*)g_block[0]);
        g_m.m_nextKey = next; CHECK(Dirty(&g_m)->OpenFile(g_name, &key) && key == next && g_hooks == 1 && g_breaks == 1 && SAID(132, "Inserting tree item failed (EMEM or duplicate)")); ORDER("LaonHBU"); Sound(n + 1);
    }
    Tree(5); g_none = true; Quiet(); CHECK(Faults(&key)); CHECK(g_hooks == 1 && g_breaks == 1 && SAID(122, "EMEM"));      // without memory: the trace, then the store through the null pointer, as in Fable.exe
    SWEEP((Tree(5), g_m.m_nextKey = 6), Dirty(&g_m)->OpenFile(g_name, &key), !g_locks && !g_texts, 2); g_attributes = 0xffffffff; SWEEP((Tree(5), g_attributes = 0xffffffff), Dirty(&g_m)->OpenFile(g_name, &key), !g_locks && !g_texts, 9); LATE(Tree(5), Dirty(&g_m)->OpenFile(g_name, &key), !g_locks && !g_texts, 2); g_attributes = 0x20;
    SWEEP((Tree(5), g_handle = (void*)-1), Dirty(&g_m)->OpenFile(g_name, &key), !g_locks && !g_texts, 9); g_handle = (void*)0x99; SWEEP((Tree(5), g_m.m_nextKey = g_map.Root->Key), Dirty(&g_m)->OpenFile(g_name, &key), !g_locks && !g_texts, 9); 
    for (int k = 1; k < 10; ++k) { Tree(5); g_none = true; int caught = 0; g_fuse = k; try { Dirty(&g_m)->OpenFile(g_name, &key); } catch (int) { caught = 1; } CHECK(caught && !g_fuse && !g_locks && !g_texts); g_none = false; }
}
