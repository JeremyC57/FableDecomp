// Behaviour test for CCollectAllItems::~CCollectAllItems (0x00C10770); runs the row's own code: the object is left with another class table, its
// list pointer stays and nothing is freed.
#include "../src/compiled/00/c1/CBase_CBase_00c10770.cpp"      // the row's own code
#include <cstdio>
#include <new>
static int g_frees;
void __cdecl operator delete(void*) { ++g_frees; }
void CCollectAllItems::Visit(CListItem*) { }
#define CHECK(x) if (!(x)) { std::printf("00c10770 FAIL: %s\n", #x); return 1; }
int main()
{
    static void* room[3]; static char list[4]; room[2] = room; new (room) CCollectAllItems(reinterpret_cast<CItemList*>(list)); void* own = room[0];
    CHECK(own != 0 && room[1] == list);
    reinterpret_cast<CCollectAllItems*>(room)->CCollectAllItems::~CCollectAllItems();
    CHECK(room[0] != own && room[0] != 0 && room[1] == list && room[2] == room && g_frees == 0);
    std::printf("PASS_00c10770\n");
    return 0;
}
