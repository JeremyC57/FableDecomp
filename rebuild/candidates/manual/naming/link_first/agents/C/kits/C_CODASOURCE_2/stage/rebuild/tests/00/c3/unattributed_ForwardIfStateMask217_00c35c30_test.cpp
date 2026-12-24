// Behaviour of CODA_SourceStop (0x00C35C30): the row's own source stops a source only when a bit of 0x217 is set in its status, and passes the whole 64-bit time.
#include <cstdio>
#include <cstdlib>
#define private public
#define protected public
#include "../src/compiled/00/c3/unattributed_ForwardIfStateMask217_00c35c30.cpp"
#undef private
#undef protected
template <class V> static V& At(void* object, int offset) { return *(V*)((char*)object + offset); }
CCodaObjectBase::~CCodaObjectBase() { }
extern "C" void __cdecl CodaFree(void*) { }
static void* g_self = 0; static __int64 g_time = 0; static int g_calls = 0;
void CCodaSource::Stop(CREFTIME time) { g_self = this; g_time = time; ++g_calls; }
int main()
{
    static double memory[80]; unsigned int& status = At<unsigned int>(memory, 0x10); const __int64 time = ((__int64)3 << 32) + 5; int ok = 1;
    for (int bit = 0; bit < 32; ++bit) {
        status = 1u << bit; g_calls = 0; g_self = 0; g_time = 0;
        CODA_SourceStop(memory, time + bit);
        int playing = (0x217 >> bit) & 1; if (bit > 9) playing = 0;
        ok = ok && g_calls == playing && (!playing || (g_self == memory && g_time == time + bit));
    }
    status = 0; g_calls = 0; CODA_SourceStop(memory, time); ok = ok && g_calls == 0;
    std::printf(ok ? "00c35c30_TEST PASS\n" : "00c35c30_TEST FAIL\n");
    return ok ? 0 : 1;
}
