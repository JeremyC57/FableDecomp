// Behaviour test of 0x01211D52, the unwind function of PKCWideString::PKCWideString(const PKCWideString&) 0x00C16900, run through its parent on the object of the row: when a call of the constructor throws, the array ends once
#define FABLE_RETAIL_PKCAUTODELETEARRAY_ELEMENTS
#define FABLE_RETAIL_PKCWIDESTRING_LIFETIME
#define FABLE_RETAIL_PKCWIDESTRING_BUFFER
#define FABLE_RETAIL_PKCWIDESTRING_TEXT_OPERATORS
#include "libpk/PKCWideString.h"
#include "libpk/PKCWideString_00c16820.h"
#define ROW "01211d52"
#include <stdio.h>
#include <string.h>
static int g_bad;
#define CHECK(c) do { if (!(c)) { ++g_bad; printf("%s line %d: %s\n", ROW, __LINE__, #c); } } while (0)
static char g_log[256]; static void Step(const char* s) { strcat(g_log, s); }
#define ORDER(s) do { CHECK(strcmp(g_log, s) == 0); if (strcmp(g_log, s)) printf("order %s\n", g_log); g_log[0] = 0; } while (0)
static int g_throw; static void Throw(int who) { if (g_throw == who) { g_throw = 0; throw who; } }
static void FillStack() { unsigned char block[0x400]; memset(block, 0x5A, sizeof block); CHECK(block[0x3FF] == 0x5A); }
static void (*g_fill)() = FillStack;
#include <new>
static const void* g_from; static const void* g_to; static const unsigned short* g_got; static unsigned short g_t[2]; static const void* g_ended;
struct RG; int __fastcall fn_00c16800(RG* string) { g_from = string; Step("t"); Throw(1); return (int)g_t; }
void PKCWideString_00c16820::Assign(const unsigned short* text) { g_to = this; g_got = text; Step("a"); Throw(2); }
template<> PKCAutoDeleteArray<unsigned short>::~PKCAutoDeleteArray() { g_ended = this; Step("x"); }
int main()
{
    for (int who = 0; who < 3; ++who) {   // nobody throws, the text reader throws, Assign throws
        long raw[2] = { 7, 7 }, other[2] = { 1, 1 }; int caught = 0; g_from = g_to = g_ended = 0; g_got = 0; g_throw = who; g_fill();
        try { new (raw) PKCWideString(*(const PKCWideString*)other); } catch (int value) { caught = value; }
        CHECK(caught == who && !g_throw && g_from == other && g_to == (who == 1 ? 0 : raw) && g_got == (who == 1 ? 0 : g_t));
        ORDER(who == 0 ? "ta" : who == 1 ? "tx" : "tax"); CHECK(g_ended == (who ? raw : 0)); CHECK(raw[0] == 0 && raw[1] == 0 && other[0] == 1 && other[1] == 1);
    }
    if (g_bad) { printf("01211d52_TEST FAIL\n"); return 1; }
    printf("01211d52_TEST PASS\n");
    return 0;
}
