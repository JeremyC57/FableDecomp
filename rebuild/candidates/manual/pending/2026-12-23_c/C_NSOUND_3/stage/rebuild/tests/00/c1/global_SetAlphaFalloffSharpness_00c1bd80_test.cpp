// Behaviour test of 0x00C1BD80, run on the object of the row: the exponent becomes 2 to the power of minus the curve
#define ROW "00c1bd80"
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
float g_falloffExponent = 9.0f; void __stdcall SetRolloffCurve(float curve);
int main()
{
    (Fill(), SetRolloffCurve(0.0f)); CHECK(g_falloffExponent == 1.0f); (Fill(), SetRolloffCurve(1.0f)); CHECK(g_falloffExponent == 0.5f); (Fill(), SetRolloffCurve(-3.0f)); CHECK(g_falloffExponent == 8.0f); (Fill(), SetRolloffCurve(0.5f)); CHECK(g_falloffExponent > 0.70710f && g_falloffExponent < 0.70711f);
    { int last = 0; Fill(); try { throw 7; } catch (int) { last = 1; } CHECK(last); }   // the function has put the chain of exception frames back
    if (g_bad) { printf("00c1bd80_TEST FAIL\n"); return 1; }
    printf("00c1bd80_TEST PASS\n");
    return 0;
}
