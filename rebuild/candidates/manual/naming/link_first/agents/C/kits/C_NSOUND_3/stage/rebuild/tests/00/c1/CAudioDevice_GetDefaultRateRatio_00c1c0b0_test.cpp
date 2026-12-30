// Behaviour test of 0x00C1C0B0, run on the object of the row: the word at +0x60 divided by the word at +0x6C, both without a sign, asked under the lock
#define ROW "00c1c0b0"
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
class PKCCriticalSection { public: PKCCriticalSection(); ~PKCCriticalSection(); long m_words[6]; }; PKCCriticalSection::PKCCriticalSection() { } PKCCriticalSection::~PKCCriticalSection() { }
class PKCProtectionInstance { public: PKCProtectionInstance(PKCCriticalSection* lock); ~PKCProtectionInstance(); long m_words[2]; };
PKCCriticalSection g_soundLock; static int g_depth;
PKCProtectionInstance::PKCProtectionInstance(PKCCriticalSection* lock) { CHECK(lock == &g_soundLock); ++g_depth; m_words[0] = 0x4c4f434b; Step("L"); } PKCProtectionInstance::~PKCProtectionInstance() { CHECK(m_words[0] == 0x4c4f434b); --g_depth; Step("U"); }
#define UNW(call, order) do { int caught = 0; g_log[0] = 0; g_throw = 1; try { call; } catch (int) { caught = 1; } CHECK(caught && !g_throw); ORDER(order); } while (0)   // an exception on the way: what lives is destroyed
class CAudioDevice { public: unsigned long GetDefaultRate(); float GetDefaultRateRatio(); }; static unsigned long g_w[0xa0 / 4]; extern "C" void __stdcall CODA_GetCaps(void* caps) { CHECK(g_depth == 1); Step("c"); memcpy(caps, g_w, sizeof g_w); }
int main()
{
    for (int i = 0; i < 0xa0 / 4; ++i) g_w[i] = 1000 + i; g_w[24] = 44100; g_w[27] = 176400; CHECK(Dirty((CAudioDevice*)0x1234)->GetDefaultRateRatio() == 0.25f); ORDER("LcU"); g_w[24] = 0x80000000; g_w[27] = 0x40000000; CHECK(Dirty((CAudioDevice*)0x1234)->GetDefaultRateRatio() == 2.0f); g_w[24] = 0x40000000; g_w[27] = 0x80000000; CHECK(Dirty((CAudioDevice*)0x1234)->GetDefaultRateRatio() == 0.5f);
    { int last = 0; Fill(); try { throw 7; } catch (int) { last = 1; } CHECK(last); }   // the function has put the chain of exception frames back
    if (g_bad) { printf("00c1c0b0_TEST FAIL\n"); return 1; }
    printf("00c1c0b0_TEST PASS\n");
    return 0;
}
