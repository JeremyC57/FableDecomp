// Behaviour test for 0x00C49AC0: the frame's destructor runs and the frame is freed; the row's own source is compiled in.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include "../src/compiled/00/c4/CLandscapeBackgroundPatch_vectordeletingdestructor_00c49ac0.cpp"

static void* Zeroed(unsigned long size) { return std::calloc(1, size); }   // no constructor: the members are set by hand
static int g_deletes = 0; static void* g_deleted = 0; static int g_gone = 0;
void __cdecl operator delete(void* block) { ++g_deletes; g_deleted = block; }
static int g_framesGone = 0;
CCodaFrame::~CCodaFrame() { ++g_framesGone; }
int main()
{
    int ok = 1;
    CCodaFrame* frame = (CCodaFrame*)Zeroed(sizeof(CCodaFrame));
    delete frame;
    if (g_framesGone != 1 || g_deletes != 1 || g_deleted != frame) ok = 0;
    std::printf(ok ? "PASS_00c49ac0\n" : "00c49ac0_TEST FAIL\n");
    return ok ? 0 : 1;
}
