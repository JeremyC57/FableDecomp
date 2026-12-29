// Behaviour test for 0x00C628C0: CPKDecompressedStream::GetUserData()
// Without a decoder 0; with one the word at +0xc.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" long __fastcall Function(void* self);
#pragma comment(linker, "/alternatename:@Function@4=?GetUserData@CPKDecompressedStream@@QAEJXZ")
static long g_stream[5] = { 0x10, 0, 0x12, 0x13, 0x14 };
int main()
{
    CHECK(Function(g_stream) == 0); g_stream[1] = 0x11; CHECK(Function(g_stream) == At<long>(g_stream, 0xc)); CHECK(Function(g_stream) != 0x11);
    printf(g_fails ? "00c628c0_TEST FAIL\n" : "00c628c0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
