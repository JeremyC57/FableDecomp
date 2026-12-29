// Behaviour test for 0x00C28290: PKCHandleBasedMemoryPool::ResizeArea(area, size)
// More than 32 bytes to spare make a new free area behind it; up to 32 become padding.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __fastcall Function(void* self, void*, void* area, long size);
#pragma comment(linker, "/alternatename:@Function@16=?ResizeArea@PKCHandleBasedMemoryPool@@AAEXPAVCHeader@1@J@Z")
static char g_pool[0x450]; static long g_memory[0x400]; static void* g_slots[8]; enum { NEXT = 0x14, PREV = 0x10, BEFORE = 0x18, AFTER = 0x1c };        // offsets in an area: free-list link, the link to it, the areas beside it
static void Empty() { memset(g_pool, 0, sizeof g_pool); memset(g_memory, 0, sizeof g_memory); }
static void*& List(int bucket) { return At<void*>(g_pool, 0x3c + 4 * bucket); }
static char* Area(int at, long size, int status) { char* a = (char*)g_memory + at; At<long>(a, 8) = size; At<char>(a, 0xe) = (char)status; return a; }
static void Link(int bucket, char* area) { At<void*>(area, NEXT) = List(bucket); if (List(bucket)) At<void*>(List(bucket), PREV) = area + NEXT; At<void*>(area, PREV) = &List(bucket); List(bucket) = area; }
static int g_new; static char* g_first; static long g_spare;
extern "C" void* __fastcall Create(void* self, void*, void* address, unsigned long size, void* prev, void* next) { CHECK(self == g_pool && address == g_first + 0x40 + 0x20 && size == (unsigned long)g_spare && prev == g_first && next == g_first + 0x200); Log("create"); return &g_new; }
extern "C" void __fastcall Insert(void* self, void*, void* area) { CHECK(self == g_pool && area == &g_new); Log("insert"); }
#pragma comment(linker, "/alternatename:?CreateArea@PKCHandleBasedMemoryPool@@AAEPAVCHeader@1@PAXKPAV21@1@Z=@Create@24")
#pragma comment(linker, "/alternatename:?InsertFreeArea@PKCHandleBasedMemoryPool@@AAEXPAVCHeader@1@@Z=@Insert@12")
int main()
{
    static const long spare[5] = { 0, 1, 0x20, 0x21, 0x100 };
    for (int k = 0; k < 5; ++k) { Empty(); g_spare = spare[k]; g_first = Area(0, 0x40 + g_spare, 'T'); At<short>(g_first, 0xc) = 0x5A; At<void*>(g_first, AFTER) = g_first + 0x200; Function(g_pool, 0, g_first, 0x40); EXPECT(k > 2 ? "create insert " : ""); CHECK(At<long>(g_first, 8) == 0x40 && At<short>(g_first, 0xc) == (k > 2 ? 0x5A : g_spare)); }
    printf(g_fails ? "00c28290_TEST FAIL\n" : "00c28290_TEST PASS\n");
    return g_fails ? 1 : 0;
}
