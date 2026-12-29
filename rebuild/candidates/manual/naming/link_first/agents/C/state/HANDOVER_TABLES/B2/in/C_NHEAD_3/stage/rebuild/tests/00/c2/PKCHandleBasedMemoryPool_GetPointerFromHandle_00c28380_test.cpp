// Behaviour test for 0x00C28380: PKCHandleBasedMemoryPool::GetPointerFromHandle(handle)
// Four handles, two of them for one area: the address behind the 32 bytes of the header.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void* __fastcall Function(void* self, void*, long handle);
#pragma comment(linker, "/alternatename:@Function@12=?GetPointerFromHandle@PKCHandleBasedMemoryPool@@QAEPAXJ@Z")
static char g_pool[0x450]; static long g_areas[3][10]; static long* g_table[4];
static void Fresh() { memset(g_pool, 0x5A, sizeof g_pool); for (int i = 0; i < 3; ++i) for (int k = 0; k < 10; ++k) g_areas[i][k] = 100 * i + k; g_table[0] = g_areas[1]; g_table[1] = g_areas[0]; g_table[2] = g_areas[2]; g_table[3] = g_areas[1]; At<void*>(g_pool, 0x440) = g_table; }
static void Same(int area, long resource) { for (int i = 0; i < 3; ++i) for (int k = 0; k < 10; ++k) CHECK(g_areas[i][k] == (i == area && k == 0 ? resource : 100 * i + k)); }
int main()
{
    Fresh(); CHECK(Function(g_pool, 0, 0) == g_areas[1] + 8 && Function(g_pool, 0, 1) == g_areas[0] + 8 && Function(g_pool, 0, 2) == g_areas[2] + 8 && Function(g_pool, 0, 3) == g_areas[1] + 8); Same(-1, 0);
    printf(g_fails ? "00c28380_TEST FAIL\n" : "00c28380_TEST PASS\n");
    return g_fails ? 1 : 0;
}
