// Behaviour test of 0x00C48D90, run on the object of the row: three zero words and an empty name; file manager and reply stay as they were
#define FABLE_RETAIL_PKCAUTODELETEARRAY_ELEMENTS
#define FABLE_RETAIL_PKCWIDESTRING_LIFETIME
#define FABLE_RETAIL_PKCWIDESTRING_BUFFER
#define FABLE_RETAIL_PKCWIDESTRING_TEXT_OPERATORS
#define FABLE_RETAIL_PKCAUTODELETEARRAY_CTOR_DECL
#include "libpk/PKCWideString.h"
#define ROW "00c48d90"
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
static const void* g_made; template<> PKCAutoDeleteArray<unsigned short>::PKCAutoDeleteArray() { g_made = this; Data = (unsigned short*)0x111; Count = 0x222; Step("c"); }
struct SOpenArgs { long word[7]; SOpenArgs(); SOpenArgs(const SOpenArgs& other); };   // declared here: with the shared header the test would write both constructors itself
int main()
{
    long raw[7]; memset(raw, 0x55, sizeof raw); new (raw) SOpenArgs; ORDER("c"); CHECK(g_made == raw + 4); CHECK(raw[0] == 0x55555555 && !raw[1] && !raw[2] && !raw[3] && raw[4] == 0x111 && raw[5] == 0x222 && raw[6] == 0x55555555);
    if (g_bad) { printf("00c48d90_TEST FAIL\n"); return 1; }
    printf("00c48d90_TEST PASS\n");
    return 0;
}
