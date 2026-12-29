// Behaviour test for 0x00C27FD0: PKCHandleBasedMemoryPool::FindFreeArea(size)
// The smallest area that is large enough, over several lists; an exact fit; nothing large enough; sizes beyond the last list.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void* __fastcall Function(void* self, void*, long size);
#pragma comment(linker, "/alternatename:@Function@12=?FindFreeArea@PKCHandleBasedMemoryPool@@AAEPAVCHeader@1@J@Z")
static char g_pool[0x450]; static long g_memory[0x400]; static void* g_slots[8]; enum { NEXT = 0x14, PREV = 0x10, BEFORE = 0x18, AFTER = 0x1c };        // offsets in an area: free-list link, the link to it, the areas beside it
static void Empty() { memset(g_pool, 0, sizeof g_pool); memset(g_memory, 0, sizeof g_memory); }
static void*& List(int bucket) { return At<void*>(g_pool, 0x3c + 4 * bucket); }
static char* Area(int at, long size, int status) { char* a = (char*)g_memory + at; At<long>(a, 8) = size; At<char>(a, 0xe) = (char)status; return a; }
static void Link(int bucket, char* area) { At<void*>(area, NEXT) = List(bucket); if (List(bucket)) At<void*>(List(bucket), PREV) = area + NEXT; At<void*>(area, PREV) = &List(bucket); List(bucket) = area; }
int main()
{
    Empty(); CHECK(!Function(g_pool, 0, 0x10)); char* a = Area(0, 0x100, 'N'); char* b = Area(0x40, 0x180, 'N'); char* c = Area(0x80, 0x140, 'N'); char* d = Area(0xC0, 0x500, 'N'); char* e = Area(0x100, 0x20000, 'N'); char* f = Area(0x140, 0x30000, 'N');
    Link(0, a); Link(0, b); Link(0, c); Link(2, d); Link(255, f); Link(255, e);
    CHECK(Function(g_pool, 0, 0x10) == a); CHECK(Function(g_pool, 0, 0x100) == a); CHECK(Function(g_pool, 0, 0x101) == c); CHECK(Function(g_pool, 0, 0x140) == c); CHECK(Function(g_pool, 0, 0x141) == b); CHECK(Function(g_pool, 0, 0x181) == d);
    CHECK(Function(g_pool, 0, 0x200) == d); CHECK(Function(g_pool, 0, 0x501) == e); CHECK(Function(g_pool, 0, 0x20001) == f); CHECK(!Function(g_pool, 0, 0x30001)); CHECK(Function(g_pool, 0, 0x30000) == f);
    char* g = Area(0x180, 0x1F900, 'N'); Link(0xFC, g); CHECK(Function(g_pool, 0, 0x1F900) == g); for (int i = 0; i < 4; ++i) At<long>(g_pool, 0x43c + 4 * i) = 1; CHECK(!Function(g_pool, 0, 0x30001)); CHECK(!Function(g_pool, 0, 0x1000000));      // nothing is read behind the last list
    printf(g_fails ? "00c27fd0_TEST FAIL\n" : "00c27fd0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
