// Behaviour test of 0x00C2D7B0, run on the object of the row: 0 for codec 0 and every unknown codec, -1 for the codecs 1 and 2; only the 16-bit codec word counts
struct CAudioFormat { unsigned long m_length, m_loopStart, m_loopEnd; unsigned short m_channels, m_codec; unsigned long m_sampleRate; long CheckPlayable(); long HasLoop(); };
#define ROW "00c2d7b0"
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
int main()
{
    CAudioFormat f; memset(&f, 0xff, sizeof(f)); f.m_codec = 0; CHECK(Dirty(&f)->CheckPlayable() == 0); f.m_codec = 1; CHECK(Dirty(&f)->CheckPlayable() == -1); f.m_codec = 2; CHECK(Dirty(&f)->CheckPlayable() == -1);
    f.m_codec = 3; CHECK(Dirty(&f)->CheckPlayable() == 0); f.m_codec = 0xffff; CHECK(Dirty(&f)->CheckPlayable() == 0); f.m_codec = 0x101; CHECK(Dirty(&f)->CheckPlayable() == 0); memset(&f, 0, sizeof(f)); f.m_codec = 2; CHECK(Dirty(&f)->CheckPlayable() == -1);
    { int last = 0; Fill(); try { throw 7; } catch (int) { last = 1; } CHECK(last); }   // the function has put the chain of exception frames back
    if (g_bad) { printf("00c2d7b0_TEST FAIL\n"); return 1; }
    printf("00c2d7b0_TEST PASS\n");
    return 0;
}
