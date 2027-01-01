// Behaviour test for 0x00F25CA0 CArenaWaveDef::GetSizeofClass: links the row's object. 0x3C bytes, for any object.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#pragma comment(linker, "/alternatename:@Row@4=?GetSizeofClass@CArenaWaveDef@@UAEKXZ")
#define WANT(x) do { if (!(x)) { if (++g_bad < 20) printf("line %d: %s\n", __LINE__, #x); } } while (0)
static int g_bad;
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" unsigned long __fastcall Row(void* self);
int main()
{
    char object[0x3C]; WANT(Row(object) == 0x3C); WANT(Row(0) == 0x3C);
    printf(g_bad ? "00f25ca0_TEST FAIL\n" : "PASS_00f25ca0\n");
    return g_bad ? 1 : 0;
}
