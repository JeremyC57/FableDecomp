// Behaviour of CODA_SourceSetGain (0x00C35AF0): the row's own source passes the gain to the source behind the handle.
#include <cstdio>
#include <cstdlib>
#define private public
#define protected public
#include "../src/compiled/00/c3/global_CODASetSourceVolume_00c35af0.cpp"
#undef private
#undef protected
template <class V> static V& At(void* object, int offset) { return *(V*)((char*)object + offset); }
CCodaObjectBase::~CCodaObjectBase() { }
extern "C" void __cdecl CodaFree(void*) { }
static void* g_self = 0; static float g_gain = 0.0f; static int g_calls = 0;
void CCodaSource::SetGain(float gain) { g_self = this; g_gain = gain; ++g_calls; }
int main()
{
    static double memory[80];
    CODA_SourceSetGain(memory, 0.5f);
    int ok = g_calls == 1 && g_self == memory && g_gain == 0.5f;
    std::printf(ok ? "00c35af0_TEST PASS\n" : "00c35af0_TEST FAIL\n");
    return ok ? 0 : 1;
}
