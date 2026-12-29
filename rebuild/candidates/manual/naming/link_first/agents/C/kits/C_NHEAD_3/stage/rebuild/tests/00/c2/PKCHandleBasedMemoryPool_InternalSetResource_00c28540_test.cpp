// Behaviour test for 0x00C28540: PKCHandleBasedMemoryPool::InternalSetResource(handle, resource)
// The first word of the area behind the handle, and no other.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __fastcall Function(void* self, void*, long handle, void* resource);
#pragma comment(linker, "/alternatename:@Function@16=?InternalSetResource@PKCHandleBasedMemoryPool@@IAEXJPAX@Z")
static char g_pool[0x450]; static long g_areas[3][10]; static long* g_table[4];
static void Fresh() { memset(g_pool, 0x5A, sizeof g_pool); for (int i = 0; i < 3; ++i) for (int k = 0; k < 10; ++k) g_areas[i][k] = 100 * i + k; g_table[0] = g_areas[1]; g_table[1] = g_areas[0]; g_table[2] = g_areas[2]; g_table[3] = g_areas[1]; At<void*>(g_pool, 0x440) = g_table; }
static void Same(int area, long resource) { for (int i = 0; i < 3; ++i) for (int k = 0; k < 10; ++k) CHECK(g_areas[i][k] == (i == area && k == 0 ? resource : 100 * i + k)); }
int main()
{
    Fresh(); Function(g_pool, 0, 0, (void*)0x7777); Same(1, 0x7777); Fresh(); Function(g_pool, 0, 1, (void*)0x7777); Same(0, 0x7777); Fresh(); Function(g_pool, 0, 2, 0); Same(2, 0);
    printf(g_fails ? "00c28540_TEST FAIL\n" : "00c28540_TEST PASS\n");
    return g_fails ? 1 : 0;
}
