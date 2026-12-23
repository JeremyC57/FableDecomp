// Behaviour test for the scalar deleting destructor of CValidateKeyedItems (0x00C107E0); runs the unit's own code through slot 1 of the class table: the
// destructor runs, the object is freed only when bit 0 of the argument is set, and the object is returned.
#include "../src/compiled/00/c1/CLandscapeBackgroundPatch_vectordeletingdestructor_00c107e0.cpp"      // the row's own code
#include <cstdio>
#include <new>
static void* g_freed; static int g_frees, g_visits;
void __cdecl operator delete(void* p) { ++g_frees; g_freed = p; }
void CValidateKeyedItems::Visit(CListItem*) { ++g_visits; }
void CValidateHashedItems::Visit(CListItem*) { g_visits += 100; }
#define CHECK(x) if (!(x)) { std::printf("00c107e0 FAIL: %s\n", #x); return 1; }
typedef void* (__fastcall *SDeletingDestructor)(void* self, int, unsigned int flags);
int main()
{
    static void* room[1]; new (room) CValidateKeyedItems; void* own = room[0]; SDeletingDestructor d = static_cast<SDeletingDestructor*>(own)[1];
    CHECK(d(room, 0, 2) == room && room[0] != own && g_frees == 0);
    new (room) CValidateKeyedItems; CHECK(room[0] == own);
    CHECK(d(room, 0, 3) == room && room[0] != own && g_frees == 1 && g_freed == room && g_visits == 0);
    std::printf("CLandscapeBackgroundPatch_00c107e0_TEST PASS\n");
    return 0;
}
