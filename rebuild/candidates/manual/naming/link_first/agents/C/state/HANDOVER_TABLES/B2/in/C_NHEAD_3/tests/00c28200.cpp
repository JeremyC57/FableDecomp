// Behaviour test for 0x00C28200: PKCHandleBasedMemoryPool::ClearFreeLists()
// The 256 lists and nothing else.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __fastcall Function(void* self);
#pragma comment(linker, "/alternatename:@Function@4=?ClearFreeLists@PKCHandleBasedMemoryPool@@AAEXXZ")
static char g_pool[0x450]; static long g_memory[0x400]; static void* g_slots[8]; enum { NEXT = 0x14, PREV = 0x10, BEFORE = 0x18, AFTER = 0x1c };        // offsets in an area: free-list link, the link to it, the areas beside it
static void Empty() { memset(g_pool, 0, sizeof g_pool); memset(g_memory, 0, sizeof g_memory); }
static void*& List(int bucket) { return At<void*>(g_pool, 0x3c + 4 * bucket); }
static char* Area(int at, long size, int status) { char* a = (char*)g_memory + at; At<long>(a, 8) = size; At<char>(a, 0xe) = (char)status; return a; }
static void Link(int bucket, char* area) { At<void*>(area, NEXT) = List(bucket); if (List(bucket)) At<void*>(List(bucket), PREV) = area + NEXT; At<void*>(area, PREV) = &List(bucket); List(bucket) = area; }
int main()
{
    memset(g_pool, 0x5A, sizeof g_pool); Function(g_pool); for (int i = 0; i < (int)sizeof g_pool; ++i) CHECK(g_pool[i] == (i >= 0x3c && i < 0x43c ? 0 : 0x5A));
    printf(g_fails ? "00c28200_TEST FAIL\n" : "00c28200_TEST PASS\n");
    return g_fails ? 1 : 0;
}
