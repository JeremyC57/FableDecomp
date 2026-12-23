// Behaviour test for CValidateHashedItems::~CValidateHashedItems (0x00C107D0); runs the unit's own code: the object is left with the class table of the base, which it
// shares with the other visitor, and nothing is freed.
#include "../src/compiled/00/c1/CBase_CBase_00c107d0.cpp"      // the row's own code
#include <cstdio>
#include <new>
static void* g_freed; static int g_frees, g_visits;
void __cdecl operator delete(void* p) { ++g_frees; g_freed = p; }
void CValidateKeyedItems::Visit(CListItem*) { ++g_visits; }
void CValidateHashedItems::Visit(CListItem*) { g_visits += 100; }
#define CHECK(x) if (!(x)) { std::printf("00c107d0 FAIL: %s\n", #x); return 1; }
int main()
{
    static void* room[2]; static void* other[1]; room[1] = room; new (room) CValidateHashedItems; void* own = room[0];
    CHECK(own != 0 && sizeof(CValidateHashedItems) == 4);
    reinterpret_cast<CValidateHashedItems*>(room)->CValidateHashedItems::~CValidateHashedItems();
    CHECK(room[0] != own && room[0] != 0 && room[1] == room && g_frees == 0 && g_visits == 0);
    new (other) CValidateKeyedItems; reinterpret_cast<CValidateKeyedItems*>(other)->~CValidateKeyedItems();
    CHECK(other[0] == room[0]);                             // the table of CItemVisitor
    std::printf("PASS_00c107d0\n");
    return 0;
}
