// Behaviour test of 0x00C16C10, run on the object of the row: the lookup table is opened first, the sample data only when it is there; the answer is 1 only when both are there; every name is given back. Reached through the caller in the same object
#define ROW "00c16c10"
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
static int g_fuse, g_text; static void Fuse() { if (g_fuse && !--g_fuse) throw 2; }   // the callee at which the fuse has burnt down throws
static int Cnt(char c) { int n = 0; for (const char* p = g_log; *p; ++p) n += *p == c; return n; }
#define SWEEP(call, gone, most) do { int k = 1; for (; k <= most; ++k) { int caught = 0; g_log[0] = 0; g_fuse = k; try { call; } catch (int) { caught = 1; } if (g_fuse) { g_fuse = 0; break; } if (!caught || !(gone)) printf("throw at callee %d, log %s\n", k, g_log); CHECK(caught && (gone)); } CHECK(k > 2); g_log[0] = 0; } while (0)
// the first, second .. destructor of a lock or a text on the way throws when it is through: nothing is destroyed twice, everything else goes
static int g_late; static void Late() { if (g_late && !--g_late) throw 3; }
#define LATE(call, gone) do { int k = 1; for (;; ++k) { int caught = 0; g_log[0] = 0; g_late = k; try { call; } catch (int) { caught = 1; } if (g_late) { g_late = 0; break; } if (!caught || !(gone)) printf("throw in destructor %d, log %s\n", k, g_log); CHECK(caught && (gone)); } CHECK(k > 1); g_log[0] = 0; } while (0)
// a callee that throws before the function has set its first exception state: the exception has to come through and nothing may be destroyed
static int g_throw; static void Throw() { if (g_throw) { g_throw = 0; throw 1; } }
#define THROWS(call) do { int caught = 0; g_log[0] = 0; g_throw = 1; try { call; } catch (int) { caught = 1; } CHECK(caught && !g_throw); ORDER(""); } while (0)
static int g_early;
#define EARLY(call, order) do { int caught = 0; g_log[0] = 0; g_early = 1; try { call; } catch (int) { caught = 1; } g_early = 0; CHECK(caught); ORDER(order); } while (0)   // the first call throws: nothing lives yet
class CString { public: CString(const char*); ~CString(); long m_text; }; class CSegmentFile { public: long OpenSegment(const CString&); long m_left; };
static int g_live; CString::CString(const char* s) { Fuse(); if (g_early) { Fuse(); Step("e"); throw 1; } m_text = (long)s; ++g_live; Step(!strcmp(s, "LHAudioBankLookupTable") ? "t" : !strcmp(s, "LHAudioBankCompData") ? "c" : !strcmp(s, "x") ? "x" : "!"); } CString::~CString() { CHECK(m_text && *(const char*)m_text == (*(const char*)m_text == 'x' ? 'x' : 'L')); m_text = 0; --g_live; Step("~"); Late(); }
static long g_answer[3]; static int g_at; static CSegmentFile g_file; long CSegmentFile::OpenSegment(const CString& s) { Fuse(); CHECK(this == &g_file && s.m_text && g_live > 0); Step("o"); return g_answer[g_at++]; }
long ReadBankStandIn(CSegmentFile* file); static long Run(long a, long b, long c) { g_answer[0] = a; g_answer[1] = b; g_answer[2] = c; g_at = 0; return (Fill(), ReadBankStandIn(&g_file)); }
int main()
{
    CHECK(Run(0, 0, 77) == 77 && !g_live); ORDER("toco~~xo~"); CHECK(Run(5, 9, 78) == 78 && !g_live); ORDER("toco~~xo~");
    CHECK(Run(-1, 0, 77) == 0 && !g_live); ORDER("to~"); CHECK(Run(0, -1, 77) == 0 && !g_live); ORDER("toco~~"); CHECK(Run(-7, -7, 77) == 0 && !g_live); ORDER("to~"); EARLY(Run(0, 0, 77), "e"); CHECK(!g_live);
    SWEEP(Run(0, 0, 77), !g_live, 40); LATE(Run(0, 0, 77), !g_live); SWEEP(Run(0, -1, 77), !g_live, 40); LATE(Run(0, -1, 77), !g_live); SWEEP(Run(-1, 0, 77), !g_live, 40); LATE(Run(-1, 0, 77), !g_live);
    { int last = 0; Fill(); try { throw 7; } catch (int) { last = 1; } CHECK(last); }   // the function has put the chain of exception frames back
    if (g_bad) { printf("00c16c10_TEST FAIL\n"); return 1; }
    printf("00c16c10_TEST PASS\n");
    return 0;
}
