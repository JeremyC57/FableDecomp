// Behaviour test for CHashedTableItem::Detach (0x00C1FCA0); runs the row's own code: the item is taken out of the dispatcher's index at +0x10 and nothing else is called.
#include "../src/compiled/00/c1/CPointerBase00c1fe00_Detach_00c1fca0.cpp"      // the row's own code
#include <cstdio>
#define CHECK(x) if (!(x)) { std::printf("00c1fca0 FAIL: %s\n", #x); return 1; }
static int g_others, g_calls; static void* g_list; static void* g_item;
struct SList { virtual void S0() { ++g_others; } virtual void S1() { ++g_others; } virtual void S2() { ++g_others; } virtual void S3() { ++g_others; } virtual void S4() { ++g_others; } virtual void S5() { ++g_others; } virtual void S6() { ++g_others; } virtual void S7() { ++g_others; } virtual void S8(void* item) { ++g_calls; g_list = this; g_item = item; } virtual void S9() { ++g_others; } virtual void S10() { ++g_others; } virtual void S11() { ++g_others; } virtual void S12() { ++g_others; } virtual void S13() { ++g_others; } virtual void S14() { ++g_others; } virtual void S15() { ++g_others; } long rest[3]; };
int main()
{
    static SList lists[2]; static long item[8]; CHECK(sizeof(SList) == 0x10);
    reinterpret_cast<CHashedTableItem*>(item)->CHashedTableItem::Detach(reinterpret_cast<CItemDispatcher*>(lists));
    CHECK(g_calls == 1 && g_list == &lists[1] && g_item == item && g_others == 0);
    std::printf("00c1fca0_TEST PASS\n");
    return 0;
}
