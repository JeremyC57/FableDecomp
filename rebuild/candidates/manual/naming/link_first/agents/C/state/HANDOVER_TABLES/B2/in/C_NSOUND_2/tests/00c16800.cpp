// Behaviour test of 0x00C16800, run on the object of the row: no text for an empty array, else the address of element 0 through the checked index
#define FABLE_RETAIL_PKCAUTODELETEARRAY_ELEMENTS
#define FABLE_RETAIL_PKCWIDESTRING_LIFETIME
#define FABLE_RETAIL_PKCWIDESTRING_BUFFER
#define FABLE_RETAIL_PKCWIDESTRING_TEXT_OPERATORS
#define FABLE_RETAIL_PKCAUTODELETEARRAY_CTOR_DECL
#include "libpk/PKCWideString.h"
#define ROW "00c16800"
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
static unsigned short g_text[16]; static unsigned long g_index = 99; static const void* g_array;
template<> unsigned short& PKCAutoDeleteArray<unsigned short>::operator[](unsigned long index) { g_array = this; g_index = index; Step("i"); return Data[index]; }
int main()
{
    long raw[2] = { 0, 0 }; PKCWideString* s = (PKCWideString*)raw; CHECK(((const PKCWideString*)s)->GetText() == 0); ORDER("");
    raw[0] = (long)g_text; CHECK(((const PKCWideString*)s)->GetText() == 0); ORDER(""); raw[1] = 3; CHECK(((const PKCWideString*)s)->GetText() == g_text); ORDER("i"); CHECK(g_index == 0 && g_array == raw); CHECK(raw[0] == (long)g_text && raw[1] == 3);
    if (g_bad) { printf("00c16800_TEST FAIL\n"); return 1; }
    printf("00c16800_TEST PASS\n");
    return 0;
}
