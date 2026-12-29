// Behaviour test for 0x00C28690: PKCHandleBasedMemoryPool::Free(handle)
// The area is free before it goes into a list; the counts (the size is read after the padding went into it); the merge; the handle.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __fastcall Function(void* self, void*, long handle);
#pragma comment(linker, "/alternatename:@Function@12=?Free@PKCHandleBasedMemoryPool@@QAEXJ@Z")
static char g_pool[0x450]; static long g_memory[0x400]; static void* g_slots[8]; enum { NEXT = 0x14, PREV = 0x10, BEFORE = 0x18, AFTER = 0x1c };        // offsets in an area: free-list link, the link to it, the areas beside it
static void Empty() { memset(g_pool, 0, sizeof g_pool); memset(g_memory, 0, sizeof g_memory); }
static void*& List(int bucket) { return At<void*>(g_pool, 0x3c + 4 * bucket); }
static char* Area(int at, long size, int status) { char* a = (char*)g_memory + at; At<long>(a, 8) = size; At<char>(a, 0xe) = (char)status; return a; }
static void Link(int bucket, char* area) { At<void*>(area, NEXT) = List(bucket); if (List(bucket)) At<void*>(List(bucket), PREV) = area + NEXT; At<void*>(area, PREV) = &List(bucket); List(bucket) = area; }
static char* g_area;
extern "C" void __fastcall Insert(void* self, void*, char* area) { CHECK(self == g_pool && area == g_area && area[0xe] == 'N' && At<long>(g_pool, 0x14) == 6); At<long>(area, 8) = 0x78; At<short>(area, 0xc) = 1; Log("insert"); }
extern "C" void* __fastcall Combine(void* self, void*, void* area) { CHECK(self == g_pool && area == g_area && At<long>(g_pool, 0x14) == 7 && At<long>(g_pool, 0x10) == 0x1000 - 0x78 - 1 - 0x20); Log("combine"); return 0; }
extern "C" void __fastcall FreeHandle(void* self, void*, long handle) { CHECK(self == g_pool && handle == 3); Log("handle"); }
#pragma comment(linker, "/alternatename:?InsertFreeArea@PKCHandleBasedMemoryPool@@AAEXPAVCHeader@1@@Z=@Insert@12")
#pragma comment(linker, "/alternatename:?CombineAdjacentAreas@PKCHandleBasedMemoryPool@@AAEPAVCHeader@1@PAV21@@Z=@Combine@12")
#pragma comment(linker, "/alternatename:?InternalFreeHandle@PKCHandleBasedMemoryPool@@AAEXJ@Z=@FreeHandle@12")
int main()
{
    Empty(); At<void*>(g_pool, 0x440) = g_slots; At<long>(g_pool, 0x14) = 6; At<long>(g_pool, 0x10) = 0x1000; g_area = Area(0x40, 0x70, 'T'); At<short>(g_area, 0xc) = 8; g_slots[3] = g_area; Function(g_pool, 0, 3); EXPECT("insert combine handle ");
    printf(g_fails ? "00c28690_TEST FAIL\n" : "00c28690_TEST PASS\n");
    return g_fails ? 1 : 0;
}
