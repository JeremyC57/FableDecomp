// Behaviour test for 0x00C22040: the object goes to Free of the pool at set +0x1f8, by reference to a copy: the caller's own pointer is not cleared. The row's own source is compiled in.
#include <cstdio>
#include <cstdlib>
#include "../src/compiled/00/c2/CTCInventoryAbilities_AddLearnedExpression_00c22040.cpp"

static void* g_pool = 0; static CCodaPlayback* g_object = 0; static int g_calls = 0;
template<> void PKCFrallocStatic<CCodaPlayback>::Free(CCodaPlayback*& object) { g_pool = this; g_object = object; object = 0; ++g_calls; }
int main()
{
    int ok = 1;
    CSoundEventSet* set = (CSoundEventSet*)std::calloc(1, 0x1000);   // no constructor: only the address of the pool is used
    int body; CCodaPlayback* object = (CCodaPlayback*)&body;
    set->ReturnPlayback(object);
    if (g_calls != 1 || g_object != (CCodaPlayback*)&body || g_pool != (char*)set + 0x1f8) ok = 0;
    if (object != (CCodaPlayback*)&body) ok = 0;
    std::printf(ok ? "EXPR_FWD_OK\n" : "00c22040_TEST FAIL\n");
    return ok ? 0 : 1;
}
