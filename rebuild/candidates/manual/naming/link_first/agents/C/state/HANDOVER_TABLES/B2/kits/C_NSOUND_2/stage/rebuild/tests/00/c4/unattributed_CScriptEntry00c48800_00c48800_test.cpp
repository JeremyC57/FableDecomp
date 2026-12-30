// Behaviour test of 0x00C48800, run on the object of the row: lock, queue pointer and a semaphore that starts at 0 with the capacity as its limit
#define FABLE_RETAIL_SDECODERMESSAGE_CTOR_DECL
#define FABLE_RETAIL_SDECODERMESSAGE_DTOR_DECL
#define FABLE_RETAIL_SDECODERMESSAGE_ASSIGN_DECL
#include "libpk/CASyncDecoder.h"
#include "libpk/PKCProtectionInstance.h"
#define ROW "00c48800"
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
static const void* g_a[8]; PKCCriticalSection::PKCCriticalSection() { Throw(); g_a[0] = this; Step("l"); } PKCCriticalSection::~PKCCriticalSection() { g_a[1] = this; Step("L"); }
static long g_c[2]; PKCSemaphore::PKCSemaphore(long a, long b) { g_a[2] = this; g_c[0] = a; g_c[1] = b; Step("s"); } PKCSemaphore::~PKCSemaphore() { g_a[3] = this; Step("S"); }
int main()
{
    long raw[8]; memset(raw, 0x55, sizeof raw); void* p = new (raw) PKCMailbox<SDecoderMessage>((PKCQueue<SDecoderMessage>*)0x1234, 8); CHECK(p == raw); ORDER("ls"); CHECK(g_a[0] == raw && g_a[2] == raw + 7 && raw[6] == 0x1234 && g_c[0] == 0 && g_c[1] == 8 && raw[0] == 0x55555555); THROWS(new (raw) PKCMailbox<SDecoderMessage>((PKCQueue<SDecoderMessage>*)0x1234, 8));
    if (g_bad) { printf("00c48800_TEST FAIL\n"); return 1; }
    printf("00c48800_TEST PASS\n");
    return 0;
}
