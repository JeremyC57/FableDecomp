// Behaviour test for 0x00C28B80: PKCHandleBasedMemoryPool::InternalAllocate(handle, size)
// The size is rounded up to 16; no area; an area that is not the largest and one that is; the counts, the handle and the two links.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" int __fastcall Function(void* self, void*, long* handle, long size);
#pragma comment(linker, "/alternatename:@Function@16=?InternalAllocate@PKCHandleBasedMemoryPool@@AAEHPAJJ@Z")
static char g_pool[0x450]; static long g_memory[0x400]; static void* g_slots[8]; enum { NEXT = 0x14, PREV = 0x10, BEFORE = 0x18, AFTER = 0x1c };        // offsets in an area: free-list link, the link to it, the areas beside it
static void Empty() { memset(g_pool, 0, sizeof g_pool); memset(g_memory, 0, sizeof g_memory); }
static void*& List(int bucket) { return At<void*>(g_pool, 0x3c + 4 * bucket); }
static char* Area(int at, long size, int status) { char* a = (char*)g_memory + at; At<long>(a, 8) = size; At<char>(a, 0xe) = (char)status; return a; }
static void Link(int bucket, char* area) { At<void*>(area, NEXT) = List(bucket); if (List(bucket)) At<void*>(List(bucket), PREV) = area + NEXT; At<void*>(area, PREV) = &List(bucket); List(bucket) = area; }
static char* g_area; static long g_rounded;
extern "C" void* __fastcall Find(void* self, void*, long size) { CHECK(self == g_pool && size == g_rounded); Log("find"); return g_area; }
extern "C" void __fastcall Remove(void* self, void*, char* area) { CHECK(self == g_pool && area == g_area && area[0xe] == 'N'); Log("remove"); }
extern "C" void __fastcall Resize(void* self, void*, char* area, long size) { CHECK(self == g_pool && area == g_area && area[0xe] == 'T' && size == g_rounded); At<long>(area, 8) = size; At<short>(area, 0xc) = 8; Log("resize"); }
extern "C" void __fastcall Largest(void* self) { CHECK(self == g_pool); Log("largest"); }
extern "C" long __fastcall Handle(void* self) { CHECK(self == g_pool); Log("handle"); return 3; }
#pragma comment(linker, "/alternatename:?FindFreeArea@PKCHandleBasedMemoryPool@@AAEPAVCHeader@1@J@Z=@Find@12")
#pragma comment(linker, "/alternatename:?RemoveFreeArea@PKCHandleBasedMemoryPool@@AAEXPAVCHeader@1@@Z=@Remove@12")
#pragma comment(linker, "/alternatename:?ResizeArea@PKCHandleBasedMemoryPool@@AAEXPAVCHeader@1@J@Z=@Resize@16")
#pragma comment(linker, "/alternatename:?UpdateLargestFreeArea@PKCHandleBasedMemoryPool@@AAEXXZ=@Largest@4")
#pragma comment(linker, "/alternatename:?InternalAllocateHandle@PKCHandleBasedMemoryPool@@AAEJXZ=@Handle@4")
int main()
{
    for (long size = 0; size < 70; ++size) for (int kind = 0; kind < 3; ++kind) {
        Empty(); g_area = kind ? Area(0x40, 0x200, 'N') : 0; g_rounded = (size + 15) / 16 * 16; At<long>(g_pool, 0x1c) = kind == 2 ? 0x200 : 0x201; At<long>(g_pool, 0x10) = 1000; At<long>(g_pool, 0x14) = 6; At<void*>(g_pool, 0x440) = g_slots; g_slots[3] = 0; long handle = 77; int result = Function(g_pool, 0, &handle, size);
        if (!kind) { CHECK(!result && handle == 77 && At<long>(g_pool, 0x14) == 6 && At<long>(g_pool, 0x10) == 1000); EXPECT("find "); continue; }
        CHECK(result == 1 && handle == 3 && g_slots[3] == g_area && At<long>(g_area, 4) == 3 && At<long>(g_pool, 0x14) == 7 && At<long>(g_pool, 0x10) == 1000 + g_rounded + 8 + 0x20); EXPECT(kind == 2 ? "find remove resize largest handle " : "find remove resize handle ");
    }
    printf(g_fails ? "00c28b80_TEST FAIL\n" : "00c28b80_TEST PASS\n");
    return g_fails ? 1 : 0;
}
