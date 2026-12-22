// Behaviour test for 0x00C21F30: the object goes to Free of the pool at set +0x30, by reference to a copy: the caller's own pointer is not cleared. The row's own source is compiled in.
#include <cstdio>
#include <cstdlib>
#include "../src/compiled/00/c2/CTCInventoryAbilities_AddLearnedExpression_00c21f30.cpp"

static void* g_pool = 0; static CSoundEvent* g_object = 0; static int g_calls = 0;
template<> void PKCFrallocStatic<CSoundEvent>::Free(CSoundEvent*& object) { g_pool = this; g_object = object; object = 0; ++g_calls; }
int main()
{
    int ok = 1;
    CSoundEventSet* set = (CSoundEventSet*)std::calloc(1, 0x1000);   // no constructor: only the address of the pool is used
    int body; CSoundEvent* object = (CSoundEvent*)&body;
    set->ReturnEvent(object);
    if (g_calls != 1 || g_object != (CSoundEvent*)&body || g_pool != (char*)set + 0x30) ok = 0;
    if (object != (CSoundEvent*)&body) ok = 0;
    std::printf(ok ? "00c21f30_TEST PASS\n" : "00c21f30_TEST FAIL\n");
    return ok ? 0 : 1;
}
