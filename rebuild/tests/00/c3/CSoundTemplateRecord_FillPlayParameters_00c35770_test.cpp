// Behaviour test of 0x00C35770, run on the object of the row: every byte, bit and word of the header goes to its setter; the two distances and the flags only when they are set; the chance is 1 / n, 1 for 0 and for -1
#define ROW "00c35770"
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
struct CSoundPlayParameters { void SetGain(float); void SetPitch(float); void SetPitchVar(float); void SetMinDist(float); void SetMaxDist(float); void SetPriority(unsigned); void SetProbability(float); void SetLoopCount(int); void SetGainSendFaders(unsigned short); void SetPitchSendFaders(unsigned short); void SetGroup(unsigned); void SetStreamed(bool); void SetPositional(bool); void SetInterruptable(bool); };
static float g_f[6]; static unsigned g_u[8]; static CSoundPlayParameters g_p; 
#define S1(NAME, TYPE, STORE, LETTER) void CSoundPlayParameters::NAME(TYPE v) { CHECK(this == &g_p); STORE = v; Step(LETTER); }
S1(SetGain, float, g_f[0], "g") S1(SetPitch, float, g_f[1], "p") S1(SetPitchVar, float, g_f[2], "v") S1(SetMinDist, float, g_f[3], "n") S1(SetMaxDist, float, g_f[4], "x") S1(SetProbability, float, g_f[5], "c") S1(SetPriority, unsigned, g_u[0], "r") S1(SetLoopCount, int, g_u[1], "l") S1(SetGainSendFaders, unsigned short, g_u[2], "G") S1(SetPitchSendFaders, unsigned short, g_u[3], "P") S1(SetGroup, unsigned, g_u[4], "u") S1(SetStreamed, bool, g_u[5], "s") S1(SetPositional, bool, g_u[6], "o") S1(SetInterruptable, bool, g_u[7], "i")
struct CSampleHeader { long FillPlayParameters(CSoundPlayParameters&) const; unsigned char b[8]; unsigned short w[3]; unsigned char e, f, g, gain, pitch, var; float nearest, farthest; unsigned priority; unsigned long one_in; };
static bool Near(float a, float b) { return a > b - 0.0001f && a < b + 0.0001f; }
int main()
{
    CSampleHeader h; memset(&h, 0x55, sizeof h); h.w[0] = 0x8001; h.w[1] = 0x8002; h.w[2] = 0x8003; h.f = 0; h.g = 0; h.gain = 127; h.pitch = 150; h.var = 25; h.nearest = 2.5f; h.farthest = 40.0f; h.priority = 0x80000007; h.one_in = 4; g_u[1] = 9; g_u[7] = 9;
    CHECK(Dirty(&h)->FillPlayParameters(g_p) == 0); ORDER("gpvrclGPui"); CHECK(Near(g_f[0], 1.0f) && Near(g_f[1], 1.5f) && Near(g_f[2], 0.25f) && g_f[5] == 0.25f && g_u[0] == 0x80000007 && g_u[1] == 0 && g_u[2] == 0x8003 && g_u[3] == 0x8002 && g_u[4] == 0x8001 && g_u[7] == 0);
    h.f = 0xfd; h.g = 0xfa; h.one_in = 0; Dirty(&h)->FillPlayParameters(g_p); ORDER("gpvnrclGPusi"); CHECK(g_f[3] == 2.5f && g_f[5] == 1.0f && g_u[5] == 1 && g_u[7] == 0); h.f = 0xfe; h.g = 0xfd; h.one_in = 0xffffffff; Dirty(&h)->FillPlayParameters(g_p); ORDER("gpvxrclGPuoi"); CHECK(g_f[4] == 40.0f && g_f[5] == 1.0f && g_u[6] == 1 && g_u[7] == 1); h.one_in = 0x80000000; h.gain = 0; Dirty(&h)->FillPlayParameters(g_p); CHECK(g_f[5] == 1.0f / 2147483648.0f && g_f[0] == 0.0f); g_log[0] = 0;
    for (int b = 0; b < 8; ++b) { h.f = 0; h.g = (unsigned char)(1 << b); Dirty(&h)->FillPlayParameters(g_p); CHECK(!strchr(g_log, 'n') == (b != 1) && !strchr(g_log, 'x') == (b != 2) && g_u[7] == (b == 0)); g_log[0] = 0; h.g = 0; h.f = (unsigned char)(1 << b); Dirty(&h)->FillPlayParameters(g_p); CHECK(!strchr(g_log, 's') == (b != 0) && !strchr(g_log, 'o') == (b != 1)); g_log[0] = 0; }
    { int last = 0; Fill(); try { throw 7; } catch (int) { last = 1; } CHECK(last); }   // the function has put the chain of exception frames back
    if (g_bad) { printf("00c35770_TEST FAIL\n"); return 1; }
    printf("00c35770_TEST PASS\n");
    return 0;
}
