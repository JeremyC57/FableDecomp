// Behaviour test of 0x00C48DB0, run on the object of the row: the class table is stored; the messages are destroyed from the last to the first and the block with its count word is freed
#define FABLE_RETAIL_SDECODERMESSAGE_CTOR_DECL
#define FABLE_RETAIL_SDECODERMESSAGE_DTOR_DECL
#define FABLE_RETAIL_SDECODERMESSAGE_ASSIGN_DECL
#include "libpk/CASyncDecoder.h"
#define ROW "00c48db0"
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
static long g_sum; SDecoderMessage::SDecoderMessage() { m_type = 7; Step("c"); } static const void* g_dead; SDecoderMessage::~SDecoderMessage() { g_dead = this; g_sum += (long)this; Step("x"); }
template<> PKCAutoDeleteArray<unsigned short>::PKCAutoDeleteArray() { } PKCWideString::~PKCWideString() { } template<> PKCAutoDeleteArray<unsigned short>::~PKCAutoDeleteArray() { }
template<> SDecoderMessage PKCStaticQueue<SDecoderMessage>::Pop() { Step("0"); return SDecoderMessage(); }
template<> long PKCStaticQueue<SDecoderMessage>::Push(const SDecoderMessage*) { Step("1"); return 0; } template<> unsigned long PKCStaticQueue<SDecoderMessage>::GetCount() { Step("2"); return 0; } template<> long PKCStaticQueue<SDecoderMessage>::IsFull() { Step("3"); return 0; }
static unsigned char g_raw[0x14]; static PKCStaticQueue<SDecoderMessage>* Q(long cap, void* slots, long used, long write) { long* w = (long*)g_raw; w[0] = 0; w[1] = cap; w[2] = (long)slots; w[3] = used; w[4] = write; return (PKCStaticQueue<SDecoderMessage>*)w; }
static void* g_f; void __cdecl operator delete[](void* p) { g_f = p; Step("d"); } void __cdecl operator delete(void* p) { g_f = p; Step("!"); }
int main()
{
    static long block[1 + 3 * 16]; block[0] = 3; PKCStaticQueue<SDecoderMessage>* q = Q(3, block + 1, 0, 0); q->~PKCStaticQueue<SDecoderMessage>(); ORDER("xxxd"); CHECK(g_dead == block + 1 && g_f == block && g_sum == 3 * (long)(block + 1) + 0x40 * 3); CHECK(*(long*)g_raw != 0); ((PKCQueue<SDecoderMessage>*)q)->GetCount(); ((PKCQueue<SDecoderMessage>*)q)->IsFull(); ORDER("23");
    Q(3, 0, 0, 0)->~PKCStaticQueue<SDecoderMessage>(); ORDER("");
    if (g_bad) { printf("00c48db0_TEST FAIL\n"); return 1; }
    printf("00c48db0_TEST PASS\n");
    return 0;
}
