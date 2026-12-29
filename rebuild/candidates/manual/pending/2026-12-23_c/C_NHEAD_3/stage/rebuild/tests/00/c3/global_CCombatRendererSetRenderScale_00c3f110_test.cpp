// Behaviour test for 0x00C3F110: CSalPlatform::SetSWOutputConfig(config)
// All values from 0 to 256: the configuration that is stored and the channels. A change tells caps, mixer, output and reverb output; without one nothing is asked; each of the two buffers can fail.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
extern "C" bool __fastcall Function(void* self, void*, unsigned int config);
#pragma comment(linker, "/alternatename:@Function@12=?SetSWOutputConfig@CSalPlatform@@AAE_NW4COUTPUTCONFIG@@@Z")
static void __cdecl Wrong() { printf("a slot that nobody asks for\n"); exit(1); }
static void* g_table[40]; static void* TableWith(int slot, void* function) { for (int i = 0; i < 40; ++i) if (!g_table[i]) g_table[i] = (void*)Wrong; g_table[slot] = function; return g_table; }
static long g_sal[0x200 / 4], g_mixer[0x30 / 4];
extern "C" { long g_caps[0x100 / 4]; } static void *g_output, *g_reverb; static int g_channels; static bool g_outputOk, g_reverbOk;
#pragma comment(linker, "/alternatename:?g_SalCaps@@3U_CCAPS@@A=_g_caps")
extern "C" void __fastcall Reset(long* self) { CHECK(self == g_mixer && self[8] == g_channels && g_caps[0x7c / 4] == g_channels && g_sal[0x1bc / 4] == g_channels); Log("reset"); }
extern "C" void __fastcall Release(void* self) { Log(self == &g_output ? "release" : "release-reverb"); CHECK(self == &g_output || self == &g_reverb); }
extern "C" bool __fastcall Reverb(void* self, void*, int samples) { CHECK(self == &g_reverb && samples == 128); Log("reverb"); return g_reverbOk; }
extern "C" bool __fastcall Buffer(void* self, void*, int channels, int samples) { CHECK(self == &g_output && channels == g_channels && samples == 128); Log("buffer"); return g_outputOk; }
static bool Run(unsigned int config, long before, bool reverb) { memset(g_sal, 0x5A, sizeof g_sal); g_sal[0x58 / 4] = (long)g_mixer; g_sal[0x180 / 4] = (long)&g_output; g_sal[0x184 / 4] = reverb ? (long)&g_reverb : 0; g_sal[0x1bc / 4] = before; g_caps[0x6c / 4] = 128; g_caps[0x7c / 4] = 77; return Function(g_sal, 0, config); }
int main()
{
    TableWith(1, (void*)Reset); TableWith(3, (void*)Buffer); TableWith(4, (void*)Reverb); g_output = g_reverb = TableWith(5, (void*)Release); g_mixer[0] = (long)g_output;
    for (unsigned int config = 0; config <= 256; ++config) {
        int stored = config == 1 || config == 4 || config == 8 ? config : 0x40; g_channels = stored < 8 ? 2 : stored == 8 ? 4 : 6; g_outputOk = g_reverbOk = true; g_mixer[8] = 1;
        CHECK(Run(config, g_channels, true)); EXPECT(""); CHECK(g_sal[0x1b8 / 4] == stored && g_sal[0x1bc / 4] == g_channels && g_mixer[8] == 1 && g_caps[0x7c / 4] == 77);
        CHECK(Run(config, 0, true)); EXPECT("reset release release-reverb reverb buffer "); CHECK(g_sal[0x1b8 / 4] == stored && g_sal[0x1bc / 4] == g_channels); CHECK(Run(config, 0, false)); EXPECT("reset release buffer ");
        g_outputOk = false; CHECK(!Run(config, 0, true)); EXPECT("reset release release-reverb reverb buffer "); g_outputOk = true; g_reverbOk = false; CHECK(!Run(config, 0, true)); EXPECT("reset release release-reverb reverb ");
    }
    printf(g_fails ? "00c3f110_TEST FAIL\n" : "00c3f110_TEST PASS\n");
    return g_fails ? 1 : 0;
}
