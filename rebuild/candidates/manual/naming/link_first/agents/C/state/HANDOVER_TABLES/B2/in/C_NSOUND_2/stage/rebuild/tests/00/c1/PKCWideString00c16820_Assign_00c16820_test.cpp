// Behaviour test of 0x00C16820, run on the object of the row: the array gets the length plus the end mark, is resized only when the count differs, and ends with 0
#define FABLE_RETAIL_PKCAUTODELETEARRAY_ELEMENTS
#define FABLE_RETAIL_PKCWIDESTRING_LIFETIME
#define FABLE_RETAIL_PKCWIDESTRING_BUFFER
#define FABLE_RETAIL_PKCWIDESTRING_TEXT_OPERATORS
#define FABLE_RETAIL_PKCAUTODELETEARRAY_CTOR_DECL
#include "libpk/PKCWideString.h"
#define ROW "00c16820"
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
template<> unsigned short& PKCAutoDeleteArray<unsigned short>::operator[](unsigned long index) { g_array = this; g_index = index; CHECK(index < Count); return Data[index]; }
static int g_resizes; template<> void PKCAutoDeleteArray<unsigned short>::Resize(unsigned long count) { ++g_resizes; Data = g_text; Count = count; memset(g_text, 0x77, sizeof g_text); }
static unsigned int __cdecl Length(const unsigned short* s) { unsigned int n = 0; while (s[n]) ++n; return n; }
extern "C" { unsigned int (__cdecl* _imp__wcslen)(const unsigned short*) = Length; }
int main()
{
    static const unsigned short abc[] = { 'a', 'b', 'c', 0 }, xyz[] = { 'x', 'y', 'z', 0 }, none[] = { 0 }; long raw[2] = { 0, 0 }; PKCWideString* s = (PKCWideString*)raw;
    s->Assign(abc); CHECK(g_resizes == 1 && raw[1] == 4 && !memcmp(g_text, abc, 8) && g_text[4] == 0x7777); s->Assign(xyz); CHECK(g_resizes == 1 && !memcmp(g_text, xyz, 8));
    s->Assign(none); CHECK(g_resizes == 2 && raw[1] == 1 && g_text[0] == 0 && g_text[1] == 0x7777); g_text[0] = 5; s->Assign(0); CHECK(g_resizes == 2 && g_text[0] == 0); CHECK(raw[0] == (long)g_text);
    if (g_bad) { printf("00c16820_TEST FAIL\n"); return 1; }
    printf("00c16820_TEST PASS\n");
    return 0;
}
