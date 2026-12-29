// Behaviour test of 0x00C16950, run on the object of the row: the text of the other string is assigned and the string itself comes back
#define FABLE_RETAIL_PKCAUTODELETEARRAY_ELEMENTS
#define FABLE_RETAIL_PKCWIDESTRING_LIFETIME
#define FABLE_RETAIL_PKCWIDESTRING_BUFFER
#define FABLE_RETAIL_PKCWIDESTRING_TEXT_OPERATORS
#define FABLE_RETAIL_PKCAUTODELETEARRAY_CTOR_DECL
#include "libpk/PKCWideString.h"
#define ROW "00c16950"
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
static const void* g_from; static const void* g_to; static const unsigned short* g_got; static unsigned short g_t[2];
const unsigned short* PKCWideString::GetText() const { g_from = this; Step("t"); return g_t; }
void PKCWideString::Assign(const unsigned short* text) { g_to = this; g_got = text; Step("a"); }
int main()
{
    long raw[2] = { 7, 7 }, other[2] = { 1, 1 }; PKCWideString& r = (*(PKCWideString*)raw = *(const PKCWideString*)other); CHECK((void*)&r == raw && g_from == other && g_to == raw && g_got == g_t); ORDER("ta");
    if (g_bad) { printf("00c16950_TEST FAIL\n"); return 1; }
    printf("IPTR_ASSIGN_OK\n");
    return 0;
}
