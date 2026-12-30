// Behaviour test of 0x00C48F80, run on the object of the row: capacity, that many messages built in one block behind its count word, number and write index 0; no memory leaves no array
#define FABLE_RETAIL_SDECODERMESSAGE_CTOR_DECL
#define FABLE_RETAIL_SDECODERMESSAGE_DTOR_DECL
#define FABLE_RETAIL_SDECODERMESSAGE_ASSIGN_DECL
#include "libpk/CASyncDecoder.h"
#define ROW "00c48f80"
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
static long g_sum; SDecoderMessage::SDecoderMessage() { m_type = 7; Step("c"); } static const void* g_dead; SDecoderMessage::~SDecoderMessage() { g_dead = this; g_sum += (long)this; Step("x"); }
template<> PKCAutoDeleteArray<unsigned short>::PKCAutoDeleteArray() { } PKCWideString::~PKCWideString() { } template<> PKCAutoDeleteArray<unsigned short>::~PKCAutoDeleteArray() { }
template<> SDecoderMessage PKCStaticQueue<SDecoderMessage>::Pop() { Step("0"); return SDecoderMessage(); }
template<> long PKCStaticQueue<SDecoderMessage>::Push(const SDecoderMessage*) { Step("1"); return 0; } template<> unsigned long PKCStaticQueue<SDecoderMessage>::GetCount() { Step("2"); return 0; } template<> long PKCStaticQueue<SDecoderMessage>::IsFull() { Step("3"); return 0; }
static long g_block[1 + 3 * 16]; static unsigned g_size; static int g_fail; void* __cdecl operator new[](unsigned int size) { Throw(); g_size = size; return g_fail ? 0 : g_block; } void __cdecl operator delete[](void*) { }
int main()
{
    long raw[5]; memset(raw, 0x55, sizeof raw); PKCStaticQueue<SDecoderMessage>* q = new (raw) PKCStaticQueue<SDecoderMessage>(3); ORDER("ccc"); CHECK((void*)q == raw && g_size == 3 * 0x40 + 4 && g_block[0] == 3 && g_block[1] == 7 && g_block[17] == 7 && g_block[33] == 7); CHECK(raw[1] == 3 && raw[2] == (long)(g_block + 1) && !raw[3] && !raw[4]);
    PKCQueue<SDecoderMessage>* i = q; i->Push(0); i->GetCount(); i->IsFull(); ORDER("123"); g_fail = 1; new (raw) PKCStaticQueue<SDecoderMessage>(5); ORDER(""); CHECK(raw[1] == 5 && !raw[2]); THROWS(new (raw) PKCStaticQueue<SDecoderMessage>(3));
    if (g_bad) { printf("00c48f80_TEST FAIL\n"); return 1; }
    printf("00c48f80_TEST PASS\n");
    return 0;
}
