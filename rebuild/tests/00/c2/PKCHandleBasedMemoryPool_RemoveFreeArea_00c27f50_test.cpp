// Behaviour test for 0x00C27F50: PKCHandleBasedMemoryPool::RemoveFreeArea(area)
// The first, the middle and the last area of a list; its links are cleared and it is no longer marked as free.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __fastcall Function(void* self, void*, void* area);
#pragma comment(linker, "/alternatename:@Function@12=?RemoveFreeArea@PKCHandleBasedMemoryPool@@AAEXPAVCHeader@1@@Z")
static char g_pool[0x450]; static long g_memory[0x400]; static void* g_slots[8]; enum { NEXT = 0x14, PREV = 0x10, BEFORE = 0x18, AFTER = 0x1c };        // offsets in an area: free-list link, the link to it, the areas beside it
static void Empty() { memset(g_pool, 0, sizeof g_pool); memset(g_memory, 0, sizeof g_memory); }
static void*& List(int bucket) { return At<void*>(g_pool, 0x3c + 4 * bucket); }
static char* Area(int at, long size, int status) { char* a = (char*)g_memory + at; At<long>(a, 8) = size; At<char>(a, 0xe) = (char)status; return a; }
static void Link(int bucket, char* area) { At<void*>(area, NEXT) = List(bucket); if (List(bucket)) At<void*>(List(bucket), PREV) = area + NEXT; At<void*>(area, PREV) = &List(bucket); List(bucket) = area; }
int main()
{
    for (int k = 0; k < 3; ++k) {
        Empty(); char* a[3]; for (int i = 0; i < 3; ++i) { a[i] = Area(0x40 * i, 0x20, 'N'); Link(3, a[i]); }                     // the list: a[2], a[1], a[0]
        Function(g_pool, 0, a[k]); char* first = k == 2 ? a[1] : a[2]; char* second = k == 0 ? a[1] : a[0]; CHECK(List(3) == first && At<void*>(first, PREV) == &List(3) && At<void*>(first, NEXT) == second && At<void*>(second, PREV) == first + NEXT && !At<void*>(second, NEXT));
        CHECK(!At<void*>(a[k], NEXT) && !At<void*>(a[k], PREV) && At<char>(a[k], 0xe) != 'N' && At<long>(a[k], 8) == 0x20);
    }
    printf(g_fails ? "00c27f50_TEST FAIL\n" : "00c27f50_TEST PASS\n");
    return g_fails ? 1 : 0;
}
