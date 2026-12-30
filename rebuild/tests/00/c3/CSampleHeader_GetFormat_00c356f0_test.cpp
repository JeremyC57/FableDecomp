// Behaviour test of 0x00C356F0, run on the object of the row: length, no loop, codec, channels and rate from the header; a codec above 2 fails with -1 and leaves channels, codec and rate alone
#define ROW "00c356f0"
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
struct CAudioFormat { unsigned long length, start, end; unsigned short channels, codec; unsigned long rate, behind; }; class CSampleHeader { public: unsigned char b[0x24]; long GetFormat(CAudioFormat*, unsigned long) const; };
int main()
{
    CSampleHeader h; CAudioFormat f; memset(&h, 0xEE, sizeof h); *(unsigned short*)(h.b + 4) = 2; *(unsigned short*)(h.b + 6) = 48000;
    for (int k = 0; k < 6; ++k) { static const unsigned char codec[6] = { 0, 1, 2, 3, 0x80, 0xff }; h.b[0x0E] = codec[k]; memset(&f, 0x55, sizeof f); long r = Dirty(&h)->GetFormat(&f, 0x80001234); CHECK(f.length == 0x80001234 && !f.start && !f.end && f.behind == 0x55555555);
        if (k < 3) CHECK(r == 0 && f.codec == k && f.channels == 2 && f.rate == 48000); else CHECK(r == -1 && f.codec == 0x5555 && f.channels == 0x5555 && f.rate == 0x55555555); }
    { int last = 0; Fill(); try { throw 7; } catch (int) { last = 1; } CHECK(last); }   // the function has put the chain of exception frames back
    if (g_bad) { printf("00c356f0_TEST FAIL\n"); return 1; }
    printf("00c356f0_TEST PASS\n");
    return 0;
}
