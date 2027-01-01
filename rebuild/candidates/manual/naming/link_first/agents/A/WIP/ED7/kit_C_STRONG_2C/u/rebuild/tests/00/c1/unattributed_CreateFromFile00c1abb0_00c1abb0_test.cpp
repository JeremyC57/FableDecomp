// Behaviour test of 0x00C1ABB0, run on the object of the unit: opens the file and returns a new handle object for its key; 0 when the file does not open or there is no memory.
#define ROW "00c1abb0"
#define PASS "00c1abb0_TEST PASS"
#include "../tests/00/c1/PKCDefaultFileManagerFixture.h"
static const unsigned short g_name[] = { 'a', 0 }; static unsigned long g_attributes; static void* g_handle; static char g_want[200];
static unsigned long __stdcall Attributes(const unsigned short* n) { CHECK(n == g_name && g_locks == 1); Step('a'); return g_attributes; } static unsigned long __stdcall Error() { return 5; }
static void* __stdcall Create(const unsigned short* n, unsigned long access, unsigned long share, void* sec, unsigned long how, unsigned long flags, void* tmpl) { CHECK(n == g_name && access == 0x80000000 && share == 3 && !sec && how == 4 && !flags && !tmpl && g_locks == 1); Step('o'); return g_handle; }
static void Win() { Import("GetFileAttributesW", Attributes); Import("GetLastError", Error); Import("CreateFileW", Create); g_attributes = 0x20; g_handle = (void*)0x99; g_watch = true; }
static void Test()
{
    Win(); Tree(5); unsigned long next = NewKey(); g_m.m_nextKey = next; Quiet(); CAudioFile* f = Dirty(&g_m)->PKCDefaultFileManager::Open(g_name); CHECK(f == (CAudioFile*)g_block[2] && g_handleManager == &g_m && g_handleKey == next && g_size == sizeof(CDefaultAudioFile)); ORDER("LaonnUnA"); Sound(6);
    g_attributes = 0xffffffff; CHECK(Dirty(&g_m)->PKCDefaultFileManager::Open(g_name) == 0); ORDER("LaHU"); g_attributes = 0x20;
    Tree(5); next = NewKey(); SWEEP((Tree(5), g_m.m_nextKey = 6), Dirty(&g_m)->PKCDefaultFileManager::Open(g_name), !g_locks && !g_texts && g_blocks != 3, 4);
}
