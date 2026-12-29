// Behaviour test for 0x00C54F30: CSalSw3DVoice::Mix(buffer, channels, reverb) -- filters one block of a 3D voice and hands it to the renderer
// Every state of the reverb (none, idle, active) and of the EAX object (none, versions 0 to 2); the samples that each step gets, the alignment of the two blocks, the order.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __fastcall Function(void* self, void* edx, void* buffer, unsigned int channels, bool reverb);
#pragma comment(linker, "/alternatename:@Function@20=?Mix@CSalSw3DVoice@@UAEXAAVCSalSwBuffer@@I_N@Z")
extern "C" { char g_sal[0x1D8]; void* g_salPointer = g_sal; }
#pragma comment(linker, "/alternatename:?g_pSal@@3PAVCSalPlatform@@A=_g_salPointer")
extern "C" { char g_coda[0x100]; }
#pragma comment(linker, "/alternatename:?CODA@@3VCCodaContext@@A=_g_coda")
static char g_self[0x248], g_mixer[0x40], g_reverb[8], g_eax[0xF0], g_buffer[0x20]; static short g_data[0x400]; static void* g_table[5]; static void* g_render[1];
static bool Same(const short* block, int add) { if ((long)block & 15) return false; for (int i = 0; i < 128; ++i) if (block[i] != g_data[0x100 + i] + add) return false; return true; }
static void Bad() { CHECK(!"another slot"); }
extern "C" void __fastcall Environment(void* filter, void*, short* to, const short* from) { CHECK(filter == g_self + 0x230 && to != from && Same(from, 0)); for (int i = 0; i < 128; ++i) to[i] = (short)(from[i] + 1); Log("environment"); }
extern "C" void __fastcall ReverbMix(void* self, void*, const short* block) { CHECK(self == g_self && Same(block, 1)); Log("reverb"); }
extern "C" void __fastcall Direct(void* filter, void*, short* block) { CHECK(filter == g_self + 0x224 && Same(block, 0)); for (int i = 0; i < 128; ++i) block[i] = (short)(block[i] + 2); Log("direct"); }
static void __fastcall Render(void* render, void*, const short* block, int** outputs) { CHECK(render == g_render && Same(block, 2) && outputs == (int**)(g_mixer + 4)); Log("render"); }
extern "C" void __fastcall Remove(void* buffer, void*, unsigned int count) { CHECK(buffer == g_buffer && count == 0x80); Log("remove"); }
#pragma comment(linker, "/alternatename:?Process@CSalIIRFilter@@QAEXPAFPBF@Z=@Environment@16")
#pragma comment(linker, "/alternatename:?Process@CSalIIRFilter@@QAEXPAF@Z=@Direct@12")
#pragma comment(linker, "/alternatename:?ProcessReverbMix@CSalSw3DVoice@@AAEXPBF@Z=@ReverbMix@12")
#pragma comment(linker, "/alternatename:?Remove@CSalSwBuffer@@QAEXI@Z=@Remove@12")
int main()
{
    int i; for (i = 0; i < 0x400; ++i) g_data[i] = (short)(i * 7 - 900); for (i = 0; i < 5; ++i) g_table[i] = (void*)Bad; g_table[2] = (void*)Render; g_render[0] = g_table; At<void*>(g_self, 0x220) = g_render; At<void*>(g_sal, 0x58) = g_mixer;
    At<void*>(g_buffer, 4) = g_data; At<int>(g_buffer, 0x0C) = 4; At<int>(g_buffer, 0x10) = 2; At<int>(g_buffer, 0x14) = 0x80;      // the read cursor counts objects of four bytes
    for (int k = 0; k < 24; ++k) {
        bool reverb = (k & 1) != 0; int state = k / 2 % 3, version = k / 6 - 1; At<void*>(g_sal, 0x17C) = state ? g_reverb : 0; g_reverb[4] = state == 2; At<void*>(g_coda, 0x18) = version < 0 ? 0 : g_eax; At<int>(g_eax, 0xE8) = version; Function(g_self, 0, g_buffer, k, reverb);
        EXPECT(!reverb ? "direct render remove " : state == 2 || (state == 0 && version == 1) ? "environment reverb direct render remove " : state == 1 ? "environment direct render remove " : "direct render remove ");
    }
    for (i = 0; i < 0x400; ++i) CHECK(g_data[i] == (short)(i * 7 - 900));
    printf(g_fails ? "00c54f30_TEST FAIL\n" : "00c54f30_TEST PASS\n");
    return g_fails ? 1 : 0;
}
