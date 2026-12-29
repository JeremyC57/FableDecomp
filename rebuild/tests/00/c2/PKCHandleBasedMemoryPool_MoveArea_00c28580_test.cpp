// Behaviour test for 0x00C28580: PKCHandleBasedMemoryPool::MoveArea(from, to)
// The owner moves the bytes, the target leaves its list and is cut to size, takes over resource, handle, state and lock; the slot, the allocated size (the difference of the paddings) and the old area.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __fastcall Function(void* self, void*, void* from, void* to);
#pragma comment(linker, "/alternatename:@Function@16=?MoveArea@PKCHandleBasedMemoryPool@@AAEXPAVCHeader@1@0@Z")
static char g_pool[0x450]; static long g_memory[0x400]; static void* g_slots[8]; enum { NEXT = 0x14, PREV = 0x10, BEFORE = 0x18, AFTER = 0x1c };        // offsets in an area: free-list link, the link to it, the areas beside it
static void Empty() { memset(g_pool, 0, sizeof g_pool); memset(g_memory, 0, sizeof g_memory); }
static void*& List(int bucket) { return At<void*>(g_pool, 0x3c + 4 * bucket); }
static char* Area(int at, long size, int status) { char* a = (char*)g_memory + at; At<long>(a, 8) = size; At<char>(a, 0xe) = (char)status; return a; }
static void Link(int bucket, char* area) { At<void*>(area, NEXT) = List(bucket); if (List(bucket)) At<void*>(List(bucket), PREV) = area + NEXT; At<void*>(area, PREV) = &List(bucket); List(bucket) = area; }
struct COwner { virtual void Move(void* resource, long handle, void* from, void* to, unsigned long size); virtual int CanMove(void* resource, long handle); };
static char *g_from, *g_to; static COwner g_owner; int COwner::CanMove(void*, long) { CHECK(0); return 0; }
void COwner::Move(void* resource, long handle, void* from, void* to, unsigned long size) { CHECK((void*)this == (void*)g_pool && resource == (void*)0x9003 && handle == 3 && from == g_from + 0x20 && to == g_to + 0x20 && size == 0x70); Log("move"); }
extern "C" void __fastcall Remove(void* self, void*, void* area) { CHECK(self == g_pool && area == g_to); Log("remove"); }
extern "C" void __fastcall Resize(void* self, void*, char* area, long size) { CHECK(self == g_pool && area == g_to && size == 0x70 && At<long>(area, 0) == 1); At<long>(area, 8) = size; At<short>(area, 0xc) = 0x10; Log("resize"); }
extern "C" void __fastcall Insert(void* self, void*, char* area) { CHECK(self == g_pool && area == g_from && area[0xe] == 'N' && g_slots[3] == g_to); Log("insert"); }
#pragma comment(linker, "/alternatename:?RemoveFreeArea@PKCHandleBasedMemoryPool@@AAEXPAVCHeader@1@@Z=@Remove@12")
#pragma comment(linker, "/alternatename:?ResizeArea@PKCHandleBasedMemoryPool@@AAEXPAVCHeader@1@J@Z=@Resize@16")
#pragma comment(linker, "/alternatename:?InsertFreeArea@PKCHandleBasedMemoryPool@@AAEXPAVCHeader@1@@Z=@Insert@12")
int main()
{
    Empty(); At<void*>(g_pool, 0) = *(void**)&g_owner; At<void*>(g_pool, 0x440) = g_slots; At<long>(g_pool, 0x10) = 0x1000; g_from = Area(0, 0x70, 'Q'); g_to = Area(0x200, 0x100, 'N'); At<long>(g_from, 0) = 0x9003; At<long>(g_from, 4) = 3; At<short>(g_from, 0xc) = 4; g_from[0xf] = 7; At<long>(g_to, 0) = 1; At<long>(g_to, 4) = 2;
    Function(g_pool, 0, g_from, g_to); EXPECT("move remove resize insert "); CHECK(At<long>(g_to, 0) == 0x9003 && At<long>(g_to, 4) == 3 && g_to[0xe] == 'Q' && g_to[0xf] == 7 && At<long>(g_pool, 0x10) == 0x100C && g_slots[3] == g_to && !g_slots[2] && !g_slots[4]);
    printf(g_fails ? "00c28580_TEST FAIL\n" : "00c28580_TEST PASS\n");
    return g_fails ? 1 : 0;
}
