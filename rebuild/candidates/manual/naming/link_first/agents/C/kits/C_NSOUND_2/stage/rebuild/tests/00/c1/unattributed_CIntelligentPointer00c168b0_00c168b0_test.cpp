// Behaviour test of 0x00C168B0, run on the object of the row: both words are zero before the text is assigned, the argument is the text, the object comes back
#define FABLE_RETAIL_PKCWIDESTRING_TEXT_CTOR
#define FABLE_RETAIL_PKCAUTODELETEARRAY_ELEMENTS
#define FABLE_RETAIL_PKCWIDESTRING_LIFETIME
#define FABLE_RETAIL_PKCWIDESTRING_BUFFER
#define FABLE_RETAIL_PKCWIDESTRING_TEXT_OPERATORS
#include "libpk/PKCWideString.h"
#define ROW "00c168b0"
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
static const void* g_to; static const void* g_from; static long g_seen[2]; void PKCWideString::Assign(const unsigned short* text) { g_to = this; g_from = text; memcpy(g_seen, this, 8); Step("a"); }
template<> PKCAutoDeleteArray<unsigned short>::~PKCAutoDeleteArray() { Step("x"); }
int main()
{
    long raw[3] = { 7, 7, 7 }; static const unsigned short text[] = { 'a', 0 }; PKCWideString* s = new (raw) PKCWideString(text);
    CHECK((void*)s == raw && g_to == raw && g_from == text); CHECK(g_seen[0] == 0 && g_seen[1] == 0); ORDER("a"); CHECK(raw[0] == 0 && raw[1] == 0 && raw[2] == 7);
    if (g_bad) { printf("00c168b0_TEST FAIL\n"); return 1; }
    printf("00c168b0_TEST PASS\n");
    return 0;
}
