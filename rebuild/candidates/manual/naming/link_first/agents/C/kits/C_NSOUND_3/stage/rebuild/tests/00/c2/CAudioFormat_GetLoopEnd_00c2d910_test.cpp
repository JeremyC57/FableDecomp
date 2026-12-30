// Behaviour test of 0x00C2D910, run on the object of the row: the word at +8, or the length at +0 when it is 0
#define ROW "00c2d910"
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
struct CAudioFormat { unsigned long m_w[3]; unsigned short m_channels, m_codec; unsigned long m_rate; unsigned long GetLoopStart() const; unsigned long GetLoopEnd() const; };
int main()
{
    CAudioFormat f; memset(&f, 0xff, sizeof f); f.m_w[0] = 100; f.m_w[2] = 60; CHECK(Dirty(&f)->GetLoopEnd() == 60); f.m_w[2] = 0; CHECK(Dirty(&f)->GetLoopEnd() == 100); f.m_w[2] = 0x80000000; CHECK(Dirty(&f)->GetLoopEnd() == 0x80000000);
    { int last = 0; Fill(); try { throw 7; } catch (int) { last = 1; } CHECK(last); }   // the function has put the chain of exception frames back
    if (g_bad) { printf("00c2d910_TEST FAIL\n"); return 1; }
    printf("00c2d910_TEST PASS\n");
    return 0;
}
