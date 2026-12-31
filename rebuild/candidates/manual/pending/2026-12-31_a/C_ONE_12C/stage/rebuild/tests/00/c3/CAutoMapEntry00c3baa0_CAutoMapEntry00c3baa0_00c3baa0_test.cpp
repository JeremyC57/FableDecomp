// Behaviour test for 0x00C3BAA0 SDriverRecord::SDriverRecord: links the row's object. The number is kept, the name is the shared empty text, all other fields are zero, no byte after the record changes.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#pragma comment(linker, "/alternatename:?_afxPchNil@@3PADA=_g_nil")
#pragma comment(linker, "/alternatename:@MakeRow@12=??0SDriverRecord@@QAE@K@Z")
#define WANT(x) do { if (!(x)) { ++g_bad; printf("line %d: %s\n", __LINE__, #x); } } while (0)
static int g_bad;
static char g_none[1]; extern "C" char* g_nil = g_none;
extern "C" void* __fastcall MakeRow(void* self, int, unsigned long number);
int main()
{
    unsigned long raw[16]; memset(raw, 0xee, sizeof raw);
    WANT(MakeRow(raw, 0, 0x12345678) == raw); WANT(raw[0] == 0x12345678 && raw[1] == 0 && raw[2] == (unsigned long)g_none);
    for (int i = 3; i < 12; ++i) WANT(raw[i] == 0);
    for (int j = 12; j < 16; ++j) WANT(raw[j] == 0xeeeeeeee);
    printf(g_bad ? "00c3baa0_TEST FAIL\n" : "00c3baa0_TEST PASS\n");
    return g_bad ? 1 : 0;
}
