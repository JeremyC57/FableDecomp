// Behaviour test for 0x00C27EF0: PKCHandleBasedMemoryPool::InsertFreeArea(area)
// Buckets 0, 1, 254, 255 and beyond; the padding goes into the size; empty and filled lists; the largest size is raised, never lowered.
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
extern "C" void __fastcall Function(void* self, void*, void* area);
#pragma comment(linker, "/alternatename:@Function@12=?InsertFreeArea@PKCHandleBasedMemoryPool@@AAEXPAVCHeader@1@@Z")
static char g_pool[0x450]; static long g_memory[0x400]; static void* g_slots[8]; enum { NEXT = 0x14, PREV = 0x10, BEFORE = 0x18, AFTER = 0x1c };        // offsets in an area: free-list link, the link to it, the areas beside it
static void Empty() { memset(g_pool, 0, sizeof g_pool); memset(g_memory, 0, sizeof g_memory); }
static void*& List(int bucket) { return At<void*>(g_pool, 0x3c + 4 * bucket); }
static char* Area(int at, long size, int status) { char* a = (char*)g_memory + at; At<long>(a, 8) = size; At<char>(a, 0xe) = (char)status; return a; }
static void Link(int bucket, char* area) { At<void*>(area, NEXT) = List(bucket); if (List(bucket)) At<void*>(List(bucket), PREV) = area + NEXT; At<void*>(area, PREV) = &List(bucket); List(bucket) = area; }
int main()
{
    static const long sizes[6] = { 0x10, 0x1F0, 0x200, 0x1FDF0, 0x1FE00, 0x100000 }; static const int buckets[6] = { 0, 0, 1, 254, 255, 255 };
    for (int k = 0; k < 6; ++k) for (int padding = 0; padding < 2; ++padding) for (int filled = 0; filled < 2; ++filled) for (int larger = 0; larger < 2; ++larger) {
        Empty(); char* old = Area(0x100, sizes[k], 'N'); if (filled) Link(buckets[k], old); long before = larger ? sizes[k] + 1 : sizes[k] - 1; At<long>(g_pool, 0x1c) = before;
        char* area = Area(0, sizes[k] - (padding ? 8 : 0), 'N'); At<short>(area, 0xc) = padding ? 8 : 0; Function(g_pool, 0, area);
        CHECK(At<long>(area, 8) == sizes[k] && At<short>(area, 0xc) == 0 && List(buckets[k]) == area && At<void*>(area, PREV) == &List(buckets[k]) && At<void*>(area, NEXT) == (filled ? old : 0));
        if (filled) CHECK(At<void*>(old, PREV) == area + NEXT && At<void*>(old, NEXT) == 0); CHECK(At<long>(g_pool, 0x1c) == (larger ? before : sizes[k]) && At<char>(area, 0xe) == 'N');
        for (int i = 0; i < 256; ++i) if (i != buckets[k]) CHECK(!List(i));
    }
    printf(g_fails ? "00c27ef0_TEST FAIL\n" : "00c27ef0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
