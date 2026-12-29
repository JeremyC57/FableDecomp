// Behaviour test for 0x00C282E0: PKCHandleBasedMemoryPool::CombineAdjacentAreas(area)
// No neighbours, taken ones, free ones on either side and on both; the order of the two merges and the area that comes back.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void* __fastcall Function(void* self, void*, void* area);
#pragma comment(linker, "/alternatename:@Function@12=?CombineAdjacentAreas@PKCHandleBasedMemoryPool@@AAEPAVCHeader@1@PAV21@@Z")
static char g_pool[0x450]; static long g_memory[0x400]; static void* g_slots[8]; enum { NEXT = 0x14, PREV = 0x10, BEFORE = 0x18, AFTER = 0x1c };        // offsets in an area: free-list link, the link to it, the areas beside it
static void Empty() { memset(g_pool, 0, sizeof g_pool); memset(g_memory, 0, sizeof g_memory); }
static void*& List(int bucket) { return At<void*>(g_pool, 0x3c + 4 * bucket); }
static char* Area(int at, long size, int status) { char* a = (char*)g_memory + at; At<long>(a, 8) = size; At<char>(a, 0xe) = (char)status; return a; }
static void Link(int bucket, char* area) { At<void*>(area, NEXT) = List(bucket); if (List(bucket)) At<void*>(List(bucket), PREV) = area + NEXT; At<void*>(area, PREV) = &List(bucket); List(bucket) = area; }
static char* g_a[3]; static int g_merged;
extern "C" void* __fastcall Combine(void* self, void*, char* first, char* second) { CHECK(self == g_pool); if (first == g_a[1]) { CHECK(second == g_a[2]); Log("next"); } else { CHECK(first == g_a[0] && second == g_a[1]); Log("previous"); } return first == g_a[0] ? &g_merged : (void*)first; }
#pragma comment(linker, "/alternatename:?CombineAreas@PKCHandleBasedMemoryPool@@AAEPAVCHeader@1@PAV21@0@Z=@Combine@16")
int main()
{
    for (int k = 0; k < 9; ++k) {
        int before = k % 3, after = k / 3; Empty(); for (int i = 0; i < 3; ++i) g_a[i] = Area(0x100 * i, 0xE0, 'T'); At<void*>(g_a[1], BEFORE) = before ? g_a[0] : 0; At<void*>(g_a[1], AFTER) = after ? g_a[2] : 0; if (before == 2) g_a[0][0xe] = 'N'; if (after == 2) g_a[2][0xe] = 'N';
        CHECK(Function(g_pool, 0, g_a[1]) == (before == 2 ? (void*)&g_merged : (void*)g_a[1])); EXPECT(after == 2 ? before == 2 ? "next previous " : "next " : before == 2 ? "previous " : "");
    }
    printf(g_fails ? "00c282e0_TEST FAIL\n" : "00c282e0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
