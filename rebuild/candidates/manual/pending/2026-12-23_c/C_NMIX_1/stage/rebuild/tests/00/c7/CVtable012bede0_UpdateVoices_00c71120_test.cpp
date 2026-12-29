// Behaviour test for 0x00C71120: CSalRenderHrtfSSE2::UpdateFilters(new) -- sets both filters up, under the lock
// The set in use and the other one; rear louder, front louder and equal.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __fastcall Function(void* self, void* edx, bool other);
#pragma comment(linker, "/alternatename:@Function@12=?UpdateFilters@CSalRenderHrtfSSE2@@AAEX_N@Z")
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
static char g_self[0xC6C], g_fir[2]; static char* g_set; static bool g_reverse, g_other;
extern "C" void __fastcall Init(void* self, void*, char* filter, float gain, const char* fir) { int right = filter == g_set + 0x2A4; CHECK(self == g_self && filter == g_set + right * 0x2A4 && gain == 1.5f + right && fir == g_fir + right && At<bool>(g_set, 0x2A1) == g_reverse && At<bool>(g_set + 0x2A4, 0x2A1) == g_reverse && At<bool>(g_self, 0x24) == g_other); Log(right ? "right" : "left"); }
#pragma comment(linker, "/alternatename:?Params3DInit@CSalRenderHrtfSSE2@@AAEXPAUFilterHrtfSSE2@@MPBUFirFilter@@@Z=@Init@20")
int main()
{
    Import("EnterCriticalSection", (void*)Enter); Import("LeaveCriticalSection", (void*)Leave); g_locked = g_self + 8;
    for (int k = 0; k < 6; ++k) {
        g_other = (k & 1) != 0; static const float rear[3] = { 0.75f, 0.25f, 0.5f }; memset(g_self, 0x5A, sizeof g_self); At<char*>(g_self, 0xC4C) = g_self + 0x704; At<char*>(g_self, 0xC50) = g_self + 0x1BC; g_set = g_self + (g_other ? 0x1BC : 0x704); g_reverse = k / 2 == 0;
        At<float>(g_self, 0xC54) = 1.5f; At<float>(g_self, 0xC54 + 4) = 2.5f; At<float>(g_self, 0xC5C) = 0.5f; At<float>(g_self, 0xC60) = rear[k / 2]; At<char*>(g_self, 0xC64) = g_fir; At<char*>(g_self, 0xC68) = g_fir + 1;
        Function(g_self, 0, g_other); EXPECT("lock left right unlock "); CHECK(At<bool>(g_self, 0x24) == g_other && At<char>(g_self, (g_other ? 0x704 : 0x1BC) + 0x2A1) == 0x5A);
    }
    printf(g_fails ? "00c71120_TEST FAIL\n" : "00c71120_TEST PASS\n");
    return g_fails ? 1 : 0;
}
