// Behaviour test of 0x00C48770, run on the object of the row: four words, the name by its copy constructor, the reply
#define FABLE_RETAIL_PKCWIDESTRING_LIFETIME
#define FABLE_RETAIL_PKCWIDESTRING_BUFFER
#define FABLE_RETAIL_PKCWIDESTRING_TEXT_OPERATORS
#define FABLE_RETAIL_PKCAUTODELETEARRAY_CTOR_DECL
#include "libpk/PKCWideString.h"
#define ROW "00c48770"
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
static const void* g_from; static const void* g_to; PKCWideString::PKCWideString(const PKCWideString& other) { g_from = &other; g_to = this; Data = (unsigned short*)0x111; Count = 0x222; Step("n"); }
template<> PKCAutoDeleteArray<unsigned short>::PKCAutoDeleteArray() { } template<> PKCAutoDeleteArray<unsigned short>::~PKCAutoDeleteArray() { } PKCWideString& PKCWideString::operator=(const PKCWideString&) { Step("="); return *this; }
struct SOpenArgs { long word[7]; SOpenArgs(); SOpenArgs(const SOpenArgs& other); };   // declared here: with the shared header the test would write both constructors itself
int main()
{
    long raw[7], other[7] = { 1, 2, 3, 4, 5, 6, 7 }; memset(raw, 0x55, sizeof raw); void* p = new (raw) SOpenArgs(*(const SOpenArgs*)other); CHECK(p == raw); ORDER("n"); CHECK(g_from == other + 4 && g_to == raw + 4); long want[7] = { 1, 2, 3, 4, 0x111, 0x222, 7 }; CHECK(!memcmp(raw, want, sizeof raw));
    if (g_bad) { printf("00c48770_TEST FAIL\n"); return 1; }
    printf("00c48770_TEST PASS\n");
    return 0;
}
