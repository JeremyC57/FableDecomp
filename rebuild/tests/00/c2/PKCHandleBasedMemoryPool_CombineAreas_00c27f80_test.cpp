// Behaviour test for 0x00C27F80: PKCHandleBasedMemoryPool::CombineAreas(first, second)
// Both leave the free lists, the first takes the second's bytes and its header, the area behind points back at it, and it is put in again and returned.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void* __fastcall Function(void* self, void*, void* first, void* second);
#pragma comment(linker, "/alternatename:@Function@16=?CombineAreas@PKCHandleBasedMemoryPool@@AAEPAVCHeader@1@PAV21@0@Z")
static char g_pool[0x450]; static long g_memory[0x400]; static void* g_slots[8]; enum { NEXT = 0x14, PREV = 0x10, BEFORE = 0x18, AFTER = 0x1c };        // offsets in an area: free-list link, the link to it, the areas beside it
static void Empty() { memset(g_pool, 0, sizeof g_pool); memset(g_memory, 0, sizeof g_memory); }
static void*& List(int bucket) { return At<void*>(g_pool, 0x3c + 4 * bucket); }
static char* Area(int at, long size, int status) { char* a = (char*)g_memory + at; At<long>(a, 8) = size; At<char>(a, 0xe) = (char)status; return a; }
static void Link(int bucket, char* area) { At<void*>(area, NEXT) = List(bucket); if (List(bucket)) At<void*>(List(bucket), PREV) = area + NEXT; At<void*>(area, PREV) = &List(bucket); List(bucket) = area; }
static int g_removed;
extern "C" void __fastcall Remove(void* self, void*, void* area) { CHECK(self == g_pool && area == (char*)g_memory + 0x100 * g_removed++); }
extern "C" void __fastcall Insert(void* self, void*, char* area) { CHECK(self == g_pool && area == (char*)g_memory && g_removed == 2 && At<long>(area, 8) == 0xE0 + 0x60 + 0x20 && At<char>(area, 0xe) == 'N'); Log("insert"); }
#pragma comment(linker, "/alternatename:?RemoveFreeArea@PKCHandleBasedMemoryPool@@AAEXPAVCHeader@1@@Z=@Remove@12")
#pragma comment(linker, "/alternatename:?InsertFreeArea@PKCHandleBasedMemoryPool@@AAEXPAVCHeader@1@@Z=@Insert@12")
int main()
{
    for (int k = 0; k < 2; ++k) {
        Empty(); g_removed = 0; char* a = Area(0, 0xE0, 'T'); char* b = Area(0x100, 0x60, 'T'); char* c = Area(0x180, 0x20, 'T'); At<void*>(a, AFTER) = b; At<void*>(b, BEFORE) = a; At<void*>(b, AFTER) = k ? c : 0; At<void*>(c, BEFORE) = b;
        CHECK(Function(g_pool, 0, a, b) == a); EXPECT("insert "); CHECK(At<void*>(a, AFTER) == (k ? c : 0) && At<void*>(c, BEFORE) == (k ? a : b) && !At<void*>(a, BEFORE));
    }
    printf(g_fails ? "00c27f80_TEST FAIL\n" : "00c27f80_TEST PASS\n");
    return g_fails ? 1 : 0;
}
