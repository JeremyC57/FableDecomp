// Behaviour test for 0x00C62780: CPKDecompressedStream::GetPosition()
// Without a decoder -1; with one the word at +8.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" long __fastcall Function(void* self);
#pragma comment(linker, "/alternatename:@Function@4=?GetPosition@CPKDecompressedStream@@QAEJXZ")
static long g_stream[5] = { 0x10, 0, 0x12, 0x13, 0x14 };
int main()
{
    CHECK(Function(g_stream) == -1); g_stream[1] = 0x11; CHECK(Function(g_stream) == At<long>(g_stream, 8)); CHECK(Function(g_stream) != 0x11);
    printf(g_fails ? "00c62780_TEST FAIL\n" : "00c62780_TEST PASS\n");
    return g_fails ? 1 : 0;
}
