// Behaviour test of 0x00C38CD0, run on the object of the row: the fade is cleared and set, the open and the seek request go out with their reply boxes, the three words become -1 and the state 1
#define FABLE_RETAIL_SDECODERMESSAGE_CTOR_DECL
#define FABLE_RETAIL_SDECODERMESSAGE_DTOR_DECL
#define FABLE_RETAIL_SDECODERMESSAGE_ASSIGN_DECL
#include "libpk/CASyncDecoder.h"
#define ROW "00c38cd0"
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
struct CInterpolatedFloat { void SetTarget(float target, float time); }; class CInstance { public: void Setup(PKCFileManager*, const unsigned short*, long, float, long, const PKCBufferedReaderParams&, float, float); };
static long g_raw[0x60]; static float g_t[4]; static int g_n; static long g_o[4], g_s[4]; void CInterpolatedFloat::SetTarget(float a, float b) { CHECK((char*)this == (char*)g_raw + 0x138); g_t[g_n++] = a; g_t[g_n++] = b; Step("v"); }
void CASyncDecoder::RequestOpen(PKCFileManager* a, const unsigned short* b, const PKCBufferedReaderParams& c, CDecoderOpenReplyMailbox* d) { CHECK((char*)this == (char*)g_raw + 0xfc); g_o[0] = (long)a; g_o[1] = (long)b; g_o[2] = (long)&c; g_o[3] = (long)d; Step("o"); }
void CASyncDecoder::RequestSeek(long a, float b, long c, CDecoderSeekReplyMailbox* d) { CHECK((char*)this == (char*)g_raw + 0xfc); g_s[0] = a; g_s[1] = *(long*)&b; g_s[2] = c; g_s[3] = (long)d; Step("s"); }
int main()
{
    float lo = 0.25f, hi = 3.5f; ((CInstance*)g_raw)->Setup((PKCFileManager*)1, (const unsigned short*)2, 3, 2.0f, 5, *(const PKCBufferedReaderParams*)6, lo, hi); ORDER("vvos"); CHECK(g_t[0] == 0 && g_t[1] == 0 && g_t[2] == lo && g_t[3] == hi);
    CHECK(g_o[0] == 1 && g_o[1] == 2 && g_o[2] == 6 && g_o[3] == (long)g_raw + 0xac); CHECK(g_s[0] == 3 && g_s[1] == 0x40000000 && g_s[2] == 5 && g_s[3] == (long)g_raw + 0x40);
    CHECK(g_raw[0x170 / 4] == -1 && g_raw[0x174 / 4] == -1 && g_raw[0x178 / 4] == -1 && g_raw[0xf8 / 4] == 1 && !g_raw[0x16c / 4] && !g_raw[0x17c / 4]);
    if (g_bad) { printf("00c38cd0_TEST FAIL\n"); return 1; }
    printf("00c38cd0_TEST PASS\n");
    return 0;
}
