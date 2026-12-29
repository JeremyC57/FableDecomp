// Behaviour test for 0x00C28610: PKCHandleBasedMemoryPool::InternalFreeHandle(handle)
// The slot becomes the head of the chain of free handles.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __fastcall Function(void* self, void*, long handle);
#pragma comment(linker, "/alternatename:@Function@12=?InternalFreeHandle@PKCHandleBasedMemoryPool@@AAEXJ@Z")
static char g_pool[0x450]; static long g_memory[0x400]; static void* g_slots[8]; enum { NEXT = 0x14, PREV = 0x10, BEFORE = 0x18, AFTER = 0x1c };        // offsets in an area: free-list link, the link to it, the areas beside it
static void Empty() { memset(g_pool, 0, sizeof g_pool); memset(g_memory, 0, sizeof g_memory); }
static void*& List(int bucket) { return At<void*>(g_pool, 0x3c + 4 * bucket); }
static char* Area(int at, long size, int status) { char* a = (char*)g_memory + at; At<long>(a, 8) = size; At<char>(a, 0xe) = (char)status; return a; }
static void Link(int bucket, char* area) { At<void*>(area, NEXT) = List(bucket); if (List(bucket)) At<void*>(List(bucket), PREV) = area + NEXT; At<void*>(area, PREV) = &List(bucket); List(bucket) = area; }
int main()
{
    Empty(); At<void*>(g_pool, 0x440) = g_slots; At<long>(g_pool, 0x44c) = -1; for (int i = 0; i < 8; ++i) g_slots[i] = (void*)0x1234;
    Function(g_pool, 0, 5); CHECK(g_slots[5] == (void*)-1 && At<long>(g_pool, 0x44c) == 5); Function(g_pool, 0, 2); CHECK(g_slots[2] == (void*)5 && At<long>(g_pool, 0x44c) == 2 && g_slots[5] == (void*)-1 && g_slots[0] == (void*)0x1234 && g_slots[7] == (void*)0x1234);
    printf(g_fails ? "00c28610_TEST FAIL\n" : "00c28610_TEST PASS\n");
    return g_fails ? 1 : 0;
}
