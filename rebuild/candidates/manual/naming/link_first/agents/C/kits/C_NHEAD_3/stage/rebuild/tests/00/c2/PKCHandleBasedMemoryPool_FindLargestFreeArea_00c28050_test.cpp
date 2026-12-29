// Behaviour test for 0x00C28050: PKCHandleBasedMemoryPool::FindLargestFreeArea()
// The first area with exactly the largest size, in the list of that size only.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __cdecl Unused() { printf("unexpected call\n"); exit(1); }                                  // what only other functions of the file use
#pragma comment(linker, "/alternatename:??0exception@@QAE@ABV0@@Z=_Unused")
#pragma comment(linker, "/alternatename:??_Glength_error@std@@UAEPAXI@Z=_Unused")
#pragma comment(linker, "/alternatename:??_Glogic_error@std@@UAEPAXI@Z=_Unused")
#pragma comment(linker, "/alternatename:?CombineAdjacentAreas@PKCHandleBasedMemoryPool@@AAEPAVCHeader@1@PAV21@@Z=_Unused")
#pragma comment(linker, "/alternatename:?FindFreeArea@PKCHandleBasedMemoryPool@@AAEPAVCHeader@1@J@Z=_Unused")
#pragma comment(linker, "/alternatename:?MoveArea@PKCHandleBasedMemoryPool@@AAEXPAVCHeader@1@0@Z=_Unused")
#pragma comment(linker, "/alternatename:?RemoveFreeArea@PKCHandleBasedMemoryPool@@AAEXPAVCHeader@1@@Z=_Unused")
#pragma comment(linker, "/alternatename:?TestIfAreaIsGrowable@PKCHandleBasedMemoryPool@@AAEHPAVCHeader@1@J@Z=_Unused")
#pragma comment(linker, "/alternatename:__imp_??0?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@ABV01@@Z=_Unused")
#pragma comment(linker, "/alternatename:__imp_??0?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@PBD@Z=_Unused")
#pragma comment(linker, "/alternatename:__imp_??0exception@@QAE@ABV0@@Z=_Unused")
#pragma comment(linker, "/alternatename:__imp_??0exception@@QAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:__imp_??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:__imp_??1exception@@UAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:__imp__memmove=_Unused")
extern "C" void* __fastcall Function(void* self);
#pragma comment(linker, "/alternatename:@Function@4=?FindLargestFreeArea@PKCHandleBasedMemoryPool@@AAEPAVCHeader@1@XZ")
static char g_pool[0x450]; static long g_memory[0x400]; static void* g_slots[8]; enum { NEXT = 0x14, PREV = 0x10, BEFORE = 0x18, AFTER = 0x1c };        // offsets in an area: free-list link, the link to it, the areas beside it
static void Empty() { memset(g_pool, 0, sizeof g_pool); memset(g_memory, 0, sizeof g_memory); }
static void*& List(int bucket) { return At<void*>(g_pool, 0x3c + 4 * bucket); }
static char* Area(int at, long size, int status) { char* a = (char*)g_memory + at; At<long>(a, 8) = size; At<char>(a, 0xe) = (char)status; return a; }
static void Link(int bucket, char* area) { At<void*>(area, NEXT) = List(bucket); if (List(bucket)) At<void*>(List(bucket), PREV) = area + NEXT; At<void*>(area, PREV) = &List(bucket); List(bucket) = area; }
int main()
{
    static const long sizes[4] = { 0x100, 0x1FDFF, 0x1FE00, 0x50000 }; static const int buckets[4] = { 0, 254, 255, 255 };
    for (int k = 0; k < 4; ++k) {
        Empty(); At<long>(g_pool, 0x1c) = sizes[k]; CHECK(!Function(g_pool)); char* a = Area(0, sizes[k], 'N'); char* b = Area(0x40, sizes[k], 'N'); char* c = Area(0x80, sizes[k] + 1, 'N'); Link(buckets[k], c); CHECK(!Function(g_pool));
        Link(buckets[k], a); CHECK(Function(g_pool) == a); Link(buckets[k], b); CHECK(Function(g_pool) == b); At<void*>(c, NEXT) = a; At<void*>(a, NEXT) = 0; List(buckets[k]) = c; CHECK(Function(g_pool) == a); List(buckets[k]) = 0; List(1) = a; CHECK(!Function(g_pool));
    }
    printf(g_fails ? "00c28050_TEST FAIL\n" : "00c28050_TEST PASS\n");
    return g_fails ? 1 : 0;
}
