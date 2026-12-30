// Behaviour test of 0x00C35D50, run on the object of the row: with a buffer at +0x5C the queue is released, else a current buffer at +0x78 is taken off, else nothing
#define ROW "00c35d50"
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
struct CMarkedBufferOwner_00c43810; class CSalBuffer; class CCodaSource { public: bool SetBuffer(CSalBuffer*); void ReleaseQueue(); }; void __stdcall Uninitialise(CMarkedBufferOwner_00c43810*); static long g_o[0x80 / 4]; void CCodaSource::ReleaseQueue() { CHECK((void*)this == g_o); Step("q"); } bool CCodaSource::SetBuffer(CSalBuffer* b) { CHECK((void*)this == g_o && !b); Step("b"); return true; }
int main()
{
    CMarkedBufferOwner_00c43810* o = (CMarkedBufferOwner_00c43810*)g_o; memset(g_o, 0x55, sizeof g_o); g_o[23] = g_o[30] = 0; (Fill(), Uninitialise(o)); ORDER(""); g_o[30] = 1; (Fill(), Uninitialise(o)); ORDER("b"); g_o[23] = 1; (Fill(), Uninitialise(o)); ORDER("q"); g_o[30] = 0; (Fill(), Uninitialise(o)); ORDER("q");
    { int last = 0; Fill(); try { throw 7; } catch (int) { last = 1; } CHECK(last); }   // the function has put the chain of exception frames back
    if (g_bad) { printf("00c35d50_TEST FAIL\n"); return 1; }
    printf("00c35d50_TEST PASS\n");
    return 0;
}
