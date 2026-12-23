// Behaviour test for 0x00C10760: the visitor's destructor leaves another class table behind and touches nothing else. It runs the row's own code.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <new>
#include "../src/compiled/00/c1/CBase_CBase_00c10760.cpp"
static void* g_freed = 0; static int g_nFreed = 0;
void __cdecl operator delete(void* block) { g_freed = block; ++g_nFreed; }
void CCollectFreeMatchesB::Visit(CItem*) { }
static int Check()
{
    static void* room[4]; static char list[4], bank[4]; room[3] = room; new (room) CCollectFreeMatchesB(reinterpret_cast<CItemKeyList*>(list), reinterpret_cast<CStreamSoundBank*>(bank)); void* own = room[0];
    if (own == 0 || room[1] != list || room[2] != bank) return 1;
    reinterpret_cast<CCollectFreeMatchesB*>(room)->CCollectFreeMatchesB::~CCollectFreeMatchesB();
    if (room[0] == own || room[0] == 0 || room[1] != list || room[2] != bank || room[3] != room || g_nFreed) return 2;
    return 0;
}
int main()
{
    int step = Check();
    if (step) { std::printf("00c10760 FAIL step %d\n", step); return 1; }
    std::printf("PASS_00c10760\n");
    return 0;
}
