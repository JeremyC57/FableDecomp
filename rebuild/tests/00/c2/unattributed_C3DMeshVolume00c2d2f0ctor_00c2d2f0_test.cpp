// Behaviour test of 0x00C2D2F0, run on the object of the row: reader parameters, counts and file manager in their places, two instances built and given the gain, no request waiting
#define ROW "00c2d2f0"
#include <stdio.h>
#include <string.h>
#include <stddef.h>
static int g_bad;
#define CHECK(c) do { if (!(c)) { ++g_bad; printf("%s line %d: %s\n", ROW, __LINE__, #c); } } while (0)
static char g_log[256]; static void Step(const char* s) { strcat(g_log, s); }
#define ORDER(s) do { CHECK(strcmp(g_log, s) == 0); if (strcmp(g_log, s)) printf("order %s\n", g_log); g_log[0] = 0; } while (0)
static long W(const void* p, unsigned offset) { return *(const long*)((const char*)p + offset); }
static float F(const void* p, unsigned offset) { return *(const float*)((const char*)p + offset); }
// a callee that throws before the function has set its first exception state: the exception has to come through and nothing may be destroyed
static int g_throw; static void Throw() { if (g_throw) { g_throw = 0; throw 1; } }
#define THROWS(call) do { int caught = 0; g_log[0] = 0; g_throw = 1; try { call; } catch (int) { caught = 1; } CHECK(caught && !g_throw); ORDER(""); } while (0)
#include <new>
struct PKCBufferedReaderParams { long a, b, c; }; class PKCFileManager; class CInstance { public: CInstance(); ~CInstance(); void SetScale(float scale); long body[0x60]; }; struct SThemeRequest { SThemeRequest(); long word[7]; };
struct CInstanceManager { CInstanceManager(PKCFileManager* files, const PKCBufferedReaderParams& segment, unsigned long frames, unsigned long samples, unsigned long prime, float gain); long word[0x340 / 4]; };
static long g_m[0x344 / 4]; static int At(const void* p) { long d = (const char*)p - (const char*)g_m - 0x18; CHECK(d == 0 || d == 0x180); return d != 0; }
CInstance::CInstance() { Throw(); Step(At(this) ? "B" : "A"); } CInstance::~CInstance() { Step("x"); } void CInstance::SetScale(float s) { CHECK(s == 0.25f); Step(At(this) ? "2" : "1"); } SThemeRequest::SThemeRequest() { CHECK((char*)this == (char*)g_m + 0x320); Step("r"); }
class PKCWideString { public: ~PKCWideString(); }; PKCWideString::~PKCWideString() { Step("n"); }
int main()
{
    memset(g_m, 0x55, sizeof g_m); PKCBufferedReaderParams p = { 21, 22, 23 }; void* q = new (g_m) CInstanceManager((PKCFileManager*)0x1234, p, 4, 512, 2, 0.25f); CHECK(q == g_m); ORDER("ABr12");
    CHECK(g_m[0] == 21 && g_m[1] == 22 && g_m[2] == 23 && g_m[3] == 4 && g_m[4] == 512 && g_m[5] == 2 && g_m[0x318 / 4] == 0 && g_m[0x31c / 4] == 0x1234 && W(g_m, 0x33c) == 0x55555500 && g_m[0x340 / 4] == 0x55555555);
    THROWS(new (g_m) CInstanceManager((PKCFileManager*)0x1234, p, 4, 512, 2, 0.25f));
    if (g_bad) { printf("00c2d2f0_TEST FAIL\n"); return 1; }
    printf("00c2d2f0_TEST PASS\n");
    return 0;
}
