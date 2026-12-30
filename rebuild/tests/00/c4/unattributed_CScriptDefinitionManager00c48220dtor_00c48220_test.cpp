// Behaviour test of 0x00C48220, run on the object of the row: the class table is stored, then semaphore, lock and queue are destroyed
#define FABLE_RETAIL_SDECODERMESSAGE_CTOR_DECL
#define FABLE_RETAIL_SDECODERMESSAGE_DTOR_DECL
#define FABLE_RETAIL_SDECODERMESSAGE_ASSIGN_DECL
#include "libpk/CASyncDecoder.h"
#include "libpk/PKCProtectionInstance.h"
#define ROW "00c48220"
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
static const void* g_a[8]; PKCCriticalSection::PKCCriticalSection() { Throw(); g_a[0] = this; Step("l"); } PKCCriticalSection::~PKCCriticalSection() { g_a[1] = this; Step("L"); }
static long g_c[2]; PKCSemaphore::PKCSemaphore(long a, long b) { g_a[2] = this; g_c[0] = a; g_c[1] = b; Step("s"); } PKCSemaphore::~PKCSemaphore() { g_a[3] = this; Step("S"); }
static long g_cap; template<> PKCStaticQueue<SDecoderMessage>::PKCStaticQueue(long c) { Throw(); g_a[4] = this; g_cap = c; Step("q"); } template<> PKCStaticQueue<SDecoderMessage>::~PKCStaticQueue() { g_a[5] = this; Step("Q"); }
template<> SDecoderMessage PKCStaticQueue<SDecoderMessage>::Pop() { return SDecoderMessage(); } template<> long PKCStaticQueue<SDecoderMessage>::Push(const SDecoderMessage*) { return 0; } template<> unsigned long PKCStaticQueue<SDecoderMessage>::GetCount() { return 0; } template<> long PKCStaticQueue<SDecoderMessage>::IsFull() { return 0; }
SDecoderMessage::SDecoderMessage() { } SDecoderMessage::~SDecoderMessage() { } template<> PKCAutoDeleteArray<unsigned short>::PKCAutoDeleteArray() { } PKCWideString::~PKCWideString() { } template<> PKCAutoDeleteArray<unsigned short>::~PKCAutoDeleteArray() { }
static int g_runs; void CASyncDecoderWorker::Run() { ++g_runs; }
int main()
{
    long raw[14]; memset(raw, 0, sizeof raw); ((CASyncDecoderWorker*)raw)->~CASyncDecoderWorker(); ORDER("SLQ"); CHECK(g_a[3] == raw + 13 && g_a[1] == raw + 6 && g_a[5] == raw + 1); CHECK(raw[0] != 0); void (__fastcall* run)(void*) = *(void (__fastcall**)(void*))raw[0]; run(raw); CHECK(g_runs == 1);
    if (g_bad) { printf("00c48220_TEST FAIL\n"); return 1; }
    printf("00c48220_TEST PASS\n");
    return 0;
}
