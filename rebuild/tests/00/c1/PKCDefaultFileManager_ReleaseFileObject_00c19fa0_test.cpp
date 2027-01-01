// Behaviour test of 0x00C19FA0, run on the object of the unit: a file object is destroyed through its own table; no object: line 91 is traced and the program breaks.
#define ROW "00c19fa0"
#define PASS "00c19fa0_TEST PASS"
#include "../tests/00/c1/PKCDefaultFileManagerFixture.h"
static void Test()
{
    struct File : CAudioFile { virtual bool GetSize(unsigned long*) { return false; } virtual bool Read(unsigned long, long, void*, void*, void*, void*) { return false; } virtual unsigned long GetUnitSize() { return 0; } virtual void Close() { Step('?'); } virtual ~File() { Step('f'); Fuse(); } };
    Clear(); g_watch = true; File* f = new File; Quiet(); Dirty(&g_m)->ReleaseFileObject(f); CHECK(g_deleted == f && !g_hooks && !g_breaks); ORDER("fd");
    Dirty(&g_m)->ReleaseFileObject(0); CHECK(SAID(91, "NULL File Object") && g_hooks == 1 && g_breaks == 1 && !g_texts); ORDER("HB");
    g_pfnAssertHook = 0; Dirty(&g_m)->ReleaseFileObject(0); CHECK(g_hooks == 1 && g_breaks == 2); ORDER("B"); g_pfnAssertHook = Sink;
    SWEEP(Clear(), Dirty(&g_m)->ReleaseFileObject(0), !g_texts, 8); LATE(Clear(), Dirty(&g_m)->ReleaseFileObject(0), !g_texts && !g_breaks, 1);
}
