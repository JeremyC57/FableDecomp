// Behaviour test of 0x00C55F00: links with the row's object, the callees are supplied here.
#include <stdio.h>
#include <string.h>
class CSalBaseReverb { public: unsigned char m_raw[0x220]; };
class CSalOpenALReverb : public CSalBaseReverb { public: CSalOpenALReverb(); };
class CSalOpenAL { public: virtual CSalBaseReverb* CreateReverb(); };
static int g_fail = 0;
#define CHECK(c) do { if (!(c)) { g_fail = 1; printf("check failed: line %d\n", __LINE__); } } while (0)
static double g_block[0x220 / 8]; static void* g_give = g_block; static int g_ctor = 0;
extern "C" void* __cdecl CodaMalloc(unsigned int size) { CHECK(size == 0x220); return g_give; }
extern "C" void __cdecl CodaFree(void*) { CHECK(0); }
CSalOpenALReverb::CSalOpenALReverb() { CHECK(this == (void*)g_block); ++g_ctor; }
int main()
{
    static CSalOpenAL openal;
    CHECK(openal.CSalOpenAL::CreateReverb() == (void*)g_block && g_ctor == 1);
    g_give = 0;
    CHECK(openal.CSalOpenAL::CreateReverb() == 0 && g_ctor == 1);               // no memory: no constructor call
    if (g_fail) return 1;
    printf("00c55f00_TEST PASS\n");
    return 0;
}
