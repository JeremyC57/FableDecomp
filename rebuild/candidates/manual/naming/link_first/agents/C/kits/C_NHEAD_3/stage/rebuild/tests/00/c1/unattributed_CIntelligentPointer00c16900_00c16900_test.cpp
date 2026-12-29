// Behaviour test of 0x00C16900, run on the object of the row: the array is built, then the text of the other string is assigned
#define FABLE_RETAIL_PKCAUTODELETEARRAY_ELEMENTS
#define FABLE_RETAIL_PKCWIDESTRING_LIFETIME
#define FABLE_RETAIL_PKCWIDESTRING_BUFFER
#define FABLE_RETAIL_PKCWIDESTRING_TEXT_OPERATORS
#include "libpk/PKCWideString.h"
#include "libpk/PKCWideString_00c16820.h"
#define ROW "00c16900"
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
static const void* g_from; static const void* g_to; static const unsigned short* g_got; static unsigned short g_t[2];
struct RG; int __fastcall fn_00c16800(RG* string) { g_from = string; Step("t"); return (int)g_t; }
void PKCWideString_00c16820::Assign(const unsigned short* text) { g_to = this; g_got = text; Step("a"); }
template<> PKCAutoDeleteArray<unsigned short>::~PKCAutoDeleteArray() { Step("x"); }
int main()
{
    long raw[2] = { 7, 7 }, other[2] = { 1, 1 }; PKCWideString* s = new (raw) PKCWideString(*(const PKCWideString*)other); CHECK((void*)s == raw && g_from == other && g_to == raw && g_got == g_t); ORDER("ta"); CHECK(raw[0] == 0 && raw[1] == 0); CHECK(other[0] == 1 && other[1] == 1);
    if (g_bad) { printf("00c16900_TEST FAIL\n"); return 1; }
    printf("00c16900_TEST PASS\n");
    return 0;
}
