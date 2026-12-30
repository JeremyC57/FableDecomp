// Behaviour test of 0x00C351B0, run on the object of the row: byte rate, the three lengths, phase and position for a start in the intro, the loop, the tail and behind the end; the loops that remain are kept, but not in the tail; the tick and the rate at the pitch
#define ROW "00c351b0"
#include <stdio.h>
#include <string.h>
#include <stddef.h>
static int g_bad;
#define CHECK(c) do { if (!(c)) { ++g_bad; printf("%s line %d: %s\n", ROW, __LINE__, #c); } } while (0)
static char g_log[256]; static void Step(const char* s) { strcat(g_log, s); }
#define ORDER(s) do { CHECK(strcmp(g_log, s) == 0); if (strcmp(g_log, s)) printf("order %s\n", g_log); g_log[0] = 0; } while (0)
static long W(const void* p, unsigned offset) { return *(const long*)((const char*)p + offset); }
static float F(const void* p, unsigned offset) { return *(const float*)((const char*)p + offset); }
// the stack below every call of the row's function is filled with 0x5A: a start value that it does not store is noticed
static char g_dirt; static void FillStack() { char b[4096]; memset(b, 0x5a, sizeof b); g_dirt = b[77]; } static void (*Fill)() = FillStack; template <class P> static P Dirty(P p) { Fill(); return p; }
// a callee that throws before the function has set its first exception state: the exception has to come through and nothing may be destroyed
static int g_throw; static void Throw() { if (g_throw) { g_throw = 0; throw 1; } }
#define THROWS(call) do { int caught = 0; g_log[0] = 0; g_throw = 1; try { call; } catch (int) { caught = 1; } CHECK(caught && !g_throw); ORDER(""); } while (0)
extern "C" { __declspec(dllimport) char* __stdcall GetModuleHandleA(const char*); __declspec(dllimport) void* __stdcall GetProcAddress(void*, const char*); __declspec(dllimport) int __stdcall VirtualProtect(void*, unsigned long, unsigned long, unsigned long*); }
static void Hook(const char* name, void* to)
{
    char* base = GetModuleHandleA(0); void* from = GetProcAddress(GetModuleHandleA("KERNEL32.dll"), name); char* pe = base + *(long*)(base + 0x3c); int n = 0;
    for (char* d = base + *(long*)(pe + 24 + 104); *(long*)(d + 12); d += 20) for (void** s = (void**)(base + *(long*)(d + 16)); *s; ++s) if (*s == from) { unsigned long old; VirtualProtect(s, 4, 4, &old); *s = to; ++n; }
    CHECK(n > 0);
}
struct CAudioFormat { unsigned long m_w[3]; unsigned short m_channels, m_codec; unsigned long m_rate; float GetBytesPerSecond(); unsigned long GetLoopStart() const; unsigned long GetLoopEnd() const; };
struct CSample { long m_a, m_b; CAudioFormat m_format; }; struct SSamplePlaybackPosition { float fraction; long loops; }; struct CVirtualPlayer { void Start(CSample*, SSamplePlaybackPosition*, float); }; static long g_p[11]; static CSample g_s;
float CAudioFormat::GetBytesPerSecond() { CHECK(this == &g_s.m_format); return 1000.0f; } unsigned long CAudioFormat::GetLoopStart() const { CHECK(this == &g_s.m_format); return m_w[1]; } unsigned long CAudioFormat::GetLoopEnd() const { CHECK(this == &g_s.m_format); return m_w[2]; } static unsigned long __stdcall Tick() { return 0x90000001; }
static void Go(float fraction, long loops, long phase, long position, long remain) { memset(g_p, 0x55, sizeof g_p); SSamplePlaybackPosition at = { fraction, loops }; Dirty((CVirtualPlayer*)g_p)->Start(&g_s, &at, 1.5f); CHECK(g_p[0] == 0x55555555 && *(float*)&g_p[1] == 1000.0f && g_p[2] == remain && g_p[3] == position && g_p[4] == phase && g_p[5] == 200 && g_p[6] == 500 && g_p[7] == 300 && g_p[8] == (long)0x90000001 && *(float*)&g_p[9] == 1500.0f && g_p[10] == 0x55555555); if (g_bad) printf("%f\n", fraction); }
int main()
{
    Hook("GetTickCount", Tick); g_s.m_format.m_w[0] = 1000; g_s.m_format.m_w[1] = 200; g_s.m_format.m_w[2] = 700; Go(0.0f, 3, 0, 0, 3); Go(0.125f, 0, 0, 125, 0); Go(0.25f, 3, 1, 50, 3); Go(0.5f, 0, 1, 300, 0); Go(0.75f, 3, 2, 50, 0); Go(0.875f, 0, 2, 175, 0); Go(1.0f, 3, 3, 0x55555555, 3); Go(2.0f, 0, 3, 0x55555555, 0);
    g_s.m_format.m_w[0] = 0x80000000; g_s.m_format.m_w[2] = 0; SSamplePlaybackPosition at = { 0.5f, 1 }; g_s.m_format.m_w[1] = 0x60000000; g_s.m_format.m_w[2] = 0x70000000; Dirty((CVirtualPlayer*)g_p)->Start(&g_s, &at, 2.0f); CHECK(g_p[4] == 0 && g_p[3] == 0x40000000 && *(float*)&g_p[9] == 2000.0f);
    { int last = 0; Fill(); try { throw 7; } catch (int) { last = 1; } CHECK(last); }   // the function has put the chain of exception frames back
    if (g_bad) { printf("00c351b0_TEST FAIL\n"); return 1; }
    printf("00c351b0_TEST PASS\n");
    return 0;
}
