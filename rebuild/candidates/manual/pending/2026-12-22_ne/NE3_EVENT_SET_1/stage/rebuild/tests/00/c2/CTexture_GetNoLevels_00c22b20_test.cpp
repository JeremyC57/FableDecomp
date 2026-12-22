// Behaviour test for 0x00C22B20: Free hands the object to slot 0 of the pool once and then clears the caller's pointer. The row's own source is compiled in.
#include <cstdio>
#include "../src/compiled/00/c2/CTexture_GetNoLevels_00c22b20.cpp"

static void* g_pool = 0; static void* g_object = 0; static int g_calls = 0, g_other = 0;
struct CPoolStandIn {                       // the pool's two virtual slots
    virtual void Return(void* object) { g_pool = this; g_object = object; ++g_calls; }
    virtual void* Take() { ++g_other; return 0; }
    unsigned long words[8];
};
int main()
{
    int ok = 1;
    CPoolStandIn pool; int body; CSoundEventGroup* object = (CSoundEventGroup*)&body;
    ((PKCFrallocStatic<CSoundEventGroup>*)&pool)->Free(object);
    if (g_calls != 1 || g_other != 0 || g_pool != &pool || g_object != &body || object != 0) ok = 0;
    ((PKCFrallocStatic<CSoundEventGroup>*)&pool)->Free(object);        // a null pointer is handed on as well
    if (g_calls != 2 || g_object != 0) ok = 0;
    std::printf(ok ? "PASS_00c22b20\n" : "00c22b20_TEST FAIL\n");
    return ok ? 0 : 1;
}
