// Behaviour test of 0x00C48DF0, run on the object of the row: full when the number has reached the capacity; both are unsigned
#define FABLE_RETAIL_SDECODERMESSAGE_CTOR_DECL
#define FABLE_RETAIL_SDECODERMESSAGE_DTOR_DECL
#define FABLE_RETAIL_SDECODERMESSAGE_ASSIGN_DECL
#include "libpk/CASyncDecoder.h"
#define ROW "00c48df0"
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
static unsigned char g_raw[0x14]; static PKCStaticQueue<SDecoderMessage>* Q(long cap, void* slots, long used, long write) { long* w = (long*)g_raw; w[0] = 0; w[1] = cap; w[2] = (long)slots; w[3] = used; w[4] = write; return (PKCStaticQueue<SDecoderMessage>*)w; }
int main()
{
    CHECK(!Q(8, 0, 7, 3)->PKCStaticQueue<SDecoderMessage>::IsFull()); CHECK(Q(8, 0, 8, 3)->PKCStaticQueue<SDecoderMessage>::IsFull() == 1); CHECK(Q(8, 0, 9, 3)->PKCStaticQueue<SDecoderMessage>::IsFull() == 1); CHECK(Q(8, 0, -1, 3)->PKCStaticQueue<SDecoderMessage>::IsFull() == 1);
    if (g_bad) { printf("00c48df0_TEST FAIL\n"); return 1; }
    printf("PASS_00c48df0\n");
    return 0;
}
