// Behaviour test for 0x00C28120: PKCHandleBasedMemoryPool::TestIfAreaIsGrowable(area, required)
// Large enough alone (with its padding); neighbours on both sides that are free, movable, locked or not movable; the reach over several of them; each question of slot 1.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" int __fastcall Function(void* self, void*, void* area, long required);
#pragma comment(linker, "/alternatename:@Function@16=?TestIfAreaIsGrowable@PKCHandleBasedMemoryPool@@AAEHPAVCHeader@1@J@Z")
static char g_pool[0x450]; static long g_memory[0x400]; static void* g_slots[8]; enum { NEXT = 0x14, PREV = 0x10, BEFORE = 0x18, AFTER = 0x1c };        // offsets in an area: free-list link, the link to it, the areas beside it
static void Empty() { memset(g_pool, 0, sizeof g_pool); memset(g_memory, 0, sizeof g_memory); }
static void*& List(int bucket) { return At<void*>(g_pool, 0x3c + 4 * bucket); }
static char* Area(int at, long size, int status) { char* a = (char*)g_memory + at; At<long>(a, 8) = size; At<char>(a, 0xe) = (char)status; return a; }
static void Link(int bucket, char* area) { At<void*>(area, NEXT) = List(bucket); if (List(bucket)) At<void*>(List(bucket), PREV) = area + NEXT; At<void*>(area, PREV) = &List(bucket); List(bucket) = area; }
struct COwner { virtual void Move(void* resource, long handle, void* from, void* to, unsigned long size); virtual int CanMove(void* resource, long handle); };
static long g_asked, g_allowed;
void COwner::Move(void*, long, void*, void*, unsigned long) { CHECK(0); }
int COwner::CanMove(void* resource, long handle) { CHECK((void*)this == (void*)g_pool && resource == (void*)(0x9000 + handle)); g_asked |= 1 << handle; return g_allowed & 1 << handle ? 0x100 : 0; }
static COwner g_owner; static char* a[5];
static void Row(const char* status, int locked)                      // five areas side by side with 0x40 bytes and 8 of padding each (0x68 with the header)
{
    Empty(); At<void*>(g_pool, 0) = *(void**)&g_owner; g_asked = 0; g_allowed = -1;
    for (int i = 0; i < 5; ++i) { a[i] = Area(0x68 * i, 0x40, status[i]); At<short>(a[i], 0xc) = 8; At<long>(a[i], 4) = i; At<long>(a[i], 0) = 0x9000 + i; a[i][0xf] = locked >> i & 1; At<void*>(a[i], BEFORE) = i ? a[i - 1] : 0; if (i) At<void*>(a[i - 1], AFTER) = a[i]; }
}
int main()
{
    Row("TTNTT", 0); CHECK(Function(g_pool, 0, a[2], 0x48) == 1 && !g_asked); CHECK(Function(g_pool, 0, a[2], 0x49) == 1 && g_asked == 2);
    Row("TTNTT", 0); CHECK(Function(g_pool, 0, a[2], 0xB0) == 1 && g_asked == 2); Row("TTNTT", 0); CHECK(Function(g_pool, 0, a[2], 0xB1) == 1 && g_asked == 3); Row("TTNTT", 0); CHECK(Function(g_pool, 0, a[2], 0x118) == 1 && g_asked == 3);
    Row("TTNTT", 0); CHECK(Function(g_pool, 0, a[2], 0x119) == 1 && g_asked == 11); Row("TTNTT", 0); CHECK(Function(g_pool, 0, a[2], 0x1E8) == 1 && g_asked == 27); Row("TTNTT", 0); CHECK(Function(g_pool, 0, a[2], 0x1E9) == 0 && g_asked == 27);
    Row("NNNNN", 31); CHECK(Function(g_pool, 0, a[2], 0x1E8) == 1 && !g_asked); CHECK(Function(g_pool, 0, a[2], 0x1E9) == 0 && !g_asked);
    Row("TTNTT", 2); CHECK(Function(g_pool, 0, a[2], 0x118) == 1 && g_asked == 24); Row("TTNTT", 2); CHECK(Function(g_pool, 0, a[2], 0x119) == 0 && g_asked == 24);
    Row("TTNTT", 8); CHECK(Function(g_pool, 0, a[2], 0x118) == 1 && g_asked == 3); Row("TTNTT", 8); CHECK(Function(g_pool, 0, a[2], 0x119) == 0 && g_asked == 3); Row("TTNTT", 10); CHECK(Function(g_pool, 0, a[2], 0x49) == 0 && !g_asked);
    Row("TTNTT", 0); g_allowed = ~1; CHECK(Function(g_pool, 0, a[2], 0x180) == 1 && g_asked == 27); Row("TTNTT", 0); g_allowed = ~1; CHECK(Function(g_pool, 0, a[2], 0x181) == 0); Row("TTNTT", 0); g_allowed = ~8; CHECK(Function(g_pool, 0, a[2], 0x119) == 0 && g_asked == 11);
    printf(g_fails ? "00c28120_TEST FAIL\n" : "00c28120_TEST PASS\n");
    return g_fails ? 1 : 0;
}
