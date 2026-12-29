// Behaviour test for 0x00C5B0F0: CSalSwBaseVoice::Mix(buffer, channels, reverb) -- mixes one block of the voice through its virtual functions
// With and without the reverb; one, two and six channels in, no to six channels out; the count of outputs is read again after every channel.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __fastcall Function(void* self, void* edx, void* buffer, unsigned int channels, bool reverb);
#pragma comment(linker, "/alternatename:@Function@20=?Mix@CSalSwBaseVoice@@MAEXAAVCSalSwBuffer@@I_N@Z")
extern "C" { char g_sal[0x1D8]; void* g_salPointer = g_sal; }
#pragma comment(linker, "/alternatename:?g_pSal@@3PAVCSalPlatform@@A=_g_salPointer")
static void* g_table[28]; static char g_self[0x200], g_out[0x20], g_buffer[0x20], g_reverb[1]; static unsigned int g_channels, g_next, g_stop;
static void Bad() { CHECK(!"another slot"); }
static void __fastcall Reverb(void* self, void*, void* reverb, void* buffer, unsigned int channels) { CHECK(self == g_self && reverb == g_reverb && buffer == g_buffer && channels == g_channels && g_next == 0); Log("reverb"); }
static void __fastcall Channel(void* self, void*, void* buffer, unsigned int to, unsigned int from) { CHECK(self == g_self && buffer == g_buffer && to == g_next && from == (g_channels == 1 ? 0 : g_next)); if (++g_next == g_stop) At<unsigned int>(g_out, 0x10) = g_stop; Log("channel"); }
extern "C" void __fastcall Remove(void* buffer, void*, unsigned int count) { CHECK(buffer == g_buffer && count == 0x80); Log("remove"); }
#pragma comment(linker, "/alternatename:?Remove@CSalSwBuffer@@QAEXI@Z=@Remove@12")
int main()
{
    for (int i = 0; i < 28; ++i) g_table[i] = (void*)Bad; g_table[25] = (void*)Reverb; g_table[26] = (void*)Channel; At<void*>(g_self, 0) = g_table; At<void*>(g_self, 0xD8) = g_out; At<void*>(g_sal, 0x17C) = g_reverb;
    static const unsigned int in[3] = { 1, 2, 6 }, out[4] = { 0, 1, 2, 6 }; static const char* want[5] = { "remove ", "channel remove ", "channel channel remove ", "channel channel channel remove ", "channel channel channel channel channel channel remove " };
    for (int k = 0; k < 48; ++k) {
        bool reverb = (k & 1) != 0, stops = k >= 24; g_channels = in[k / 2 % 3]; unsigned int n = out[k / 6 % 4]; At<unsigned int>(g_out, 0x10) = n; g_next = 0; g_stop = stops && n == 6 ? 3 : 0; if (g_stop) n = 3; Function(g_self, 0, g_buffer, g_channels, reverb);
        char text[128]; strcpy(text, reverb ? "reverb " : ""); strcat(text, want[n == 6 ? 4 : n]); EXPECT(text); CHECK(g_next == n);
    }
    printf(g_fails ? "00c5b0f0_TEST FAIL\n" : "00c5b0f0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
