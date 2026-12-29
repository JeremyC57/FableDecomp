// Behaviour test for 0x00C70E50: CSalRenderHrtfSSE2::Process(source, outputs) -- mixes one block and keeps the last 64 samples
// With and without a pending update; the samples taken in, the lock, the order of the calls, the swap of the parameter sets.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __fastcall Function(void* self, void* edx, const short* source, int** outputs);
#pragma comment(linker, "/alternatename:@Function@16=?Process@CSalRenderHrtfSSE2@@UAEXPBFAAY03PAH@Z")
extern "C" __declspec(dllimport) char* __stdcall GetModuleHandleA(const char*); extern "C" __declspec(dllimport) int __stdcall VirtualProtect(void*, unsigned long, unsigned long, unsigned long*);
static void Import(const char* name, void* function)                       // the test puts its own function into the import slot of the program
{
    char* base = GetModuleHandleA(0); long* entry = (long*)(base + *(long*)(base + *(long*)(base + 0x3C) + 0x80)); int found = 0;
    for (; entry[3]; entry += 5) for (long *names = (long*)(base + entry[0]), *slots = (long*)(base + entry[4]); *names; ++names, ++slots)
        if (*names > 0 && !strcmp(base + *names + 2, name)) { unsigned long old; CHECK(VirtualProtect(slots, 4, 4, &old)); *slots = (long)function; ++found; }
    CHECK(found == 1);
}
static char* g_locked;
static void __stdcall Enter(void* section) { CHECK(section == g_locked); Log("lock"); }
static void __stdcall Leave(void* section) { CHECK(section == g_locked); Log("unlock"); }
static char g_self[0xC6C]; static short g_buffer[300]; static short* g_audio; static short g_source[128]; static int g_out[4]; static int* g_outputs[4]; static char* g_set[2];
static void Voice(const char* what, const short* audio, char* filter, int* front, int* rear) { int right = filter == g_set[0] + 0x2A4 || filter == g_set[1] + 0x2A4; CHECK(audio == g_audio && filter == At<char*>(g_self, 0xC4C) + (right ? 0x2A4 : 0) && front == g_out + right && rear == g_out + 2 + right); CHECK(!memcmp(g_audio, g_source, 256)); Log(what); Log(right ? "right" : "left"); }
extern "C" void __cdecl FadeOut(const short* audio, char* filter, int* front, int* rear) { CHECK(At<char*>(g_self, 0xC4C) == g_set[0]); Voice("out", audio, filter, front, rear); }
extern "C" void __cdecl FadeIn(const short* audio, char* filter, int* front, int* rear) { CHECK(At<char*>(g_self, 0xC4C) == g_set[1]); Voice("in", audio, filter, front, rear); }
extern "C" void __cdecl Steady(const short* audio, unsigned int loops, char* filter, int* front, int* rear) { CHECK(loops == 16); Voice("mix", audio, filter, front, rear); }
extern "C" void __cdecl Keep(void* to, const void* from) { CHECK(to == g_audio - 64 && from == g_audio + 64); Log("keep"); }
#pragma comment(linker, "/alternatename:?HrtfFadeOut@CSalRenderHrtfSSE2@@CAXPBFPBUFilterHrtfSSE2@@PAH2@Z=_FadeOut")
#pragma comment(linker, "/alternatename:?HrtfFadeIn@CSalRenderHrtfSSE2@@CAXPBFPBUFilterHrtfSSE2@@PAH2@Z=_FadeIn")
#pragma comment(linker, "/alternatename:?Hrtf@CSalRenderHrtfSSE2@@CAXPBFIPBUFilterHrtfSSE2@@PAH2@Z=_Steady")
#pragma comment(linker, "/alternatename:?sse2Memcpy128@@YAXPAXPBX@Z=_Keep")
int main()
{
    Import("EnterCriticalSection", (void*)Enter); Import("LeaveCriticalSection", (void*)Leave); int i; g_locked = g_self + 8; g_audio = g_buffer + 100; g_set[0] = g_self + 0x1BC; g_set[1] = g_self + 0x704; for (i = 0; i < 128; ++i) g_source[i] = (short)(i * 77 - 3000); for (i = 0; i < 4; ++i) g_outputs[i] = g_out + i;
    for (int update = 0; update < 2; ++update) {
        memset(g_buffer, 0x5A, sizeof g_buffer); At<short*>(g_self, 0x1B8) = g_audio; At<char*>(g_self, 0xC4C) = g_set[0]; At<char*>(g_self, 0xC50) = g_set[1]; At<bool>(g_self, 0x24) = update != 0; Function(g_self, 0, g_source, g_outputs);
        EXPECT(update ? "lock out left out right in left in right unlock keep " : "lock mix left mix right unlock keep "); CHECK(!At<bool>(g_self, 0x24) && At<char*>(g_self, 0xC4C) == g_set[update] && At<char*>(g_self, 0xC50) == g_set[1 - update] && g_audio[-1] == 0x5A5A && g_audio[128] == 0x5A5A);
    }
    printf(g_fails ? "00c70e50_TEST FAIL\n" : "00c70e50_TEST PASS\n");
    return g_fails ? 1 : 0;
}
