// Behaviour test of 0x00C2D260, run on the object of the row: the instance with the index is set up with file manager, name, seek words, reader parameters, gain and time, each in its place
#define FABLE_RETAIL_PKCAUTODELETEARRAY_ELEMENTS
#define FABLE_RETAIL_PKCWIDESTRING_LIFETIME
#define FABLE_RETAIL_PKCWIDESTRING_BUFFER
#define FABLE_RETAIL_PKCWIDESTRING_TEXT_OPERATORS
#define FABLE_RETAIL_PKCAUTODELETEARRAY_CTOR_DECL
#include "libpk/PKCWideString.h"
#define ROW "00c2d260"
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
class PKCFileManager; struct PKCBufferedReaderParams; struct SThemeRequest; class CInstance { public: void Setup(PKCFileManager*, const unsigned short*, long, float, long, const PKCBufferedReaderParams&, float, float); };
struct CInstanceManager { void UseInstance(unsigned int index, const SThemeRequest* request); };
static const void* g_name; static unsigned short g_t[2]; static long g_a[9]; PKCWideString::operator const unsigned short*() const { g_name = this; return g_t; }
void CInstance::Setup(PKCFileManager* a, const unsigned short* b, long c, float d, long e, const PKCBufferedReaderParams& f, float g, float h) { long v[9] = { (long)this, (long)a, (long)b, c, *(long*)&d, e, (long)&f, *(long*)&g, *(long*)&h }; memcpy(g_a, v, sizeof v); }
int main()
{
    static long m[0x340 / 4]; m[0x31c / 4] = 77; union { long w[7]; float f[7]; } q; q.f[0] = 1.5f; q.w[1] = 11; q.w[2] = 12; q.w[3] = 13; q.f[4] = -2.5f; q.w[5] = 15; q.f[6] = 0.75f;
    for (int i = 0; i < 2; ++i) { ((CInstanceManager*)m)->UseInstance(i, (const SThemeRequest*)&q); long want[9] = { (long)m + 0x18 + i * 0x180, 77, (long)g_t, 13, q.w[4], 15, (long)m, q.w[6], q.w[0] }; CHECK(!memcmp(g_a, want, sizeof want)); CHECK(g_name == q.w + 1); }
    if (g_bad) { printf("00c2d260_TEST FAIL\n"); return 1; }
    printf("00c2d260_TEST PASS\n");
    return 0;
}
