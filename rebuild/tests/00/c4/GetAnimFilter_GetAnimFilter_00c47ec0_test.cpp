// Behaviour test of 0x00C47EC0, run on the object of the row: the place in the message
#define FABLE_RETAIL_SDECODERMESSAGE_CTOR_DECL
#define FABLE_RETAIL_SDECODERMESSAGE_DTOR_DECL
#define FABLE_RETAIL_SDECODERMESSAGE_ASSIGN_DECL
#include "libpk/CASyncDecoder.h"
#define ROW "00c47ec0"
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
int main()
{
    char raw[0x40]; SDecoderMessage* m = (SDecoderMessage*)raw; CHECK((char*)&m->CloseReply() == raw + 0x20); CHECK(sizeof(SDecoderMessage) == 0x40);
    if (g_bad) { printf("00c47ec0_TEST FAIL\n"); return 1; }
    printf("OK_00c47ec0\n");
    return 0;
}
