// Behaviour test of 0x00C48F30, run on the object of the row: type 0, three zero words and an empty name; the rest stays as it was
#define FABLE_RETAIL_SDECODERMESSAGE_CTOR_DECL
#define FABLE_RETAIL_SDECODERMESSAGE_DTOR_DECL
#define FABLE_RETAIL_SDECODERMESSAGE_ASSIGN_DECL
#include "libpk/CASyncDecoder.h"
#define ROW "00c48f30"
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
static long g_raw[16];
template<> PKCAutoDeleteArray<unsigned short>::PKCAutoDeleteArray() { CHECK((long*)this == g_raw + 5); Data = (unsigned short*)0x111; Count = 0x222; Step("c"); }
template<> PKCAutoDeleteArray<unsigned short>::~PKCAutoDeleteArray() { }
static const void* g_dead; PKCWideString::~PKCWideString() { g_dead = this; Step("x"); }
int main()
{
    memset(g_raw, 0x55, sizeof g_raw); new (g_raw) SDecoderMessage; ORDER("c"); CHECK(g_raw[0] == 0 && g_raw[1] == 0x55555555 && !g_raw[2] && !g_raw[3] && !g_raw[4] && g_raw[5] == 0x111 && g_raw[6] == 0x222); for (int i = 7; i < 16; ++i) CHECK(g_raw[i] == 0x55555555);
    if (g_bad) { printf("00c48f30_TEST FAIL\n"); return 1; }
    printf("00c48f30_TEST PASS\n");
    return 0;
}
