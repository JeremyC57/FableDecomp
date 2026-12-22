// Behaviour test for 0x00C21EA0: the playback goes to slot 8 (Remove) of the list at set +0x228, once. The row's own source is compiled in.
#include <cstdio>
#include <cstdlib>
#include "../src/compiled/00/c2/CIsThingAlive_operator_00c21ea0.cpp"

static void* g_list = 0; static void* g_item = 0; static int g_calls = 0, g_other = 0;
struct CListStandIn {                       // the slots up to Remove
    virtual int s0() { return ++g_other; } virtual int s1() { return ++g_other; } virtual int s2() { return ++g_other; } virtual int s3() { return ++g_other; }
    virtual int s4() { return ++g_other; } virtual int s5() { return ++g_other; } virtual int s6() { return ++g_other; } virtual int s7() { return ++g_other; }
    virtual void Remove(void* item) { g_list = this; g_item = item; ++g_calls; }
    virtual int s9() { return ++g_other; }
};
int main()
{
    int ok = 1;
    CListStandIn list; int body;
    CSoundEventSet* set = (CSoundEventSet*)std::calloc(1, 0x1000);
    *(void**)((char*)set + 0x228) = *(void**)&list;
    set->RemovePlayback((CCodaPlayback*)&body);
    if (g_calls != 1 || g_other != 0 || g_list != (char*)set + 0x228 || g_item != &body) ok = 0;
    std::printf(ok ? "RB_c21ea0_OK\n" : "00c21ea0_TEST FAIL\n");
    return ok ? 0 : 1;
}
