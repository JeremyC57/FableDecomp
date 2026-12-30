// Behaviour test of 0x00C49100, run on the object of the row: every word of the message is copied, the name by its assignment, the message itself comes back
#define FABLE_RETAIL_SDECODERMESSAGE_CTOR_DECL
#define FABLE_RETAIL_SDECODERMESSAGE_DTOR_DECL
#define FABLE_RETAIL_SDECODERMESSAGE_ASSIGN_DECL
#include "libpk/CASyncDecoder.h"
#define ROW "00c49100"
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
static const void* g_from; static const void* g_to; PKCWideString& PKCWideString::operator=(const PKCWideString& other) { g_from = &other; g_to = this; Step("n"); return *this; }
int main()
{
    long raw[16], other[16]; for (int i = 0; i < 16; ++i) { raw[i] = 0; other[i] = 100 + i; } SDecoderMessage& r = (*(SDecoderMessage*)raw = *(const SDecoderMessage*)other); CHECK((void*)&r == raw); ORDER("n"); CHECK(g_from == other + 5 && g_to == raw + 5);
    for (int k = 0; k < 16; ++k) CHECK(raw[k] == (k == 5 || k == 6 ? 0 : 100 + k));
    if (g_bad) { printf("00c49100_TEST FAIL\n"); return 1; }
    printf("00c49100_TEST PASS\n");
    return 0;
}
