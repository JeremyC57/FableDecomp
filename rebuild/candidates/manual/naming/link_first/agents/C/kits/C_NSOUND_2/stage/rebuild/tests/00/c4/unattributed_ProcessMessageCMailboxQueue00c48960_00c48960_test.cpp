// Behaviour test of 0x00C48960, run on the object of the row: under the lock: 1 and nothing more when the queue is full, else the semaphore is released, the message pushed and 0 answered
#include "libpk/CASyncDecoder.h"
#include "libpk/PKCProtectionInstance.h"
#define ROW "00c48960"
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
struct FQueue : public PKCQueue<SDecoderMessage> { long full; unsigned long count; const void* pushed; virtual SDecoderMessage Pop() { Step("p"); return SDecoderMessage(42); } virtual long Push(const SDecoderMessage* item) { Step("u"); pushed = item; return 0; } virtual unsigned long GetCount() { Step("n"); return count; } virtual long IsFull() { Step("f"); return full; } };
static const void* g_sec; PKCProtectionInstance::PKCProtectionInstance(PKCCriticalSection* s) { Throw(); g_sec = s; Step("("); } PKCProtectionInstance::~PKCProtectionInstance() { Step(")"); }
static const void* g_sem; void PKCSemaphore::Wait() { Throw(); g_sem = this; Step("w"); } void PKCSemaphore::Release() { g_sem = this; Step("r"); }
template<> PKCAutoDeleteArray<unsigned short>::PKCAutoDeleteArray() { Data = 0; Count = 0; } template<> PKCAutoDeleteArray<unsigned short>::~PKCAutoDeleteArray() { } PKCWideString::~PKCWideString() { } PKCWideString::PKCWideString(const PKCWideString&) { }
int main()
{
    FQueue q; q.full = 0; q.pushed = 0; long raw[8] = { 0 }; raw[6] = (long)&q; PKCMailbox<SDecoderMessage>* box = (PKCMailbox<SDecoderMessage>*)raw; CHECK(box->Send((const SDecoderMessage*)0x1234) == 0); ORDER("(fru)"); CHECK(q.pushed == (void*)0x1234 && g_sec == raw && g_sem == raw + 7);
    q.full = 7; q.pushed = 0; CHECK(box->Send((const SDecoderMessage*)0x1234) == 1); ORDER("(f)"); CHECK(!q.pushed); THROWS(box->Send((const SDecoderMessage*)0x1234));
    if (g_bad) { printf("00c48960_TEST FAIL\n"); return 1; }
    printf("00c48960_TEST PASS\n");
    return 0;
}
